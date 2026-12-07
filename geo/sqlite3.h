#ifndef GEO_SQLITE3
#define GEO_SQLITE3
#include <SDL3/SDL.h>
#include <geo.h>
#include <sqlite3.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

struct geo_sqlite3 {
	sqlite3 *connection;
	sqlite3_stmt **statements;
	const char *filepath;
};

enum geo_stmt_idx {
	GEO_STMT_CREATE_TABLE = 0,
	GEO_STMT_CREATE_INDEX,
	GEO_STMT_SELECT_POINTS,
	GEO_STMT_INSERT_POINTS,
	GEO_STMT_UPDATE_POINTS,
	GEO_STMT_UPDATE_POINTS_VALUE,
	GEO_STMT_DELETE_POINTS,
	GEO_STMT_DELETE_ALL_POINTS,
	GEO_STMT_DATABASE_SIZE,
	GEO_STMT_PAGE_COUNT,
	GEO_STMT_SHRINK_MEMORY,
	GEO_STMT_BEGIN,
	GEO_STMT_BEGIN_IMMEDIATE,
	GEO_STMT_COMMIT,
	GEO_STMT_ROLLBACK,
	GEO_STMT_INTEGRITY_CHECK,

	GEO_STMT_MEDIA_CREATE_TABLE,
	GEO_STMT_MEDIA_CREATE_INDEX,
	GEO_STMT_MEDIA_SELECT,
	GEO_STMT_MEDIA_SELECT_MULTI,
	GEO_STMT_MEDIA_INSERT,
	GEO_STMT_MEDIA_DELETE,
	GEO_STMT_MEDIA_UPDATE,
	GEO_STMT_COUNT
};

#define SQL_PREPARE(db, query, stmt) do { \
	if (sqlite3_prepare_v2(db, query, -1, &stmt, NULL) \
		 != SQLITE_OK \
	){ stmt = NULL; }\
	\
	if (stmt == NULL) { \
		fprintf(stderr, "SQL Prepare Failed: %s -> %s |\n", \
			query,\
			sqlite3_errmsg(db)\
		);\
	}\
} while(0)
int geo_sqlite3_create(struct geoctx * restrict context);
int geo_sqlite3_init(struct geoctx * restrict context);
int geo_sqlite3_prepare(struct geoctx * restrict context);
int geo_sqlite3_read(struct geoctx * restrict context,
	unsigned char * restrict data,
	const size_t memsize
);
int geo_sqlite3_save(struct geoctx * restrict context,
	const char * restrict path
);
int geo_sqlite3_load(struct geoctx * restrict context,
	const char * restrict path
);
int geo_sqlite3_load_manual(struct geoctx * restrict context,
	const char * restrict path
);
void geo_sqlite3_raw_read(const char * restrict path);
unsigned char *geo_sqlite3_dump_to_buffer(sqlite3 *db, sqlite3_int64 *out_size);
void geo_sqlite3_exit(struct geoctx * restrict context);
void geo_sqlite3_get_points(struct geoctx * restrict context,
	void (*callback)(
		struct geoctx * restrict,
		struct geodata * restrict,
		unknown_type restrict
	),
	unknown_type restrict user
);

int geo_sqlite3_add_point(struct geoctx * restrict context,
	struct geodata * restrict point
);
int geo_sqlite3_update_point(struct geoctx * restrict context,
	struct geodata * restrict point
);
int geo_sqlite3_delete_point(struct geoctx * restrict, int64_t);
int geo_sqlite3_strdelete_point(struct geoctx * restrict,
	const char * restrict
);
int geo_sqlite3_media_get(struct geoctx * restrict, int64_t, int *, void *,
	int
);
int geo_sqlite3_media_update(struct geoctx * restrict, int64_t, int, const void *,
	int
);
int geo_sqlite3_media_delete(struct geoctx * restrict, int64_t);
int geo_sqlite3_media_insert(struct geoctx * restrict, int64_t, int, const void *,
	int
);
int geo_sqlite3_begin(struct geoctx * restrict context);
int geo_sqlite3_commit(struct geoctx * restrict context);
int geo_sqlite3_rollback(struct geoctx * restrict context);
const char *geo_sqlite3_errmsg(struct geoctx * restrict context);
int geo_sqlite3_nuke(struct geoctx * restrict context);
#endif
