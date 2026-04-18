#include <geo/array.h>

struct geo_array *geo_array_init(
	struct geo_array * restrict array,
	size_t size
){
	if(!array){
		struct geo_array *instance = (struct geo_array *) calloc(
			1, sizeof(struct geo_array)
		);

		if(!instance)
			return NULL;

		instance->size = size;
		return instance;
	}

	memset(array, 0, sizeof(struct geo_array));
	array->stack = 1;
	array->size = size;
	return array;
}

void geo_array_free(struct geo_array *array) {
	if (!array) return;

	// 1. Always free the internal data buffer
	if (array->data) {
		free(array->data);
		array->data = NULL;
	}

	// 2. Reset counters to be safe
	array->count = 0;
	array->cap = 0;

	// 3. Optionally free the struct itself if it was heap-allocated
	if (!array->stack) {
		free(array);
	}
}

/*int geo_array_shrink(struct geo_array *array){
	if (array->count == array->cap) return 0;

	char *tmp = realloc(array->data, array->count * array->size);
	if (!tmp && array->count > 0) return 1;

	array->data = tmp;
	array->cap = array->count;
	return 0;
}*/


int geo_array_push(struct geo_array * restrict array, const void *data){
	const char *element = (const char *) data;

	if(geo_array_resize(array))
		return 1
	;

	array->count = array->count + 1;
	memcpy(array->data + (array->size * (array->count - 1)),
		element,
		array->size
	);

	return 0;
}

int geo_array_unshift(struct geo_array * restrict array,
	const void * restrict data
){
	if(geo_array_resize(array)) return 1;
	if(array->count > 0){
		memmove(array->data + array->size,
			array->data,
			array->count * array->size
		);
	}

	memcpy(array->data, data, array->size);
	array->count++;

	return 0;
}

int geo_array_pop(struct geo_array * restrict array,
	void * restrict dest
){
	if (array->count == 0) return 1;
	if (dest) {
		memcpy(dest,
			array->data + (array->count - 1) * array->size,
			array->size
		);
	}

	array->count--;

	if (array->count > 0 && array->count <= array->cap / 4) {
		geo_array_shrink(array);
	}

	return 0;
}

int geo_array_shift(struct geo_array * restrict array, void * restrict dest) {
	// 1. Check if there is anything to shift
	if (array->count == 0) return 1;

	// 2. Copy the first element (index 0) to the destination
	if (dest) {
		memcpy(dest, array->data, array->size);
	}

	// 3. Move everything else left by one element size
	// We move (count - 1) elements.
	if (array->count > 1) {
		memmove(array->data,
			array->data + array->size,
			(array->count - 1) * array->size
		);
	}

	// 4. Update count
	array->count--;

	// 5. Smart shrink logic (same as pop)
	if (array->count > 0 && array->count <= array->cap / 4){
		geo_array_shrink(array);
	}

	return 0;
}
