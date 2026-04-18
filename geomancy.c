#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/wasmfs.h>
#include <emscripten/threading.h>
#include <geo/emscripten.h>
#endif
#include <geo.h>
#include <geo/sqlite3.h>
#include <geo/fs.h>
#include <geo/js.h>
#include <geo/sdl.h>
#include <geo/array.h>
#include <stdio.h>
#include <time.h>

void sleep_ms(int milliseconds) {
	struct timespec ts;
	ts.tv_sec = milliseconds / 1000;
	ts.tv_nsec = (milliseconds % 1000) * 1000000L;
	nanosleep(&ts, NULL);
}

bool quit = false;
volatile struct georect position __attribute__((aligned(4))) = {
	.x = 0.0f,
	.y = 0.0f,
	.w = 1280.0f,
	.h = 1280.0f
};

volatile int update = 0;
volatile char shmem[1028];
struct geoctx context = {
	.media = NULL,
	.zoom = 1
};

float scrw;
float scrh;

int i = 0;
int j = 0;
void render_loop(struct geoctx *context){
	if(j++ && (j % 1000 == 0)){
		geo_js_emit(context, GEO_EVENT_SAVING, NULL);
		int code = geo_sqlite3_save(context, "/data/geodbx.sqlite3");
		geo_js_emit(context, GEO_EVENT_SAVED, NULL);
		if(code != SQLITE_OK)
			geo_js_emit(context, GEO_EVENT_SAVE_ERROR,
				(void *)(uintptr_t)code
			);
		//printf("DB_AUTOSAVE %i\n", code);
	}

	SDL_Renderer *renderer = context->renderer;
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_EVENT_QUIT) quit = true;
	}

	SDL_SetRenderDrawColor(renderer, 34, 34, 34, 255);
	SDL_RenderClear(renderer);
	struct georect pos = position;
	context->center = &pos;

	geo_draw_map(context);

	SDL_RenderPresent(renderer);
	geo_js_emit(context, GEO_EVENT_RENDER, NULL);
}

int render_thread_main(void *user){
	void *backend = wasmfs_create_opfs_backend();
	// If the first way doesn't work, try this:
	wasmfs_create_directory("/data", 0777, backend);
	struct stat info;
	int attempts = 0;
	while (stat("/data", &info) != 0) {
		usleep(10000); // Wait 10ms
		if (++attempts > 500) { // 5-second timeout
			printf("CRITICAL: OPFS Mount timed out!\n");
			return 2;
		}
	}
	printf("OPFS Mount is READY.\n");
	// 2. Ensure the directory exists
	// (WasmFS usually handles this, but stay safe)
	//mkdir("/data", 0777);

	SDL_Init(SDL_INIT_VIDEO);
	SDL_Window *window = SDL_CreateWindow("Geomancy", 800, 600, 0);
	SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

	if(!renderer) {
		printf("Render loop called with NULL renderer!\n");

		return 1;
	}

	struct geoctx context = {
		.media = ((struct geoctx *) user)->media,
		.media_mutex = ((struct geoctx *) user)->media_mutex,
		.zoom = 1
	};

	context.queue = geo_array_init(NULL, sizeof(struct geodata));

	struct geodatabase *udb = ((struct geoctx *) user)->database;
	context.renderer = renderer;
	context.database = ((struct geoctx *) user)->database;
	geo_sqlite3_create(&context);
	geo_sqlite3_init(&context);
	geo_sqlite3_raw_read("/data/geodbx.sqlite3");
	geo_js_emit(&context, GEO_EVENT_LOADING, NULL);
	int code = geo_sqlite3_load_manual(&context, "/data/geodbx.sqlite3");
	geo_js_emit(&context, GEO_EVENT_LOADED, NULL);
	//printf("DB_AUTOLOAD %i\n", code);
	if(code != SQLITE_OK)
		geo_js_emit(&context, GEO_EVENT_LOAD_ERROR,
			(void *)(uintptr_t)code
		);
	geo_sqlite3_prepare(&context);

	// same connection, different prepared statements
	// TODO: Refactor, this looks really confusing
	context.database = (struct geodatabase *)
		malloc(sizeof(struct geodatabase))
	;
	context.database->data = malloc(udb->memsize);
	memcpy(context.database->data, udb->data, udb->memsize);

	struct geo_sqlite3 *gsqlite =
		(struct geo_sqlite3 *) context.database->data
	;
	gsqlite->statements = malloc(sizeof(struct sqlite3_stmt *)
		* GEO_STMT_COUNT
	);
	geo_sqlite3_prepare(&context);

	SDL_LockMutex(context.media_mutex);
	SDL_SetAtomicInt(&udb->is_ready, 1);
	SDL_SignalCondition(udb->c_ready);
	SDL_UnlockMutex(context.media_mutex);

	while(!quit) {
		render_loop(&context);
		//emscripten_sleep(16);
		sleep_ms(16);
	}

	free(context.database);
	SDL_Quit();
	return 0;
}

struct georect pos = { 0 };
void geo_sync_position(struct geoctx * restrict context){
	context->center = &pos;
	context->center->x = position.x;
	context->center->y = position.y;
	context->center->w = position.w;
	context->center->h = position.h;
}

void main_loop(void *user){
	struct geoctx *context = (struct geoctx *)user;
	geo_sync_position(context);

	struct geo_sqlite3 *gsqlite
		= (struct geo_sqlite3 *) context->database->data
	;
	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_DATABASE_SIZE];
	if(i++ % 1000 == 0){
		sqlite3_step(stmt);

		int64_t size = sqlite3_column_int64(stmt, 0);
		printf("DB_SIZE %" PRIu64 "\n", size);
	}

	if(i % 3 == 0){
		struct georect temp;
		memcpy(&temp, &position, sizeof(struct georect));
		/*SDL_LockMutex(context->media_mutex);
	 	geo_add_tile_simple(context,
	 		temp.x / 32.0f, temp.y / 32.0f,
			2,
			PACK_RGBA(255, 60, 60, 180),
			0,
			"Hello, World!",
			sizeof("Hello, World!")
		);
		SDL_UnlockMutex(context->media_mutex);*/
	}
	return ;
}

struct geodatabase database = { 0 };
int main(int argc, char* argv[]){

	scrw = 1280;
	scrh = 1280;

	/*geo_fs_init();*/
	/*geo_fs_sync(1);*/

	context.queue = geo_array_init(NULL, sizeof(struct geodata));
	context.database = &database;
	context.database->c_ready = SDL_CreateCondition();
	context.media_mutex = SDL_CreateMutex();
	geosdl_media_create(&context);

	SDL_SetAtomicInt(&context.database->is_ready, 0);

	/*context.center = &pos;
	context.center->x = position.x;
	context.center->y = position.y;
	context.center->w = position.w;
	context.center->h = position.h;*/

	/*geo_add_tile_simple(&context, 7, 7,
		1,
		PACK_RGBA(255, 60, 60, 180),
		0,
		"Hello, World!",
		sizeof("Hello, World!")
	);*/

	/*pthread_t render_thread;
	pthread_create(&render_thread, NULL, render_thread_main, &context);*/
	SDL_Thread* thread = SDL_CreateThread(
		render_thread_main,
		"RenderThread",
		&context
	);

	SDL_LockMutex(context.media_mutex);
	while(!SDL_GetAtomicInt(&context.database->is_ready)){
		SDL_WaitCondition(
			context.database->c_ready,
			context.media_mutex
		);
	}
	SDL_UnlockMutex(context.media_mutex);
	printf("RETURNING TO JAVASCRIPT\n");

	/*geo_sqlite3_create(&context);
	geo_sqlite3_init(&context);
	geo_sqlite3_prepare(&context);*/

	#ifdef __EMSCRIPTEN__
	emscripten_set_main_loop_arg(&main_loop, &context, 0, 1);
	#else
	while (!quit) { main_loop(); }
	#endif

	//pthread_join(render_thread, NULL);
	int status;
	SDL_WaitThread(thread, &status);

	return 0;
}

static inline SDL_FRect geo_rect_to_frect(struct georect * restrict rect){
	return (SDL_FRect){
		(float) rect->x,
		(float) rect->y,
		(float) rect->w,
		(float) rect->h
	};
}

#define CACHE_LIMIT 64001
struct geodata cache[CACHE_LIMIT] = { 0 };
size_t cache_counter = 0;
size_t cache_clock = 0;
void geo_draw_point(struct geoctx * restrict context,
	struct geodata * restrict data,
	unknown_type restrict user
){
	// Determine if we are updating a cache slot or just drawing one
	// In the SQLite callback, 'c' is our persistent slot, 'data' is the SQLite temp data.
	struct geodata *c = &cache[cache_counter++];

	// 1. IDENTITY CHECK: Skip logic if we are redrawing from the cache
	if (c != data) {
		// --- ALLOCATION & COPY LOGIC ---
		if (c->value == NULL) {
			c->value = malloc(data->value_size);
			c->value_size = data->value_size;
		} else if (c->value_size < data->value_size) {
			void *tmp = realloc(c->value, data->value_size);
			if(tmp) {
				c->value = tmp;
				c->value_size = data->value_size;
			}
		}

		if (c->rect == NULL) {
			c->rect = malloc(sizeof(struct georect));
		}

		if (c->value && c->rect) {
			memcpy(c->value, data->value_const, data->value_size);
			memcpy(c->rect, data->rect, sizeof(struct georect));
			c->value_const = c->value;
			c->value_size = data->value_size;
			c->id = data->id; // Don't forget to sync the ID!
		}
	}

	// ... Rendering code remains the same ...
	//printf("DRAW CACHE ALLOC\n");

	struct geodata *target = c;
	struct georect grect = {
		0
	};

	memcpy(&grect, target->rect, sizeof(struct georect));
	geoctx_transform_rect(context, &grect);
	SDL_FRect rect = geo_rect_to_frect(&grect);

	//printf("DRAW TILE %"PRIu64"\n", (uintptr_t) target->value_const);

	struct geotile *tile = (struct geotile *) target->value_const;
	struct geosdl_media **list = (struct geosdl_media **)context->media;
	struct geosdl_media *media = NULL;

	if(tile->image != 0){
		media = list[tile->image];
		if(media == NULL){
			return ;
		}

		if(media->texture == NULL){
			SDL_Surface *surface = SDL_CreateSurfaceFrom(
				media->w,
				media->h,
				media->format,
				media->pixels,
				media->w * 4
			);

			if(surface){
				media->texture = SDL_CreateTextureFromSurface(
					context->renderer, surface
				);
				SDL_DestroySurface(surface);
			}
		}

		/*printf("IMGPTR: %ull -> %ull\n",
			tile->image, (uintptr_t) list[tile->image]);*/

		geosdl_media_draw(
			context->renderer,
			media,
			rect.x,
			rect.y,
			rect.w,
			rect.h
		);

		return ;
	}
	SDL_SetRenderDrawColor(context->renderer,
		GET_R(tile->color),
		GET_G(tile->color),
		GET_B(tile->color),
		GET_A(tile->color)
	);

	SDL_RenderFillRect(context->renderer, &rect);
	//printf("DRAW OUT\n");
}

void geo_draw_map(struct geoctx * restrict geoctx){
	const struct georect * restrict center = geoctx->center;
	SDL_Renderer *renderer = geoctx->renderer;

	if(cache_clock % 12 == 0){
		// Instead of NULLing, just reset the counter.
		// We will reuse the memory inside geo_draw_point.
		cache_counter = 0;

		SDL_LockMutex(geoctx->media_mutex);
		geo_sqlite3_get_points(geoctx, &geo_draw_point, NULL);
		SDL_UnlockMutex(geoctx->media_mutex);

		// Mark the END of the valid cache with a sentinel
		if (cache_counter < CACHE_LIMIT) cache[cache_counter].value = NULL;
	} else {
		int i = 0;
		while(cache[i].value != NULL){
			geo_draw_point(geoctx, &cache[i], NULL);
			i++;
		}
	}
	cache_counter = 0;

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 25);
	float x = fmodf(-center->x, 100.0f);
	while(x <= center->x + center->w){
		SDL_RenderLine(renderer, x, 0, x, scrh);
		x += 100.0f;
	}

	float y = fmodf(-center->y, 100.0f);
	while(y <= center->y + center->h){
		SDL_RenderLine(renderer, 0, y, scrw, y);
		y += 100.0f;
	}

	cache_clock++;
}
