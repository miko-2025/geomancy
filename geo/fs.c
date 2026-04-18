#include <geomancy.h>

void geo_fs_init(){
#ifdef __EMSCRIPTEN__
	EM_ASM(
		FS.mkdir('/data');
		FS.mount(IDBFS, {}, '/data');
	);
#endif
}
void geo_fs_sync(int read_from_disk){
#ifdef __EMSCRIPTEN__
/*	EM_ASM({
		var done = false;
		// true = load from IndexedDB to MEMFS
		// false = save from MEMFS to IndexedDB
		FS.syncfs($0, function (err) {
			if(err)
				console.error("Sync error:", err);
			done = true;
		});

		// This is the Asyncify magic:
		// It tells Emscripten to wait until 'done' is true
		Asyncify.handleSleep(function(wakeUp) {
			var check = setInterval(function() {
				if(done){
					clearInterval(check);
					wakeUp(); // Resumes C code
				}
			}, 10);
		});
	}, read_from_disk);*/
#endif
	return ;
}
