cmake_minimum_required(VERSION 3.22)
project(Geomancy C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 1. Find standard native dependencies
find_package(Threads REQUIRED)

# Optional: If SDL3 provides a native CMake config, find it properly:
# find_package(SDL3 REQUIRED)
# find_package(SDL3_image REQUIRED)
# find_package(SDL3_ttf REQUIRED)

# 2. Define the executable and source files
# Note: Exclude geo/js.c if it contains Emscripten-specific JS bindings, 
# or wrap its contents in #ifdef __EMSCRIPTEN__
add_executable(geomancy
	geomancy.c
	geo.c
	geo/sqlite3.c
	geo/fs.c
	geo/js.c          # Check if this contains browser/emscripten code!
	geo/sdl.c
	geo/array.c
	geo/tinyspline.c
)

# 3. Include Directories (-I)
target_include_directories(geomancy PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/SDL3_image/include
	${CMAKE_CURRENT_SOURCE_DIR}/SDL3_ttf/include
	${CMAKE_CURRENT_SOURCE_DIR}/SDL/include
	${CMAKE_CURRENT_SOURCE_DIR}/sqlite
	${CMAKE_CURRENT_SOURCE_DIR}/rote
	${CMAKE_CURRENT_SOURCE_DIR}
)

# 4. Compile Definitions (-D)
target_compile_definitions(geomancy PRIVATE
	SQLITE_THREADSAFE=2
)

# 5. Link Native Libraries & Threads
# IMPORTANT: Replace these paths with NATIVE compiled versions of SDL3 and Tinyspline,
# or link them via find_package targets (e.g., SDL3::SDL3) if installed on your system.
target_link_libraries(geomancy PRIVATE
	m
	${CMAKE_CURRENT_SOURCE_DIR}/SDL3_image_build/libSDL3_image.so
	${CMAKE_CURRENT_SOURCE_DIR}/rote/libtinyspline.a
	${CMAKE_CURRENT_SOURCE_DIR}/SDL3_ttf_build/libSDL3_ttf.so
	${CMAKE_CURRENT_SOURCE_DIR}/SDL_build/libSDL3.so
	${CMAKE_CURRENT_SOURCE_DIR}/sqlite_build/libsqlite3.so
)
#	idbfs.js
# 6. Native Compiler Optimization & Debug Flags
if(MSVC)
    target_compile_options(geomancy PRIVATE /O2 /Zi)
else()
    target_compile_options(geomancy PRIVATE -O3 -g3 -pthread)
    target_link_options(geomancy PRIVATE -pthread)
endif()
