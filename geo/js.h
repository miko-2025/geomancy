#ifndef GEO_JS
#define GEO_JS

enum geo_js {
	GEO_EVENT_SAVING = 1,
	GEO_EVENT_SAVED,
	GEO_EVENT_SAVE_ERROR,
	GEO_EVENT_LOADING,
	GEO_EVENT_LOADED,
	GEO_EVENT_LOAD_ERROR,
	GEO_EVENT_RENDER
};

void geo_js_emit(struct geoctx * restrict context,
	enum geo_js type,
	void *data
);

#endif
