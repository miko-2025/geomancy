#include <geomancy.h>

int geo_sqlite3_purge(const char *path) {
	// 1. Attempt to remove the file
	if (remove(path) == 0) {
		printf("FS: Successfully deleted %s\n", path);
		return 0;
	} else {
		int err = 0;
		fprintf(stderr, "FS: Failed to delete %s. Error (%d): %s\n",
			path, err, strerror(err));
		return err;
	}
}

int geo_sqlite3_save(struct geoctx * restrict context,
	const char * restrict path
){
	struct geo_sqlite3 *gsqlite = (struct geo_sqlite3 *) context
		->database
		->data
	;

	sqlite3 *connection = gsqlite->connection;
	sqlite3 *save;

	//printf("OPENING FILE: %s\n", path);
	int code = 0;
	code = sqlite3_open(path, &save);
	if(code != SQLITE_OK){
		//printf("SQLITE3_SAVE_CODE: %i\n", code);

		return code;
	}

	sqlite3_backup *backup = sqlite3_backup_init(
		save, "main",
		connection, "main"
	);

	if(backup){
		sqlite3_backup_step(backup, -1);
		sqlite3_backup_finish(backup);
	}

	// --- CRITICAL PERSISTENCE ADDITION ---
	// Force WasmFS to flush the OPFS buffers before
	// we close the database
	int fd = open(path, O_RDWR);
	if (fd != -1) {
		fsync(fd);
		close(fd);
	}
	// -------------------------------------

	code = sqlite3_errcode(save);
	//printf("SQLITE3_SAVE_CODE: %i\n", code);

        //printf("CLOSING FILE: %s, CODE: %d\n", path, code);
	sqlite3_close(save);
	return code;
}

int geo_sqlite3_nuke(struct geoctx * restrict context){
	struct geo_sqlite3 *gsqlite = (struct geo_sqlite3 *)context->database->data;
	printf("Nuking: %s\n", gsqlite->filepath);
	return geo_sqlite3_purge(gsqlite->filepath);
};

int table_count_callback(void *data,
	int argc, char **argv, char **azColName) {
    if (argc > 0 && argv[0]) {
        printf("DEBUG: Found %s tables in the database.\n", argv[0]);
    } else {
        printf("DEBUG: No tables found.\n");
    }
    return 0;
}

/*int geo_sqlite3_load(struct geoctx * restrict context,
	const char * restrict path
){
	struct geo_sqlite3 *gsqlite = (struct geo_sqlite3 *) context
		->database
		->data;

	FILE *f = fopen("/data/geodbx.sqlite3", "rb");
	if (f) {
		fseek(f, 0, SEEK_END);
		long size = ftell(f);
		printf("C++ Load Check: "
		"File exists, size is %ld bytes\n", size);
		fclose(f);
	} else {
		printf("C++ Load Check: "
		"CANNOT FIND FILE at /data/geodbx.sqlite3\n");
	}

	sqlite3 *connection = gsqlite->connection;
	sqlite3 *source = NULL;
	int code;

	code = sqlite3_open(path, &source);

	if (code != SQLITE_OK) {
		printf("SQLITE3_LOAD_CODE: %i\n", code);
		if (source)
			sqlite3_close(source);

		return code;
	}

	sqlite3_backup *backup = sqlite3_backup_init(
		connection, "main",
		source, "main"
	);

	if(backup){
		sqlite3_backup_step(backup, -1);
		sqlite3_backup_finish(backup);
		code = SQLITE_OK;
		printf("SQLITE3_LOAD_CODE: %i\n", code);
	} else {
		code = sqlite3_errcode(connection);
		printf("SQLITE3_LOAD_CODE: %i\n", code);
	}

	sqlite3_close(source);
	return code;
}*/

void geo_sqlite3_raw_read(const char * restrict path) {
    FILE *f = fopen(path, "rb");
    if (!f) {
        printf("RAW TEST: Cannot open %s (errno: %d - %s)\n", path, errno, strerror(errno));
        return;
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);

    printf("RAW TEST: File size is %ld bytes. Reading first 100 bytes...\n", size);

    if (size > 0) {
        unsigned char buffer[100];
        size_t read_bytes = fread(buffer, 1, 100, f);

        printf("RAW TEST: Read %zu bytes. Hex: ", read_bytes);
        for(size_t i = 0; i < (read_bytes > 16 ? 16 : read_bytes); i++) {
            printf("%02x ", buffer[i]);
        }
        printf("\n");

        // Check for SQLite Header string manually
        if (memcmp(buffer, "SQLite format 3", 15) == 0) {
            printf("RAW TEST: SQLITE HEADER VALID ✅\n");
        } else {
            printf("RAW TEST: SQLITE HEADER INVALID ❌ (File might be zeros or corrupted)\n");
        }
    }

    fclose(f);
}

int geo_sqlite3_load_manual(struct geoctx *context, const char *path) {
	// 1. Get the in-memory connection from your context
	struct geo_sqlite3 *gsqlite = (struct geo_sqlite3 *)context->database->data;
	sqlite3 *dest_db = gsqlite->connection;

	// 2. Open the file using standard C I/O (often bypasses SQLITE_LOCKED)
	FILE *f = fopen(path, "rb");
	if (!f) {
		printf("LOAD ERROR: Cannot open %s (errno %d)\n", path, errno);
		return 1;
	}

	// 3. Determine file size
	fseek(f, 0, SEEK_END);
	long sz = ftell(f);
	fseek(f, 0, SEEK_SET);

	if (sz <= 0) {
		fclose(f);
		return 1;
	}

	// 4. Allocate buffer and read
	unsigned char *pBuf = (unsigned char *)sqlite3_malloc64((sqlite3_uint64)sz);
	if (!pBuf) {
		fclose(f);
		return SQLITE_NOMEM;
	}

	size_t read_bytes = fread(pBuf, 1, sz, f);
	fclose(f); // CLOSE IMMEDIATELY to release OPFS lock

	if (read_bytes < (size_t)sz) {
		sqlite3_free(pBuf);
		return 1;
	}

	// 5. Use the Deserialization API
	// This replaces the content of 'dest_db' with the buffer content
	int rc = sqlite3_deserialize(dest_db, "main", pBuf, sz, sz, 
	SQLITE_DESERIALIZE_FREEONCLOSE | SQLITE_DESERIALIZE_RESIZEABLE);

	if (rc != SQLITE_OK) {
		printf("DESERIALIZE ERROR: %d\n", rc);
		sqlite3_free(pBuf);
	} else {
		printf("LOAD SUCCESS: Restored %ld bytes to memory.\n", sz);
	}

	return rc;
}

int geo_sqlite3_load(struct geoctx * restrict context, const char * restrict path) {
	struct geo_sqlite3 *gsqlite = (struct geo_sqlite3 *) context->database->data;
	sqlite3 *connection = gsqlite->connection;
	sqlite3 *source = NULL;

	// 1. Check if the file even exists on the disk
	// F_OK checks for existence. Returns 0 if exists.
	if (access(path, F_OK) != 0) {
		return SQLITE_NOTFOUND; // Don't try to load a non-existent file
	}

	// 2. Open the source file
	//printf("OPENING FILE: %s\n", path);
	int code = sqlite3_open_v2(path, &source, SQLITE_OPEN_READWRITE, NULL);
	if (code != SQLITE_OK) {
		if (source) sqlite3_close(source);
			return code;
	}

	// 3. Setup Backup (Destination is memory, Source is disk)
	sqlite3_backup *backup = sqlite3_backup_init(connection, "main", source, "main");

 	if (backup) {
		sqlite3_backup_step(backup, -1);
		sqlite3_backup_finish(backup);

		// 4. Verify the backup actually happened
		code = sqlite3_errcode(connection);
	} else {
		code = sqlite3_errcode(connection);
	}

	//printf("CLOSING FILE: %s, CODE: %d\n", path, code);
	sqlite3_close(source);
	return code;
}

int geo_sqlite3_create(struct geoctx * restrict context){
	struct geodatabase * restrict database = context->database;
	sqlite3 *connection;
	/*if(sqlite3_open(":memory:", &connection) != SQLITE_OK)
		return 1;*/

	sqlite3_enable_shared_cache(1);

	// Use this for both Writer and Readers
	//const char *uri = "file:geodb?mode=memory&cache=private&";
	const char *uri = "file:geodb?mode=memory&cache=shared";
	sqlite3_open_v2(uri, &connection, SQLITE_OPEN_READWRITE
		| SQLITE_OPEN_CREATE
		| SQLITE_OPEN_URI
		| SQLITE_OPEN_FULLMUTEX
	, NULL);

	// database is empty, fix this

	//printf("DEBUG: Database Created\n");

	struct geo_sqlite3 *gsqlite = malloc(sizeof(struct geo_sqlite3));
	gsqlite->connection = connection;
	gsqlite->statements = malloc(sizeof(struct sqlite3_stmt *)
		* GEO_STMT_COUNT
	);

	context->database->data = (unknown_type) gsqlite;
	context->database->memsize = sizeof(struct geo_sqlite3);
	return 0;
}

int geo_sqlite3_init(struct geoctx * restrict context){
	struct geo_sqlite3 *gsqlite = (struct geo_sqlite3 *) context
		->database
		->data
	;

	sqlite3_exec(gsqlite->connection, "PRAGMA journal_mode = WAL",
		NULL, NULL, NULL
	);
	/*sqlite3_exec(gsqlite->connection, "PRAGMA locking_mode = EXCLUSIVE;",
		NULL, NULL, NULL
	);*/
	sqlite3_exec(gsqlite->connection, "PRAGMA cache_size = -64000",
		NULL, NULL, NULL
	);
	sqlite3_exec(gsqlite->connection, "PRAGMA synchronous=OFF",
		NULL, NULL, NULL
	);
	/*
	sqlite3_exec(gsqlite->connection, "PRAGMA mmap_size = 134217728;",
		NULL, NULL, NULL
	);*/
	sqlite3_exec(gsqlite->connection, "PRAGMA wal_autocheckpoint = 500",
		NULL, NULL, NULL
	);
	sqlite3_exec(gsqlite->connection, "PRAGMA busy_timeout = 5000",
		NULL, NULL, NULL
	);
	sqlite3_exec(gsqlite->connection, "PRAGMA temp_store = MEMORY",
		NULL, NULL, NULL
	);
	sqlite3_exec(gsqlite->connection, "PRAGMA cache_spill = OFF",
		NULL, NULL, NULL
	);

	/*
-sALLOW_MEMORY_GROWTH=0 \
        -sINITIAL_MEMORY=268435456 \
        -sMAXIMUM_MEMORY=268435456 \
	*/

	sqlite3_stmt *stmt;
	SQL_PREPARE(gsqlite->connection, "CREATE TABLE IF NOT EXISTS points("
			"id INTEGER PRIMARY KEY,"
			"value BLOB,"
			"x REAL,"
			"y REAL,"
			"r REAL,"
			"b REAL,"
			"z INTEGER"
		");"
	, stmt);

	gsqlite->statements[GEO_STMT_CREATE_TABLE] = stmt;
	stmt = gsqlite->statements[GEO_STMT_CREATE_TABLE];
	sqlite3_reset(stmt);
	sqlite3_step(stmt);
	sqlite3_reset(stmt);

	SQL_PREPARE(gsqlite->connection,
		"CREATE INDEX IF NOT EXISTS idx_points_geo "
		"ON points(r, x, b, y, z);"
	, stmt);

	gsqlite->statements[GEO_STMT_CREATE_INDEX] = stmt;
	stmt = gsqlite->statements[GEO_STMT_CREATE_INDEX];
	sqlite3_reset(stmt);
	sqlite3_step(stmt);
	sqlite3_reset(stmt);

	SQL_PREPARE(gsqlite->connection, "CREATE TABLE IF NOT EXISTS media("
			"id INT PRIMARY KEY,"
			"type INTEGER,"
			"value BLOB"
		") WITHOUT ROWID;"
	, stmt);

	gsqlite->statements[GEO_STMT_MEDIA_CREATE_TABLE] = stmt;
	stmt = gsqlite->statements[GEO_STMT_MEDIA_CREATE_TABLE];
	sqlite3_reset(stmt);
	sqlite3_step(stmt);
	sqlite3_reset(stmt);

	/*SQL_PREPARE(gsqlite->connection,
		"CREATE INDEX IF NOT EXISTS idx_media_geo "
		"ON media(id, type);"
	, stmt);

	gsqlite->statements[GEO_STMT_MEDIA_CREATE_INDEX] = stmt;
	stmt = gsqlite->statements[GEO_STMT_MEDIA_CREATE_INDEX];
	sqlite3_reset(stmt);
	//sqlite3_step(stmt); // this index is useless
	sqlite3_reset(stmt);*/

	return 0;
}

int geo_sqlite3_prepare(struct geoctx * restrict context){
	SDL_LockMutex(context->media_mutex);
	struct geo_sqlite3 *gsqlite = (struct geo_sqlite3 *) context
		->database
		->data
	;

	sqlite3 *connection = gsqlite->connection;
	sqlite3_stmt *stmt;

	SQL_PREPARE(connection,
		"SELECT x, y, r, b, z, value, id FROM points WHERE r > ?"
		" AND x < ?"
		" AND b > ?"
		" AND y < ?"
		" ORDER BY z"
	, stmt);

	gsqlite->statements[GEO_STMT_SELECT_POINTS] = stmt;

	SQL_PREPARE(connection,
		"INSERT INTO points(value, x, y, r, b, z)"
		"VALUES(?, ?, ?, ?, ?, ?)"
	, stmt);

	gsqlite->statements[GEO_STMT_INSERT_POINTS] = stmt;

	SQL_PREPARE(connection,
		"UPDATE points"
		" SET x = ?, y = ?, r = ?, b = ?"
		" WHERE id = ?"
	, stmt);

	gsqlite->statements[GEO_STMT_UPDATE_POINTS] = stmt;
	
	SQL_PREPARE(connection,
		"UPDATE points"
		" SET value = ?, z = ?"
		" WHERE id = ?"
	, stmt);
	gsqlite->statements[GEO_STMT_UPDATE_POINTS_VALUE];

	SQL_PREPARE(connection,
		"DELETE FROM points WHERE id = ?"
	, stmt);

	gsqlite->statements[GEO_STMT_DELETE_POINTS] = stmt;
	SQL_PREPARE(connection,
		"DELETE FROM points"
	, stmt);

	gsqlite->statements[GEO_STMT_DELETE_ALL_POINTS] = stmt;
	SQL_PREPARE(connection,
		"SELECT page_count FROM pragma_page_count()"
	, stmt);
	gsqlite->statements[GEO_STMT_PAGE_COUNT] = stmt;
	SQL_PREPARE(connection,
		"SELECT page_count * page_size AS size"
		" FROM pragma_page_count(), pragma_page_size()"
	, stmt);
	gsqlite->statements[GEO_STMT_DATABASE_SIZE] = stmt;
	SQL_PREPARE(connection,
		"PRAGMA shrink_memory"
	, stmt);
	gsqlite->statements[GEO_STMT_SHRINK_MEMORY] = stmt;
	SQL_PREPARE(connection,
		"BEGIN"
	, stmt);
	gsqlite->statements[GEO_STMT_BEGIN] = stmt;
	SQL_PREPARE(connection,
		"BEGIN IMMEDIATE TRANSACTION"
	, stmt);
	gsqlite->statements[GEO_STMT_BEGIN_IMMEDIATE] = stmt;
	SQL_PREPARE(connection,
		"COMMIT"
	, stmt);
	gsqlite->statements[GEO_STMT_COMMIT] = stmt;
	SQL_PREPARE(connection,
		"ROLLBACK"
	, stmt);
	gsqlite->statements[GEO_STMT_ROLLBACK] = stmt;
	SQL_PREPARE(connection,
		"PRAGMA integrity_check"
	, stmt);
	gsqlite->statements[GEO_STMT_INTEGRITY_CHECK] = stmt;

	SQL_PREPARE(gsqlite->connection,
		"SELECT type, value FROM media WHERE id = ?"
	, stmt);
	gsqlite->statements[GEO_STMT_MEDIA_SELECT] = stmt;
	SQL_PREPARE(gsqlite->connection,
		"SELECT id, type, value FROM media WHERE id > ? LIMIT ?"
	, stmt);
	gsqlite->statements[GEO_STMT_MEDIA_SELECT_MULTI] = stmt;
	SQL_PREPARE(gsqlite->connection,
		"INSERT INTO media (id, type, value) VALUES (?, ?, ?)"
	, stmt);
	gsqlite->statements[GEO_STMT_MEDIA_INSERT] = stmt;
	SQL_PREPARE(connection,
		"DELETE FROM media WHERE id = ?"
	, stmt);
	gsqlite->statements[GEO_STMT_MEDIA_DELETE] = stmt;
	SQL_PREPARE(connection,
		"UPDATE media SET type = ?, value = ? WHERE id = ?"
	, stmt);
	gsqlite->statements[GEO_STMT_MEDIA_UPDATE] = stmt;
	gsqlite->statements[GEO_STMT_COUNT] = NULL;

	SDL_UnlockMutex(context->media_mutex);

	return 0;
}

int geo_sqlite3_read(struct geoctx * restrict context,
	unsigned char * restrict data,
	const size_t memsize
){
	struct geo_sqlite3 *db = (struct geo_sqlite3 *) context
		->database
		->data
	;

	return sqlite3_deserialize(db->connection, "main", data,
		memsize, memsize,
		SQLITE_DESERIALIZE_READONLY
	);
}

unsigned char *geo_sqlite3_dump_to_buffer(sqlite3 *db, sqlite3_int64 *out_size) {
    unsigned char *data = sqlite3_serialize(db, "main", out_size, 0);

    return data;
}

void geo_sqlite3_exit(struct geoctx * restrict context) {
	struct geo_sqlite3 *gsqlite = (struct geo_sqlite3 *) context
		->database
		->data
	;

	if(gsqlite){
		for(int i = 0; i < GEO_STMT_COUNT; i++){
			sqlite3_finalize(gsqlite->statements[i]);
		}

		sqlite3_close(gsqlite->connection);

		free(gsqlite->statements);
		free(gsqlite);

		context->database->data = NULL;
	}
}

void geo_sqlite3_get_points(struct geoctx * restrict context,
	void (*callback)(
		struct geoctx * restrict,
		struct geodata * restrict,
		unknown_type restrict
	),
	unknown_type restrict user
){
	struct georect *rect = context->center;
	struct geo_sqlite3 *gsqlite =
		(struct geo_sqlite3 *) context->database->data
	;

	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_SELECT_POINTS];
	sqlite3_reset(stmt);

	//printf("%ull\n", (uintptr_t)stmt);

	/*sqlite3_bind_double(stmt, 1, (double) rect->x);
	sqlite3_bind_double(stmt, 2, (double) rect->x + rect->w);
	sqlite3_bind_double(stmt, 3, (double) rect->y);
	sqlite3_bind_double(stmt, 4, (double) rect->y + rect->h);*/

	sqlite3_bind_double(stmt, 1, (double) rect->x - rect->w);
	sqlite3_bind_double(stmt, 2, (double) rect->x + rect->w * 2);
	sqlite3_bind_double(stmt, 3, (double) rect->y - rect->h);
	sqlite3_bind_double(stmt, 4, (double) rect->y + rect->h * 2);

	struct georect irect;
	struct geodata idata;

	while(sqlite3_step(stmt) == SQLITE_ROW){
		irect.x = (float) sqlite3_column_double(stmt, 0);
		irect.y = (float) sqlite3_column_double(stmt, 1);
		irect.w = (float) sqlite3_column_double(stmt, 2);
		irect.h = (float) sqlite3_column_double(stmt, 3);
		irect.z = sqlite3_column_int(stmt, 4);

		irect.w -= irect.x;
		irect.h -= irect.y;

		const void *blob = sqlite3_column_blob(stmt, 5);
		size_t blob_size = sqlite3_column_bytes(stmt, 5);

		idata.rect = &irect;
		idata.id = sqlite3_column_int64(stmt, 6);
		idata.value_const = blob;
		idata.value_size = blob_size;

		callback(context, &idata, user);
	}

	sqlite3_reset(stmt);
}

int geo_sqlite3_add_point(struct geoctx * restrict context,
	struct geodata * restrict point
){
	struct geo_sqlite3 *gsqlite =
		(struct geo_sqlite3 *) context->database->data
	;

	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_INSERT_POINTS];
	sqlite3_reset(stmt);

	//printf("%i\n", point->rect->z);

	//sqlite3_bind_blob(stmt, 1, point->value, point->value_size, SQLITE_STATIC);
	sqlite3_bind_blob(stmt, 1, point->value, point->value_size, SQLITE_TRANSIENT);
	sqlite3_bind_double(stmt, 2, (double) point->rect->x);
	sqlite3_bind_double(stmt, 3, (double) point->rect->y);
	sqlite3_bind_double(stmt, 4, (double) point->rect->x + point->rect->w);
	sqlite3_bind_double(stmt, 5, (double) point->rect->y + point->rect->h);
	sqlite3_bind_int64(stmt, 6, point->rect->z);
	int code = sqlite3_step(stmt);

	sqlite3_reset(stmt);

	return code;
}

int geo_sqlite3_update_point(struct geoctx * restrict context,
	struct geodata * restrict point
){
	struct geo_sqlite3 *gsqlite =
		(struct geo_sqlite3 *) context->database->data
	;

	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_UPDATE_POINTS];
	sqlite3_reset(stmt);

	//printf("%i\n", point->rect->z);

	//sqlite3_bind_blob(stmt, 1, point->value, point->value_size, SQLITE_STATIC);
	sqlite3_bind_double(stmt, 1, (double) point->rect->x);
	sqlite3_bind_double(stmt, 2, (double) point->rect->y);
	sqlite3_bind_double(stmt, 3, (double) point->rect->x + point->rect->w);
	sqlite3_bind_double(stmt, 4, (double) point->rect->y + point->rect->h);
	sqlite3_bind_int64(stmt, 5, point->id);
	int code = sqlite3_step(stmt);

	sqlite3_reset(stmt);

	return code;
}

int geo_sqlite3_delete_point(struct geoctx * restrict context,
	int64_t id
){
	//"DELETE FROM points WHERE id = ?"
	struct geo_sqlite3 *gsqlite =
		(struct geo_sqlite3 *) context->database->data
	;

	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_DELETE_POINTS];
	sqlite3_reset(stmt);
	sqlite3_clear_bindings(stmt);
	sqlite3_bind_int64(stmt, 1, id);
	int code = sqlite3_step(stmt);
	if(code != SQLITE_DONE)
		return code;
	;

	if(sqlite3_changes(gsqlite->connection) == 0)
		return 3;
	;

	return 0;
}

int geo_sqlite3_strdelete_point(struct geoctx * restrict context,
	const char * restrict strid
){
	char *end;
	int64_t id = strtoll(strid, &end, 10);
	if(end == strid)
		return 2;

	return geo_sqlite3_delete_point(context, id);
}

/**
 * Fetches media from SQLite and copies it into a destination buffer.
 * @param context   Your engine context
 * @param id        The media ID to fetch
 * @param out_type  Pointer to store the media type
 * @param out_data  Destination buffer (must be large enough)
 * @param max_len   Size of the destination buffer
 * @return          Actual number of bytes copied, or -1 if not found/error
 */
int geo_sqlite3_media_get(struct geoctx *restrict context,
	int64_t id,
	int *out_type,
	void *out_data,
	int max_len
) {
	struct geo_sqlite3 *gsqlite =
		(struct geo_sqlite3 *)context->database->data
	;
	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_MEDIA_SELECT];

	// 1. Prepare the statement
	sqlite3_reset(stmt);
	sqlite3_bind_int64(stmt, 1, id);

	int result = -1;

	// 2. Execute
	if(sqlite3_step(stmt) == SQLITE_ROW) {
		if(out_type) {
			*out_type = sqlite3_column_int(stmt, 0);
		}

		int blob_size = sqlite3_column_bytes(stmt, 1);

		// 3. Safety Check & Copy
		// We copy immediately so the pointer
		//	can't be invalidated by writers
		if(out_data) {
			const void *blob_ptr = sqlite3_column_blob(stmt, 1);

			result = (blob_size > max_len) ? max_len : blob_size;
			memcpy(out_data, blob_ptr, result);
		} else {
			result = blob_size;
			// Just return size if out_data is NULL (size query)
		}
	}

	// 4. Cleanup
	sqlite3_reset(stmt);
	return result;
}

int geo_sqlite3_media_update(struct geoctx *restrict context,
	int64_t id,
	int type,
	const void *data,
	int len
){
	struct geo_sqlite3 *gsqlite = (struct geo_sqlite3 *)context->database->data;
	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_MEDIA_UPDATE];

	sqlite3_reset(stmt);

	// Bind based on: UPDATE media SET type = ?, value = ? WHERE id = ?
	sqlite3_bind_int(stmt, 1, type);
	sqlite3_bind_blob(stmt, 2, data, len, SQLITE_TRANSIENT);
	sqlite3_bind_int64(stmt, 3, id);

	int rc = sqlite3_step(stmt);
	sqlite3_reset(stmt);

	// sqlite3_changes tells us if a row was actually updated
	if (rc == SQLITE_DONE && sqlite3_changes(gsqlite->connection) > 0) {
		return 0; // Success
	}

	return -1; // ID not found or error
}

int geo_sqlite3_media_delete(struct geoctx *restrict context, int64_t id){
	struct geo_sqlite3 *gsqlite = (struct geo_sqlite3 *)
		context->database->data;

	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_MEDIA_DELETE];

	sqlite3_reset(stmt);
	sqlite3_bind_int64(stmt, 1, id);

	int rc = sqlite3_step(stmt);
	sqlite3_reset(stmt);

	if (rc == SQLITE_DONE && sqlite3_changes(gsqlite->connection) > 0) {
	return 0; // Success
	}

	return -1; // ID not found
}

int geo_sqlite3_media_insert(struct geoctx *restrict context,
	int64_t id,
	int type,
	const void *data,
	int len
){
	struct geo_sqlite3 *gsqlite = (struct geo_sqlite3 *)context
		->database
		->data
	;
	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_MEDIA_INSERT];

	sqlite3_reset(stmt);
	sqlite3_bind_int64(stmt, 1, id);
	sqlite3_bind_int(stmt, 2, type);
	sqlite3_bind_blob(stmt, 3, data, len, SQLITE_TRANSIENT);

	int rc = sqlite3_step(stmt);
	sqlite3_reset(stmt);

	return (rc == SQLITE_DONE) ? 0 : -1;
}

int geo_sqlite3_begin(struct geoctx * restrict context){
	struct geo_sqlite3 *gsqlite = (struct geo_sqlite3 *)context
		->database
		->data;
	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_BEGIN_IMMEDIATE];

	sqlite3_reset(stmt);
	int code = sqlite3_step(stmt);
	if(code != SQLITE_DONE){
		sqlite3_reset(stmt);

		return code;
	}
	sqlite3_reset(stmt);

	return 0;
}

int geo_sqlite3_commit(struct geoctx * restrict context){
	struct geo_sqlite3 *gsqlite = (struct geo_sqlite3 *)context
		->database
		->data;
	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_COMMIT];

	sqlite3_reset(stmt);
	int code = sqlite3_step(stmt);
	if(code != SQLITE_DONE){
		sqlite3_reset(stmt);

		return code;
	}

	sqlite3_reset(stmt);

	return 0;
}

int geo_sqlite3_rollback(struct geoctx * restrict context){
	struct geo_sqlite3 *gsqlite = (struct geo_sqlite3 *)context
		->database
		->data;
	sqlite3_stmt *stmt = gsqlite->statements[GEO_STMT_ROLLBACK];

	sqlite3_reset(stmt);
	int code = sqlite3_step(stmt);
	if(code != SQLITE_DONE){
		sqlite3_reset(stmt);

		return code;
	}
	sqlite3_reset(stmt);

	return 0;
}

const char *geo_sqlite3_errmsg(struct geoctx * restrict context){
	struct geo_sqlite3 *gsqlite = (struct geo_sqlite3 *)context
		->database
		->data;

	return sqlite3_errmsg(gsqlite->connection);
}
