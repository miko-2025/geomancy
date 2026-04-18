cd sqlite
mkdir wasm
cd wasm
#CFLAGS="-O3 -DSQLITE_THREADSAFE=2 -pthread" LDFLAGS="-s WASM=1" \
#emconfigure ../configure --disable-tcl --disable-threadsafe
emconfigure ../configure --disable-tcl \
CFLAGS="-O3 -DSQLITE_THREADSAFE=1 -DSQLITE_ENABLE_RTREE=1 -pthread -matomics -mbulk-memory" LDFLAGS="-s WASM=1" \

emmake make sqlite3.o
