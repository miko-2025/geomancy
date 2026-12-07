#ifndef GEOMANCY_GEO_H
#define GEOMANCY_GEO_H
#include <math.h>
#include <geo/array.h>

typedef void * unknown_type;
typedef const void * unknown_readonly_type;
typedef const void * unknown_const_type;

enum {
	GEO_DATA_NULL = 0,
	GEO_DATA_ADJACENT
};

extern float scrw;
extern float scrh;

struct georect {
	float x;
	float y;
	float w;
	float h;
	uint32_t z;
	
	float rotation;
	char invert;
};

struct geodata {
	int64_t id;
	struct georect *rect;

	unknown_type value;
	unknown_readonly_type value_const;
	size_t value_size;
};

struct geogets {
	struct geodata *current;
	struct geodata *last;
	struct geodata mem_gdata;
	struct georect mem_grect;
	unknown_type host;
};

struct geodatabase {
	unknown_type *data;

	size_t memsize;
	SDL_Condition *c_ready;
	SDL_AtomicInt is_ready;
};

struct geoctx {
	struct georect *center;
	struct geodata *data;
	struct geodatabase *database;
	struct geo_array *queue;
	unknown_type media;
	float zoom;

	SDL_Window *window;
	SDL_Renderer *renderer;
	SDL_Mutex *media_mutex;
};

struct geotile {
	uint32_t image;
	uint32_t color;
	uint32_t type;
	uint32_t layer;
	char animated;
	size_t data_size;
	unknown_type data;
};

extern void geo_draw_point(struct geoctx * restrict context,
	struct geodata * restrict data,
	unknown_type restrict user
);
extern void geo_draw_map(struct geoctx * restrict geoctx);
static inline void geoctx_transform_rect(
	struct geoctx * restrict ctx,
	struct georect * restrict rect
){
	const float zoom = ctx->zoom;
	const struct georect * restrict center = ctx->center;
	rect->x = (rect->x - center->x) * zoom;
	rect->y = (rect->y - center->y) * zoom;

	rect->w *= zoom;
	rect->h *= zoom;
}
void geo_map_tile();
void geo_zoom_rect();
void geo_translate_rect(
	struct georect *dest,
	struct georect *rect,
	struct georect *center
);

static inline void geoctx_transform_rect(
	struct geoctx * restrict ctx,
	struct georect * restrict rect
);

static inline SDL_FRect geo_rect_to_frect(struct georect * restrict rect);
void geo_draw_point(struct geoctx * restrict context,
	struct geodata * restrict data,
	unknown_type restrict user
);
void geo_draw_map(struct geoctx * restrict geoctx);
void geo_lock(struct geoctx * restrict);
void geo_unlock(struct geoctx * restrict);
int geo_add_tile(struct geoctx * restrict,
	float x,
	float y,
	uint32_t layer,
	struct geotile *,
 	unknown_type restrict,
	size_t
);
int geo_add_tile_simple(struct geoctx * restrict context,
	float x,
	float y,
	uint32_t image,
	uint32_t color,
	uint32_t type,
	uint32_t layer,
	unknown_type restrict value,
	size_t value_size
);
int geo_point_insert(struct geoctx * restrict context,
	float x,
	float y,
	float w,
	float h,
	float rotation,
	char invert,
	
	uint32_t layer,
	struct geotile *data,
	unknown_type restrict value,
	size_t value_size
);
int geo_point_queue(struct geoctx * restrict context,
	float x,
	float y,
	float w,
	float h,
	float rotation,
	char invert,
	
	uint32_t layer,
	struct geotile *data,
	unknown_type restrict value,
	size_t value_size
);
int geo_remove_tile(struct geoctx * restrict geoctx,
	int64_t id
);

int geo_point_update(struct geoctx * restrict context,
	int64_t id,
	float x,
	float y,
	float w,
	float h,
	float rotation,
	char invert
);

int geo_point_update_simple(struct geoctx * restrict context,
	int64_t id,
	float x,
	float y,
	float w,
	float h,
	float rotation,
	char invert
);

/* Unpacking: Extract 0-255 value from a uint32_t */
#define GET_R(rgba) (((rgba) >> 24) & 0xFF)
#define GET_G(rgba) (((rgba) >> 16) & 0xFF)
#define GET_B(rgba) (((rgba) >> 8)  & 0xFF)
#define GET_A(rgba) ( (rgba)        & 0xFF)

/* Packing: Create a uint32_t from four 0-255 values */
#define PACK_RGBA(r, g, b, a) \
    (((uint32_t)(r) << 24) | ((uint32_t)(g) << 16) | ((uint32_t)(b) << 8) | (uint32_t)(a))

/* Updating: Replace a single channel while keeping others intact */
#define SET_R(rgba, r) (((rgba) & 0x00FFFFFF) | ((uint32_t)(r) << 24))
#define SET_G(rgba, g) (((rgba) & 0xFF00FFFF) | ((uint32_t)(g) << 16))
#define SET_B(rgba, b) (((rgba) & 0xFFFF00FF) | ((uint32_t)(b) << 8))
#define SET_A(rgba, a) (((rgba) & 0xFFFFFF00) | ((uint32_t)(a)))

void geo_tile_set_image(struct geotile * restrict, uint32_t);
void geo_tile_set_color(struct geotile * restrict, uint32_t);
void geo_tile_set_type(struct geotile * restrict, uint32_t);
void geo_tile_set_data(struct geotile * restrict,
	unknown_type restrict, size_t
);
struct geogets *geo_get_tiles(struct geoctx * restrict);
struct geodata *geo_get_tiles_next(struct geogets * restrict);
void geo_get_free(struct geogets * restrict gg);
void geo_get_tiles_free(struct geogets * restrict gg);
void geo_get_tiles_set_image(struct geogets * restrict, uint32_t);
void geo_get_tiles_set_color(struct geogets * restrict, uint32_t);
void geo_get_tiles_set_type(struct geogets * restrict, uint32_t);
void geo_get_tiles_set_data(struct geogets * restrict,
	unknown_type restrict, size_t
);

uint32_t geo_tile_get_image(struct geotile * restrict);
uint32_t geo_tile_get_color(struct geotile * restrict);
uint32_t geo_tile_get_type(struct geotile * restrict);
unknown_type geo_tile_get_data(struct geotile * restrict);
size_t geo_tile_get_data_size(struct geotile * restrict);

int64_t geo_get_tiles_get_id(struct geogets * restrict);
char *geo_get_tiles_getstr_id(struct geogets * restrict);
float geo_get_tiles_get_x(struct geogets * restrict);
float geo_get_tiles_get_y(struct geogets * restrict);
float geo_get_tiles_get_width(struct geogets * restrict);
float geo_get_tiles_get_height(struct geogets * restrict);
uint32_t geo_get_tiles_get_image(struct geogets * restrict);
uint32_t geo_get_tiles_get_color(struct geogets * restrict);
uint32_t geo_get_tiles_get_type(struct geogets * restrict);
unknown_type geo_get_tiles_get_data(struct geogets * restrict);
size_t geo_get_tiles_get_data_size(struct geogets * restrict);

int geo_delete_tile(struct geoctx * restrict, int32_t);
int geo_strdelete_tile(struct geoctx * restrict, const char * restrict);
int geo_get_tiles_delete(struct geoctx * restrict, struct geogets * restrict);

struct geogets *geo_get_integrity(struct geoctx * restrict);
struct geodata *geo_get_integrity_next(struct geogets * restrict);
void geo_get_integrity_free(struct geogets * restrict gg);
char *geo_get_integrity_get_text(struct geogets * restrict);

//void geo_get_tiles_update(struct geogets * restrict gg);


//void geo_get_tiles_update(struct geogets * restrict gg);

#endif
