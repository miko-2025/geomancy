export NODE_OPTIONS="--max-old-space-size=80"

cd SDL
mkdir build-emscripten
cd build-emscripten

# Use emcmake to wrap the standard CMake command
emcmake cmake .. -DCMAKE_BUILD_TIME=Release \
	-DSDL_TESTS=OFF \
	-DSDL_EXAMPLES=OFF \
	-DSDL_TEST_LIBRARY=OFF \
	-DSDL_STATIC=ON \
	-DSDL_SHARED=OFF \
	-DSDL_THREADS=ON \
	-DSDL_PTHREADS=ON \
	-DCMAKE_BUILD_TYPE=Release\
	-DCMAKE_C_FLAGS="-pthread -lpthread -matomics -mbulk-memory" \
	-DCMAKE_CXX_FLAGS="-pthread -lpthread -matomics -mbulk-memory "\

# Build the library
emmake make -j4

export SDL3_DIR=$(pwd)

cd ../../SDL3_image
mkdir build-emscripten
cd build-emscripten

# Use emcmake to wrap the standard CMake command
emcmake cmake .. -DCMAKE_BUILD_TIME=Release \
	-DSDL_TESTS=OFF \
	-DSDL_EXAMPLES=OFF \
	-DSDL_TEST_LIBRARY=OFF \
	-DSDL_STATIC=ON \
	-DSDL_SHARED=OFF \
	-DCMAKE_BUILD_TYPE=Debug\
	-DSDL3_DIR=$SDL3_DIR\
	-DCMAKE_C_FLAGS="-pthread -lpthread -matomics -mbulk-memory" \
	-DCMAKE_CXX_FLAGS="-pthread -lpthread -matomics -mbulk-memory"\


# Build the library
emmake make -j4

cd ../../SDL3_ttf
cd external
./download.sh
cd ../
sed -i '/SDL_hashtable.c/d' CMakeLists.txt
# 2. Patch PlutoSVG to stop it from breaking on Export logic
# This removes the lines causing the "not in any export set" error
# 3. Use a safer way to disable the install/export blocks in PlutoSVG
# This deletes the specific blocks that cause the error
sed -i '/install(EXPORT/,/)/d' external/plutosvg/CMakeLists.txt
sed -i '/export(EXPORT/,/)/d' external/plutosvg/CMakeLists.txt
sed -i '/export(TARGETS/,/)/d' external/plutosvg/CMakeLists.txt

mkdir build-emscripten
cd build-emscripten

emconfigure cmake .. \
	-DSDL3TTF_VENDORED=ON \
	-DSDL3TTF_INSTALL=OFF \
	-DCMAKE_C_FLAGS="-pthread -lpthread -matomics -mbulk-memory" \
	-DCMAKE_CXX_FLAGS="-pthread -lpthread -matomics -mbulk-memory "\

# Use emcmake to wrap the standard CMake command
emcmake cmake .. -DCMAKE_BUILD_TIME=Release \
	-DSDL_TESTS=OFF \
	-DSDL_EXAMPLES=OFF \
	-DSDL_TEST_LIBRARY=OFF \
	-DSDL_STATIC=ON \
	-DSDL_SHARED=OFF \
	-DSDL3TTF_SKIP_INSTALL=ON \
	-DCMAKE_BUILD_TYPE=Debug\
	-DSDL3_DIR=$SDL3_DIR\
	-DSDLTTF_VENDORED=ON\
	-DSDLTTF_INTERNAL_SDL_HEADERS=ON\
	-DSDLTTF_HARFBUZZ_VENDORED=ON\
	-DSDLTTF_FREETYPE_VENDORED=ON\
	-DSDLTTF_HARFBUZZ=ON\
	-DSDLTTF_FREETYPE=ON\
	-DSDLTTF_SAMPLES=OFF\
	-DFREETYPE_LIBRARY="freetype" \
	-DFREETYPE_INCLUDE_DIRS="../external/freetype/include"\
	-DFREETYPE_INCLUDE_DIR_ft2build="../external/freetype/include" \
	-DFREETYPE_INCLUDE_DIR_freetype2="../external/freetype/include"\

# Build the library
emmake make -j4
