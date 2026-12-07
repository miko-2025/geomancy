#ifndef GEO_MEM
#define GEO_MEM

void geo_sqlite3_get_points(struct geoctx * restrict context,
	void (*callback)(
		struct geoctx * restrict,
		struct geodata * restrict,
		unknown_type restrict
	),
	unknown_type restrict user
);
int geo_mem_add_point(struct geoctx * restrict context,
	struct geodata * restrict point
);
int geo_mem_update_point(struct geoctx * restrict context,
	struct geodata * restrict point
);
int geo_mem_delete_point(struct geoctx * restrict, int64_t);
int geo_mem_strdelete_point(struct geoctx * restrict,
	const char * restrict
);

#endif
