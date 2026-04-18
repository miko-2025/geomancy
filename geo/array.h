#ifndef GEO_ARRAY_H
#define GEO_ARRAY_H
#include <stdlib.h>
#include <string.h>

struct geo_array {
	char *data;

	size_t count;
	size_t size;
	size_t cap;

	unsigned char stack;
};
static inline void geo_array_shrink(struct geo_array * restrict array) {
	size_t new_cap = array->cap / 2;

	// Ensure we don't shrink below a reasonable minimum (like 1)
	if (new_cap < 1)
		new_cap = 1;

	char *new_data = (char *)realloc(array->data, new_cap * array->size);

	// If realloc fails during a shrink, it's not a disaster. 
	// We just keep the larger buffer and carry on.
	if (new_data) {
		array->data = new_data;
		array->cap = new_cap;
	}
}

static inline int geo_array_resize(struct geo_array * restrict array){
	if(array->count >= array->cap){
		char *temp = array->data;
		size_t cap = array->cap * 2;
		if(cap == 0)
			cap = 1;

		if(cap < array->cap){
			return 1;
		}

		array->data = (char *) realloc(array->data,
			cap * array->size
		);

		if(!array->data){
			array->data = temp;

			return 1;
		}

		array->cap = cap;
	}

	return 0;
}

struct geo_array *geo_array_init(
	struct geo_array * restrict array,
	size_t size
);
void geo_array_free(struct geo_array *array);
int geo_array_push(struct geo_array * restrict array, const void *data);
int geo_array_unshift(struct geo_array * restrict array,
	const void * restrict data
);
int geo_array_pop(struct geo_array * restrict array,
	void * restrict dest
);
int geo_array_shift(struct geo_array * restrict array, void * restrict dest);
#endif
