#include <geomancy.h>
#include <inttypes.h>

void geo_map_tile(){

}

void geo_zoom_rect(

){

}

void geo_translate_rect(
	struct georect *dest,
	struct georect *rect,
	struct georect *center
){
	dest->x = rect->x - center->x;
	dest->y = rect->y - center->y;
}

/*
int geo_add_tile(struct geoctx * restrict context,
	float x,
	float y,
	struct geotile data,
	unknown_type value,
	size_t value_size
){
	struct georect rect = {
		.x = (float) x * 32.0,
		.y = (float) y * 32.0,
		.w = (float) 32.0,
		.h = (float) 32.0
	};

	struct geodata point = {
		.rect = &rect,
		.value = value,
		.value_size = value_size
	};

	size_t geotile_size = sizeof(struct geotile);
	struct geotile *tile = (struct geotile *)
		malloc(geotile_size + value_size)
	;
	tile->value_size

	//printf("CCTXP %lu\n", (uintptr_t) &context);
	geo_sqlite3_add_point(context, &point);

	return 0;
}
*/

void geo_lock(struct geoctx * restrict context){
	SDL_LockMutex(context->media_mutex);
}

void geo_unlock(struct geoctx * restrict context){
	SDL_UnlockMutex(context->media_mutex);
}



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
){
	//SDL_LockMutex(context->media_mutex);
	size_t geotile_size = sizeof(struct geotile);
	struct geotile *tile = (struct geotile *)
		malloc(geotile_size + value_size)
	;
	memcpy(tile, data, sizeof(struct geotile));
	tile->data = (unknown_type) GEO_DATA_ADJACENT;
	tile->data_size = value_size;
	memcpy(((char *)tile) + geotile_size, value, value_size);

	struct georect rect = {
		.x = (float) x,
		.y = (float) y,
		.w = (float) w,
		.h = (float) h,
		.z = layer,
		
		.rotation = rotation,
		.invert = invert
	};

	struct geodata point = {
		.rect = &rect,
		.value = tile,
		.value_size = geotile_size + value_size
	};

	int code = geo_sqlite3_add_point(context, &point);
	free(tile);


	//SDL_UnlockMutex(context->media_mutex);
	return code;
}

int geo_point_update(struct geoctx * restrict context,
	int64_t id,
	float x,
	float y,
	float w,
	float h,
	float rotation,
	char invert
){
	struct georect rect = {
		.x = (float) x,
		.y = (float) y,
		.w = (float) w,
		.h = (float) h,
		//.z = layer,
		
		.rotation = rotation,
		.invert = invert
	};

	struct geodata point = {
		.id = id,
		.rect = &rect
	};

	int code = geo_sqlite3_update_point(context, &point);


	//SDL_UnlockMutex(context->media_mutex);
	return code;
}

int geo_point_update_simple(struct geoctx * restrict context,
	int64_t id,
	float x,
	float y,
	float w,
	float h,
	float rotation,
	char invert
){
	return geo_point_update(context, id, x, y, w, h, rotation, invert);
}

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
){
	//SDL_LockMutex(context->media_mutex);
	size_t geotile_size = sizeof(struct geotile);
	struct geotile *tile = (struct geotile *)
		malloc(geotile_size + value_size)
	;
	memcpy(tile, data, sizeof(struct geotile));
	tile->data = (unknown_type) GEO_DATA_ADJACENT;
	tile->data_size = value_size;
	memcpy(((char *)tile) + geotile_size, value, value_size);

	struct georect rect = {
		.x = (float) x,
		.y = (float) y,
		.w = (float) w,
		.h = (float) h,
		.z = layer,
		
		.rotation = rotation,
		.invert = invert
	};

	struct geodata point = {
		.rect = &rect,
		.value = tile,
		.value_size = geotile_size + value_size
	};

	struct geo_array *queue = context->queue;
	geo_array_push(queue, &point);

	return 0;
}



int geo_add_tile(struct geoctx * restrict context,
	float x,
	float y,
	uint32_t layer,
	struct geotile *data,
	unknown_type restrict value,
	size_t value_size
){
	//SDL_LockMutex(context->media_mutex);
	size_t geotile_size = sizeof(struct geotile);
	struct geotile *tile = (struct geotile *)
		malloc(geotile_size + value_size)
	;
	memcpy(tile, data, sizeof(struct geotile));
	tile->data = (unknown_type) GEO_DATA_ADJACENT;
	tile->data_size = value_size;
	memcpy(((char *)tile) + geotile_size, value, value_size);

	struct georect rect = {
		.x = (float) x * 32.0,
		.y = (float) y * 32.0,
		.w = (float) 32.0,
		.h = (float) 32.0,
		.z = layer
	};

	struct geodata point = {
		.rect = &rect,
		.value = tile,
		.value_size = geotile_size + value_size
	};

	int code = geo_sqlite3_add_point(context, &point);
	free(tile);


	//SDL_UnlockMutex(context->media_mutex);
	return code;
}

int geo_queue_tile(struct geoctx * restrict context,
	float x,
	float y,
	uint32_t layer,
	struct geotile *data,
	unknown_type restrict value,
	size_t value_size
){

	// TODO: CRITICAL / MEMORY MANAGEMENT MISSING
	size_t geotile_size = sizeof(struct geotile);
	struct geotile *tile = (struct geotile *)
		malloc(geotile_size + value_size)
	;
	memcpy(tile, data, sizeof(struct geotile));
	tile->data = (unknown_type) GEO_DATA_ADJACENT;
	tile->data_size = value_size;
	memcpy(((char *)tile) + geotile_size, value, value_size);

	struct georect rect = {
		.x = (float) x * 32.0,
		.y = (float) y * 32.0,
		.w = (float) 32.0,
		.h = (float) 32.0,
		.z = layer
	};

	struct geodata point = {
		.rect = &rect,
		.value = tile,
		.value_size = geotile_size + value_size
	};

	struct geo_array *queue = context->queue;
	geo_array_push(queue, &point);

	return 0;
}

int geo_add_tile_simple(struct geoctx * restrict context,
	float x,
	float y,
	uint32_t image,
	uint32_t color,
	uint32_t type,
	uint32_t layer,
	unknown_type restrict value,
	size_t value_size
){
	struct geotile tile = {
		.image = image,
		.color = color,
		.type = type,
		.layer = layer
	};

	return geo_add_tile(context, x, y, layer, &tile, value, value_size);
}

int geo_point_insert_simple(struct geoctx * restrict context,
	float x,
	float y,
	float w,
	float h,
	float rotation,
	float invert,
	uint32_t image,
	uint32_t color,
	uint32_t type,
	uint32_t layer,
	unknown_type restrict value,
	size_t value_size
){
	struct geotile tile = {
		.image = image,
		.color = color,
		.type = type,
		.layer = layer
	};

	return geo_point_insert(context, x, y, w, h, rotation, invert,
		layer, &tile, value, value_size
	);
}


int geo_remove_tile(struct geoctx * restrict geoctx,
	int64_t id
){

}

/*void geo_get_tiles(struct geoctx * restrict context,
	void (*callback)(struct geodata * restrict, size_t memsize)
){
	/*struct georect *rect = context->center;
	struct geo_sqlite3 *gsqlite =
		(struct geo_sqlite3 *) context->database->data
	;

	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_SELECT_POINTS];
	sqlite3_reset(stmt);

	//printf("%ull\n", (uintptr_t)stmt);

	sqlite3_bind_double(stmt, 1, (double) rect->x);
	sqlite3_bind_double(stmt, 2, (double) rect->y);
	sqlite3_bind_double(stmt, 3, (double) rect->x + rect->w);
	sqlite3_bind_double(stmt, 4, (double) rect->y + rect->h);

	while(sqlite3_step(stmt) == SQLITE_ROW){
		struct georect rect = {
			.x = (float) sqlite3_column_double(stmt, 0),
			.y = (float) sqlite3_column_double(stmt, 1),
			.w = (float) sqlite3_column_double(stmt, 2),
			.h = (float) sqlite3_column_double(stmt, 3)
		};

		rect.w -= rect.x;
		rect.h -= rect.y;

		const void *blob = sqlite3_column_blob(stmt, 4);
		size_t blob_size = sqlite3_column_bytes(stmt, 4);

		struct geodata data = {
			.rect = &rect,
			.id = sqlite3_column_int(stmt, 5),
			.value_const = blob,
			.value_size = blob_size
		};

		callback(context, &data, user);
	}*/
//}

static uintptr_t geo_get_tiles_stmt;
//static int geo_get_tiles_counter = 0;
struct geogets *geo_get_tiles(struct geoctx * restrict context){
	struct georect *rect = context->center;
	struct geo_sqlite3 *gsqlite =
		(struct geo_sqlite3 *) context->database->data
	;

	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_SELECT_POINTS];
	geo_get_tiles_stmt = (uintptr_t) stmt;
	sqlite3_reset(stmt);

	printf(PRIu64"\n", &rect);
	sqlite3_bind_double(stmt, 1, (double) rect->x);
	sqlite3_bind_double(stmt, 2, (double) rect->x + rect->w);
	sqlite3_bind_double(stmt, 3, (double) rect->y);
	sqlite3_bind_double(stmt, 4, (double) rect->y + rect->h);

	//printf("Malloc: GeoGet is now %i\n", ++geo_get_tiles_counter);
	struct geogets *gets = (struct geogets *)
		malloc(sizeof(struct geogets))
	;

	//TODO: CRITICAL / FIGURE OUT HOW TO FREE gets

	memset(gets, 0, sizeof(struct geogets));

	gets->host = stmt;
	return gets;
}

void geo_get_free(struct geogets * restrict gg){
	/*if(((uintptr_t) gg->host) == geo_get_tiles_stmt)
		printf("Free: GeoGet is now %i\n", --geo_get_tiles_counter);*/

	free(gg);
}

void geo_get_tiles_free(struct geogets * restrict gg){
	if(gg->last){
		//free(gg->last->rect);
		free(gg->last->value);
		//free(gg->last);
	}

	gg->last = NULL;
	//free(gg);
}

struct geodata *geo_get_tiles_next(struct geogets * restrict gg){
	//printf("\n--- SQLITE3 ENTERING ---\n\n");

	if(gg->last){
		//free(gg->last->rect);
		free(gg->last->value);
		//free(gg->last);
		gg->last = NULL;
	}

	//printf("\n--- SQLITE3 STEPPING ---\n\n");
	sqlite3_stmt *stmt = (sqlite3_stmt *) gg->host;
	int code = sqlite3_step(stmt);
	//printf("\n--- SQLITE3 RETURN ---\n\n");
	if(code != SQLITE_ROW){
		//printf("SQLITE_CODE: %i\n", code);
		return NULL;
	}

	/*struct georect *rect = (struct georect *)
		malloc(sizeof(struct georect))
	;*/
	struct georect *rect = &gg->mem_grect;

	rect->x = (float) sqlite3_column_double(stmt, 0);
	rect->y = (float) sqlite3_column_double(stmt, 1);
	rect->w = (float) sqlite3_column_double(stmt, 2);
	rect->h = (float) sqlite3_column_double(stmt, 3);
	rect->z = sqlite3_column_int(stmt, 4);

	rect->w -= rect->x;
	rect->h -= rect->y;

	const void *blob = sqlite3_column_blob(stmt, 5);
	size_t blob_size = sqlite3_column_bytes(stmt, 5);
	void *value = malloc(blob_size);
	memcpy(value, blob, blob_size);

	/*struct geodata *data = (struct geodata *)
		malloc(sizeof(struct geodata))
	;*/
	struct geodata *data = &gg->mem_gdata;

	data->rect = rect;
	data->id = sqlite3_column_int(stmt, 6);
	data->value = value;
	data->value_size = blob_size;

	gg->last = data;
	gg->current = data;
	//printf("NEXT:%ull\n", (uintptr_t) data);
	//printf("\n--- GEO_NEXT RETURN ---\n\n");
	return data;
}


void geo_tile_set_image(struct geotile * restrict tile, uint32_t image){
	tile->image = image;
}

void geo_tile_set_color(struct geotile * restrict tile, uint32_t color){
	tile->color = color;
}

void geo_tile_set_type(struct geotile * restrict tile, uint32_t type){
	tile->type = type;
}

void geo_tile_set_data(struct geotile * restrict tile,
	unknown_type restrict data,
	size_t memsize
){
	tile->data = data;
	tile->data_size = memsize;
}

void geo_get_tiles_set_image(struct geogets * restrict gg, uint32_t image){
	geo_tile_set_image((struct geotile *) gg->current->value, image);
}

void geo_get_tiles_set_color(struct geogets * restrict gg, uint32_t color){
	geo_tile_set_color((struct geotile *) gg->current->value, color);
}

void geo_get_tiles_set_type(struct geogets * restrict gg, uint32_t type){
	geo_tile_set_type((struct geotile *) gg->current->value, type);
}

void geo_get_tiles_set_data(struct geogets * restrict gg,
	unknown_type restrict data,
	size_t memsize
){
	geo_tile_set_data((struct geotile *) gg->current->value,
		data,
		memsize
	);
}

uint32_t geo_tile_get_image(struct geotile * restrict tile){
	return tile->image;
}

uint32_t geo_tile_get_color(struct geotile * restrict tile){
	return tile->color;
}

uint32_t geo_tile_get_type(struct geotile * restrict tile){
	return tile->type;
}

unknown_type geo_tile_get_data(struct geotile * restrict tile){
	if(tile->data == GEO_DATA_ADJACENT){
		return ((char *)(tile))
			+ sizeof(struct geotile)
		;
	}

	return tile->data;
}

size_t geo_tile_get_data_size(struct geotile * restrict tile){
	return tile->data_size;
}

uint32_t geo_get_tiles_get_image(struct geogets * restrict gg){
	return geo_tile_get_image((struct geotile *) gg->current->value);
}

uint32_t geo_get_tiles_get_color(struct geogets * restrict gg){
	return geo_tile_get_color((struct geotile *) gg->current->value);
}

uint32_t geo_get_tiles_get_type(struct geogets * restrict gg){
	return geo_tile_get_type((struct geotile *) gg->current->value);
}

unknown_type geo_get_tiles_get_data(struct geogets * restrict gg){
	return geo_tile_get_data((struct geotile *) gg->current->value);
}

size_t geo_get_tiles_get_data_size(struct geogets * restrict gg){
	return geo_tile_get_data_size((struct geotile *) gg->current->value);
}

float geo_get_tiles_get_x(struct geogets * restrict gg){
	return gg->current->rect->x;
}

float geo_get_tiles_get_y(struct geogets * restrict gg){
	return gg->current->rect->y;
}

float geo_get_tiles_get_z(struct geogets * restrict gg){
	return gg->current->rect->z;
}

float geo_get_tiles_get_width(struct geogets * restrict gg){
	return gg->current->rect->w;
}

float geo_get_tiles_get_height(struct geogets * restrict gg){
	return gg->current->rect->h;
}

int64_t geo_get_tiles_get_id(struct geogets * restrict gg){
	return gg->current->id;
}

char *geo_get_tiles_getstr_id(struct geogets * restrict gg){
	char *id = (char *) malloc(65);
	id[64] = 0;
	snprintf(id, 64, "%"PRIu64, gg->current->id);
	return id;
}

int geo_strdelete_tile(struct geoctx * restrict context,
	const char * restrict id
){
	return geo_sqlite3_strdelete_point(context, id);
}

int geo_delete_tile(struct geoctx * restrict context, int32_t id){
	return geo_sqlite3_delete_point(context, id);
}

int geo_get_tiles_delete(struct geoctx *restrict context,
	struct geogets * restrict gg
){
	return geo_delete_tile(context, gg->current->id);
}

//static int geo_get_integrity_counter = 0;
struct geogets *geo_get_integrity(struct geoctx * restrict context){
	struct georect *rect = context->center;
	struct geo_sqlite3 *gsqlite =
		(struct geo_sqlite3 *) context->database->data
	;

	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_INTEGRITY_CHECK];
	sqlite3_reset(stmt);

	//printf("Malloc: GeoGet is now %i\n", ++geo_get_tiles_counter);
	struct geogets *gets = (struct geogets *)
		malloc(sizeof(struct geogets))
	;

	//TODO: CRITICAL / FIGURE OUT HOW TO FREE gets

	memset(gets, 0, sizeof(struct geogets));

	gets->host = stmt;
	return gets;
}

void geo_get_integrity_free(struct geogets * restrict gg){
	//printf("Free: GeoGet is now %i\n", --geo_get_tiles_counter);
	if(gg->last){
		//free(gg->last->rect);
		free(gg->last->value);
		//free(gg->last);
	}

	gg->last = NULL;
	//free(gg);
}

struct geodata *geo_get_integrity_next(struct geogets * restrict gg){
	if(gg->last){
		free(gg->last->value);
		gg->last = NULL;
	}

	sqlite3_stmt *stmt = (sqlite3_stmt *) gg->host;
	int code = sqlite3_step(stmt);

	if(code != SQLITE_ROW){
		printf("INTEGRITY_SQLITE_CODE: %i\n", code);

		return NULL;
	}

	const unsigned char *text = sqlite3_column_text(stmt, 0);
	struct geodata *data = &gg->mem_gdata;
	gg->last = data;
	gg->last->value = strdup(text);
	gg->current = data;
	return data;
}

char *geo_get_integrity_get_text(struct geogets * restrict gg){
	return gg->last->value;
}
