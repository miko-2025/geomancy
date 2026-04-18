void geoem_emit(uintptr_t ctxp, const char * restrict event, char *data){
	MAIN_THREAD_EM_ASM({
		Geo.emit($0, '$1', $2);
	}, ctxp, event, data);
}
