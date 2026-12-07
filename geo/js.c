#include <geomancy.h>
#include <geo/js.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/threading.h>

static void geo_js_dispatch(int type, int data) {
	EM_ASM({
		window.dispatchEvent(new CustomEvent('geo-event', {
			detail: { data: [$0, $1] }
		}));
	}, type, data);
}

void geo_js_emit(struct geoctx * restrict context,
	enum geo_js type,
	void *data
){
	/*EM_ASM({
	    postMessage([ $0, $1 ]);
	}, type, (uintptr_t)(data));*/

	emscripten_async_run_in_main_runtime_thread(EM_FUNC_SIG_VII,
		geo_js_dispatch,
		(int)type,
		(int)data
	);
}
#else
static void geo_js_dispatch(int type, int data){

}

void geo_js_emit(struct geoctx * restrict context,
	enum geo_js type,
	void *data
){

}
#endif

// Inside geo_js_emit:
