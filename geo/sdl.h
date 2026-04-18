#ifndef GEO_SDL_H
#define GEO_SDL_H
#include <SDL3/SDL.h>
#include <SDL3/SDL_image.h>
#include <geomancy.h>

struct geosdl_media_animation {
	float w;
	float h;
	float speed;

	size_t count;
};

struct geosdl_media {
	uint32_t format;
	size_t size;
	unknown_type pixels;

	float w;
	float h;
	struct geosdl_media_animation animation;

	SDL_Texture *texture;
};

struct geosdl_media_sql {
	int64_t id;
	uint32_t type;
	unknown_type pixels;
};

struct geosdl_media *geosdl_media_png(
	SDL_Renderer * restrict renderer,
	unknown_readonly_type restrict buffer,
	size_t memsize
);
struct geosdl_media *geosdl_media_draw(
	SDL_Renderer * restrict renderer,
	const struct geosdl_media * restrict media,
	float x,
	float y,
	float w,
	float h
);
void geosdl_media_draw_advanced(
	SDL_Renderer *renderer,
	const struct geosdl_media *media,
	float x, float y, float w, float h,
	float scale,
	float angle // in degrees
);
struct geosdl_media *geosdl_media_destroy(
	struct geosdl_media * restrict media
);
void geosdl_media_create(struct geoctx * restrict context);
void geosdl_media_reload(struct geoctx * restrict context);
struct geosdl_media *geosdl_media_set_png(
	struct geoctx * restrict context,
	int64_t id,
	uint32_t type,
	unknown_readonly_type restrict buffer,
	size_t memsize
);
#endif
