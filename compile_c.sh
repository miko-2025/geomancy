# legacy, replace echo with emcc
echo geomancy.c geo.c geo/sqlite3.c geo/fs.c geo/sdl.c -o geomancy.js\
	-I./SDL3_image/include -I./SDL3_ttf/include -I./SDL/include \
	-I./sqlite_build -I./ \
	./libSDL3_image.a \
	./libSDL3_ttf.a\
	./libSDL3.a\
	./sqlite_build/sqlite3.o\
	-lidbfs.js\
	-pthread\
	-DSQLITE_THREADSAFE=2\
	-sUSE_PTHREADS=1\
	-sPTHREAD_POOL_SIZE=4\
	-sOFFSCREENCANVAS_SUPPORT=1 \
	-sASYNCIFY=1 \
	-sASYNCIFY_STACK_SIZE=2097152\
	-sMODULARIZE=1 \
	-sEXPORT_NAME="GEOMANCY" \
	-sEXPORTED_FUNCTIONS="[$(cat c_exports.txt)]"\
	-sOFFSCREENCANVASES_TO_PTHREAD="canvas" \
	-g3\
	-O3\
	-sASSERTIONS=1\
	-sSTACK_OVERFLOW_CHECK=1\
	-sEXPORTED_RUNTIME_METHODS="['HEAP32', 'HEAPF32', 'HEAPU8', 'HEAPU32', 'Asyncify', 'UTF8ToString']"\
	-sALLOW_MEMORY_GROWTH=0 \
	-sINITIAL_MEMORY=536870912 \
	-sMAXIMUM_MEMORY=536870912 \
	-sENVIRONMENT=web \
	-sASYNCIFY_IMPORTS="['_geo_fs_init', '_geo_fs_sync']"

#	-sINVOKE_RUN=0

#	-sUSE_SDL=3 \
#	-sINITIAL_MEMORY=268435456 \
#	-sMAXIMUM_MEMORY=268435456 \
#	-sPROXY_TO_PTHREAD=1 \

mkdir build
cd build
emcmake cmake ..
make
cd ..
