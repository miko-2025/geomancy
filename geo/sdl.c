#include <geomancy.h>

struct geosdl_media *geosdl_media_png(
	SDL_Renderer * restrict renderer,
	unknown_readonly_type restrict buffer,
	size_t memsize
){
	SDL_IOStream *io = SDL_IOFromConstMem(buffer, memsize);
	if(!io)
		return NULL;

	SDL_Surface *png_surface = IMG_LoadTyped_IO(io, true, "PNG");
	if(!png_surface)
		return NULL;

	SDL_Surface *rgba_surface = SDL_ConvertSurface(png_surface,
		SDL_PIXELFORMAT_RGBA32
	);
	SDL_DestroySurface(png_surface);

	if(!rgba_surface)
		return NULL;

	struct geosdl_media *media = malloc(sizeof(struct geosdl_media));
	media->w = rgba_surface->w;
	media->h = rgba_surface->h;
	media->format = rgba_surface->format;
	media->size = (size_t) rgba_surface->pitch * rgba_surface->h;
	media->pixels = malloc(media->size);
	memcpy(media->pixels, rgba_surface->pixels, media->size);

	SDL_DestroySurface(rgba_surface);
	SDL_Texture *texture = SDL_CreateTexture(renderer, media->format,
		SDL_TEXTUREACCESS_STATIC, media->w, media->h
	);

	media->texture = texture;

	// Fast upload of raw pixels
	SDL_UpdateTexture(texture, NULL, media->pixels, media->w * 4);

	return media;
}

struct geosdl_media *geosdl_media_draw(
	SDL_Renderer * restrict renderer,
	const struct geosdl_media * restrict media,
	float x,
	float y,
	float w,
	float h
){
	SDL_FRect dst = { x, y, w, h };
	SDL_RenderTexture(renderer, media->texture, NULL, &dst);
}

void geosdl_media_draw_advanced(
	SDL_Renderer *renderer,
	const struct geosdl_media *media,
	float x, float y, float w, float h,
	float scale,
	float angle // in degrees
){
	SDL_FRect dst = { x, y, media->w * scale, media->h * scale };

	// SDL_FLIP_NONE can be changed to SDL_FLIP_HORIZONTAL, etc.
	SDL_RenderTextureRotated(renderer, media->texture,
		NULL, &dst, angle, NULL,
	SDL_FLIP_NONE);
}

struct geosdl_media *geosdl_media_destroy(
	struct geosdl_media * restrict media
){
	SDL_DestroyTexture(media->texture);
	free(media->pixels);
	free(media);
}
/*GEO_STMT_MEDIA_SELECT,
GEO_STMT_MEDIA_INSERT,
GEO_STMT_MEDIA_DELETE,
GEO_STMT_MEDIA_UPDATE,*/
/*
// 1. Create a surface wrapper around your existing pixel buffer
// We use your struct's w, h, and format
SDL_Surface *surf = SDL_CreateSurfaceFrom(
    media->w, 
    media->h, 
    media->format, 
    media->pixels, 
    media->w * 4 // pitch: width * bytes_per_pixel (RGBA)
);

if (surf) {
    // 2. Upload to GPU. 'context->renderer' is assumed to be your SDL_Renderer
    media->texture = SDL_CreateTextureFromSurface(context->renderer, surf);
    
    // 3. Destroy the surface wrapper immediately. 
    // This DOES NOT free your pixels; it just frees the SDL_Surface header.
    SDL_DestroySurface(surf);
}
*/
void geosdl_media_create(struct geoctx * restrict context){
	context->media = calloc(1000, sizeof(struct geosdl_media *));
}

void geosdl_media_reload(struct geoctx * restrict context){
	struct georect *rect = context->center;
	struct geo_sqlite3 *gsqlite =
		(struct geo_sqlite3 *) context->database->data
	;

	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_MEDIA_SELECT_MULTI];
	sqlite3_reset(stmt);

	sqlite3_bind_int64(stmt, 1, 0);
	sqlite3_bind_int64(stmt, 2, 1000);

	SDL_LockMutex(context->media_mutex);
	struct geosdl_media **list = (struct geosdl_media **)context->media;
	if(list == NULL){ 
		list = (struct geosdl_media **) calloc(1000,
			sizeof(struct geosdl_media *)
		);
		context->media = (unknown_type) list;
	}

	struct geosdl_media *media;
	size_t struct_size = (sizeof(struct geosdl_media) + 7) & ~7;
	size_t pixels_size = 0;
	int code = 0;
	while((code = sqlite3_step(stmt)) == SQLITE_ROW){
		pixels_size = sqlite3_column_bytes(stmt, 2) - struct_size;
		media = (struct geosdl_media *) malloc(
			struct_size + pixels_size
		);
		memcpy(media, sqlite3_column_blob(stmt, 2),
			struct_size + pixels_size
		);
		media->pixels = ((char *) media) + struct_size;
		media->texture = NULL; // stale pointer

		int64_t id = sqlite3_column_int64(stmt, 0);
		if(list[id] != NULL){
			if(list[id]->texture){
				SDL_DestroyTexture(list[id]->texture);
			}

			free(list[id]);
			list[id] = NULL;
		}
		//printf("geosdl/media: %lli\n", id);
		list[id] = media;
	}

	if(code != SQLITE_DONE){
		printf("geosdl/media/error: %i\n", code);
	}

	sqlite3_reset(stmt);
	SDL_UnlockMutex(context->media_mutex);
}

struct geosdl_media *geosdl_media_set_png(
	struct geoctx * restrict context,
	int64_t id,
	uint32_t type,
	unknown_readonly_type restrict buffer,
	size_t memsize
){
	SDL_IOStream *io = SDL_IOFromConstMem(buffer, memsize);
	if(!io)
		return (void *) 0x1;

	SDL_Surface *png_surface = IMG_LoadTyped_IO(io, true, "PNG");
	if(!png_surface)
		return (void *) 0x2;

	SDL_Surface *rgba_surface = SDL_ConvertSurface(png_surface,
		SDL_PIXELFORMAT_RGBA32
	);
	SDL_DestroySurface(png_surface);

	if(!rgba_surface)
		return (void *) 0x3;

	//size_t struct_size = sizeof(struct geosdl_media);
	size_t struct_size = (sizeof(struct geosdl_media) + 7) & ~7;
	size_t media_size = (size_t) rgba_surface->pitch * rgba_surface->h;
	struct geosdl_media *media = (struct geosdl_media *) malloc(
		struct_size + media_size
	);
	media->w = rgba_surface->w;
	media->h = rgba_surface->h;
	media->format = rgba_surface->format;
	media->size = media_size;
	media->pixels = (void *)(((char *) media) + struct_size);
	memcpy(media->pixels, rgba_surface->pixels, media->size);
	media->pixels = NULL;

	struct georect *rect = context->center;
	struct geo_sqlite3 *gsqlite =
		(struct geo_sqlite3 *) context->database->data
	;

	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_MEDIA_INSERT];
	sqlite3_reset(stmt);

	sqlite3_bind_int64(stmt, 1, id);
	sqlite3_bind_int64(stmt, 2, type);
	sqlite3_bind_blob(stmt, 3, media, struct_size + media_size,
		SQLITE_STATIC
	);

	if(sqlite3_step(stmt) != SQLITE_DONE){
		return media; // return media for retries
	}

	free(media);
	return (void *) 0x0;
}
