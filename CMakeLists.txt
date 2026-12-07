cmake_minimum_required(VERSION 3.13)
project(Geomancy C)

# 1. Define the executable and source files
add_executable(geomancy
	geomancy.c
	geo.c
	geo/sqlite3.c
	geo/fs.c
	geo/js.c
	geo/sdl.c
	geo/array.c
	geo/tinyspline.c
)

# 2. Include Directories (-I)
target_include_directories(geomancy PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/SDL3_image/include
	${CMAKE_CURRENT_SOURCE_DIR}/SDL3_ttf/include
	${CMAKE_CURRENT_SOURCE_DIR}/SDL/include
	${CMAKE_CURRENT_SOURCE_DIR}/sqlite_build
	${CMAKE_CURRENT_SOURCE_DIR}/rote
	${CMAKE_CURRENT_SOURCE_DIR}/
)

# 3. Compile Definitions (-D)
target_compile_definitions(geomancy PRIVATE
	SQLITE_THREADSAFE=2
)

# 4. Static Libraries and Objects
# Note: Ensure these paths are correct relative to your build folder
target_link_libraries(geomancy PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/libSDL3_image.a
	${CMAKE_CURRENT_SOURCE_DIR}/rote/libtinyspline.a
	${CMAKE_CURRENT_SOURCE_DIR}/libSDL3_ttf.a
	${CMAKE_CURRENT_SOURCE_DIR}/libSDL3.a
	${CMAKE_CURRENT_SOURCE_DIR}/sqlite_build/sqlite3.o
)
#	idbfs.js

# 5. Emscripten Specific Flags (-s and others)
# Read exports from file for the -s EXPORTED_FUNCTIONS flag
#file(READ "c_exports.txt" EXPORTS_CONTENT)
#string(STRIP "${EXPORTS_CONTENT}" EXPORTS_CONTENT)
# 1. Read the file
file(READ "c_exports.txt" EXPORTS_CONTENT)

# 2. Clean up any newlines or extra spaces that break the emcc command
string(STRIP "${EXPORTS_CONTENT}" EXPORTS_CONTENT)
string(REPLACE "\n" "" EXPORTS_CONTENT "${EXPORTS_CONTENT}")
string(REPLACE "\r" "" EXPORTS_CONTENT "${EXPORTS_CONTENT}")

target_link_options(geomancy PRIVATE
	"-pthread"
#	"-fsanitize=address"
	"-g3"
	"-O3"
	"-sUSE_PTHREADS=1"
	"-sPTHREAD_POOL_SIZE=4"
	"-sOFFSCREENCANVAS_SUPPORT=1"
	"-sMODULARIZE=1"
	"-sEXPORT_NAME='GEOMANCY'"
	"-sEXPORTED_FUNCTIONS=[${EXPORTS_CONTENT}]"
	"-sOFFSCREENCANVASES_TO_PTHREAD='canvas'"
	"-sASSERTIONS=1"
	"-sSTACK_SIZE=1MB"
	"-sSTACK_OVERFLOW_CHECK=1"
	"-sEXPORTED_RUNTIME_METHODS=['HEAP32','HEAPF32','HEAPU8','HEAPU32','HEAPF64','UTF8ToString', 'FS']"
	"-sALLOW_MEMORY_GROWTH=0"
	"-sINITIAL_MEMORY=536870912"
	"-sMAXIMUM_MEMORY=536870912"
	"-sENVIRONMENT=web"
	"-sWASMFS"
	"-sFORCE_FILESYSTEM"
	"-sNODERAWFS=0"
	"--export=position"
	"--export=shmem"
	"--export=update"
	"--export=context"
)

# 6. Set output name to geomancy.js
set_target_properties(geomancy PROPERTIES SUFFIX ".js")
