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

/*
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
}*/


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

void geosdl_media_draw_advanced(
	SDL_Renderer *renderer,
	const struct geosdl_media *media,
	float sx, float sy, float sw, float sh,     // Source rect
	float dx, float dy, float dw, float dh,     // Destination rect
	float angle,                                // Rotation in degrees
	float cx, float cy,                         // Rotation pivot point
	SDL_FlipMode flip                           // Flip state
){
	if (!media || !media->texture) return;

	const SDL_FRect src = { sx, sy, sw, sh };
	const SDL_FRect dst = { dx, dy, dw, dh };
	const SDL_FPoint center = { cx, cy };

	SDL_RenderTextureRotated(
		renderer,
		media->texture,
		&src,
		&dst,
		angle,
		&center,
		flip
	);
}

void geosdl_media_draw_settings(
	const struct geosdl_media *media,
	Uint8 r, Uint8 g, Uint8 b, Uint8 a,         // Color tint and Alpha
	SDL_BlendMode blend_mode                    // Blending mode
){
	if (!media || !media->texture) return;
	
	SDL_SetTextureColorMod(media->texture, r, g, b);
	SDL_SetTextureAlphaMod(media->texture, a);
	SDL_SetTextureBlendMode(media->texture, blend_mode);
}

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
	if (!context) {
		printf("ERROR: context is NULL\n");
		return (void *) 0x10;
	}

	// 2. Guard database pointer SECOND
	if (!context->database) {
		printf("ERROR: context->database is NULL\n");
		return (void *) 0x11;
	}

	printf("ENTERING\n");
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
	printf("PIXELS %zu\n", (uintptr_t)media->pixels);
	memcpy(media->pixels, rgba_surface->pixels, media->size);
	media->pixels = NULL;

	struct georect *rect = context->center;
	struct geo_sqlite3 *gsqlite =
		(struct geo_sqlite3 *) context->database->data
	;

	if(!gsqlite) {
		printf("ERROR: GSQLITE is NULL\n");
		return (void *) 0x6;
	}
	
	if(!gsqlite->statements) {
		printf("ERROR: Statements array is NULL\n");
		return (void *) 0x6;
	}

	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_MEDIA_INSERT];
	if (!stmt) {
		printf("ERROR: Statement GEO_STMT_MEDIA_INSERT is NULL\n");
		return (void *) 0x7;
	}
	sqlite3_reset(stmt);

	sqlite3_bind_int64(stmt, 1, id);
	sqlite3_bind_int64(stmt, 2, type);
	sqlite3_bind_blob(stmt, 3, media, struct_size + media_size,
		SQLITE_TRANSIENT
	);

	SDL_DestroySurface(rgba_surface);

	if(sqlite3_step(stmt) != SQLITE_DONE){
		return media; // return media for retries
	}

	free(media);
	return (void *) 0x0;
}

#include <stdio.h>
#include <stdint.h>
#include <SDL3/SDL.h>

void geosdl_media_fs_set_png(struct geoctx *context, int64_t id, uint32_t type, const char *filepath) {
	size_t file_size = 0;
	// Load file into memory using SDL's helper (or standard file IO)
	void *file_buffer = SDL_LoadFile(filepath, &file_size);
	if (!file_buffer) {
		printf("Failed to load file from disk: %s\n", filepath);
		return;
	}

	// Call your function
	struct geosdl_media *result = geosdl_media_set_png(
		context,
		id,
		type,
		file_buffer,
		file_size
	);

	// Handle the return states:
	// 1. Success returns NULL (0x0)
	// 2. Error codes are returned as small pointer values (< 0x1000)
	// 3. Database insert failure returns the allocated 'media' pointer for retry
	if (result == NULL) {
		printf("Success: PNG stored in database and memory freed.\n");
	} 
	else if ((uintptr_t)result < 0x1000) {
		printf("Error: Function failed with code 0x%lx\n", (uintptr_t)result);
	} 
	else {
		printf("Database insert failed; returned 'media' struct for retry.\n");
		// Perform your retry logic or free the returned media struct here:
		free(result);
	}

	// Clean up the raw file buffer loaded by SDL
	SDL_free(file_buffer);
}

void geosdl_media_fs_bulk_set_png(struct geoctx *context,
	int64_t start_id,
	int64_t start_count,
	int64_t end_count,
	uint32_t type,
	const char *format,
	int padlen
){
	while(start_count <= end_count){
		char fmat[512];
		snprintf(fmat, 512, format, padlen, start_count);
		start_count++;
		geosdl_media_fs_set_png(context, start_id, start_id, fmat);
		printf("LOADING %i, %i -> %s\n", start_id, start_id, fmat);
		start_id++;
	}
}
