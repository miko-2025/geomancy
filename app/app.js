class App extends EventSystem {
	constructor(Geomancy, geom){
		super();
		const app = this;

		this.Geomancy = Geomancy;
		this.geom = geom;
		this.pcache = [];
		this.cache = [];
		this.clock = 0;
		this.refresh = function(){
			app.clock = 0;
			app.cache.splice(0, app.cache.length);
			app.pcache.splice(0, app.pcache.length);
			for(const tile of app.geom.read()){
				app.pcache.push(new AppTile(app, {
					id: tile.id,
					x: tile.x,
					y: tile.y,
					z: tile.z,
					data: tile.data
				}));

				if(tile.image % 9 != 0)
					continue ;

				app.cache.push(new AppTile(app, {
					id: tile.id,
					x: tile.x,
					y: tile.y,
					z: tile.z,
					data: tile.data
				}));
			}

			//console.log("Cache refresh");
			app.emit("cache-refresh");
		}

		requestAnimationFrame(function cacheManager(){
			if(++app.clock % 10 != 0){
				return requestAnimationFrame(
					cacheManager
				);
			}

			if(!app.geom)
				return requestAnimationFrame(
					cacheManager
				);

			app.refresh();

			requestAnimationFrame(
				cacheManager
			);
		});

	}
}

App.prototype.paint = async function(x, y, type = 0, layer = 0){
	for(const tile of this.cache){
		if(x == ~~(tile.x/32)){
			//console.log("COLLISION X")

			if(y == ~~(tile.y/32)){
				//console.log("COLLISION Y")

				if(true || tile.z == layer){
					//console.log("COLLISION Z")

					tile.clean();

					return 1001;
				}
			}
		}
	}

	const { Geomancy, geom } = this;
	let code = 0;
	//let lock = 0;
	function insert(...args){ //if(lock) return ;
		//lock = 1;
		code = geom.insert(...args);

		if(code != 101 && code != 100){
			geom.rollback();

			if(code != 6)
				return code;

			return 1;
		}

		return 0;
	}


	type = type * 9;
	while(1){
		if((code = await geom.begin()) == 6){
			await timer(30);

			continue ;
		}

		if(code == 0)
			break ;

		console.log("Code: ", code);

		return code;
	}

	const buffer = new ArrayBuffer(24);
	const view = new Float64Array(buffer);
	// 2. Set the values
	view[0] = x;
	view[1] = y;
	view[2] = layer;

	// 3. Convert to Uint8Array for your malloc logic
	const data = new Uint8Array(buffer);
	// Now you can do your malloc:
	if(insert(x    , y    , type + 9, Geomancy.Geo.rgba(0, 255, 0, 255),
		7, layer, data
	)) return code;
	if(insert(x    , y - 1, type + 1, 0, 7, layer, data))
		return code;
	if(insert(x + 1, y - 1, type + 2, 0, 7, layer, data))
		return code;
	if(insert(x + 1, y    , type + 3, 0, 7, layer, data))
		return code;
	if(insert(x + 1, y + 1, type + 4, 0, 7, layer, data))
		return code;
	if(insert(x    , y + 1, type + 5, 0, 7, layer, data))
		return code;
	if(insert(x - 1, y + 1, type + 6, 0, 7, layer, data))
		return code;
	if(insert(x - 1, y    , type + 7, 0, 7, layer, data))
		return code;
	if(insert(x - 1, y - 1, type + 8, 0, 7, layer, data))
		return code;
	//console.log("commit");
	while(1){
		if((code = await geom.commit())){
			await timer(30);

			if(code == 6)
				continue ;

			geom.rollback();
			return code;
		}

		break ;
	}

	this.cache.push(new AppTile(this, {
		x: x * 32, y: y * 32, z: layer, data: 0
	}));

	return code || 0;
}

App.prototype.scrape = async function(x, y, layer, refresh = 1){
	const list = [];
	for(const tile of this.pcache){
		if(refresh && !tile.data){
			await this.refresh();

			return this.scrape(x, y, layer, 0);
		}

		//console.log("Scrape/ptr: ", tile.datap);
		if(!tile.data)
			continue ;

		if(x == ~~(tile.data.x)){
			if(y == ~~(tile.data.y)){
				if(layer == ~~(tile.data.z)){
					console.log("Scrape: ", tile.id)

					list.push(tile);
				}
			}
		}
	}

	for(const tile of list){
		const code = tile.remove();
		//console.log("SCRAPE CODE: ", code);
		if(code != 0){
			this.geom.rollback();

			return code;
		}
	}

	return 0;
}

class AppTile extends EventSystem {
	constructor(app, tile){
		super();

		this.app = app;
		this.tile = tile;
		this.id = tile.id;
		this.x = tile.x;
		this.y = tile.y;
		this.z = tile.z;
		this.datap = tile.data;
		this.data = null;

		if(this.datap) {
			const byteLength = 3 * 8; // 24 bytes

			// 1. Extract the raw bytes from WASM memory
			const rawBytes = this.app
				.Geomancy
				.Geomancy
				.HEAPU8
				.slice(
					this.datap,
					this.datap + byteLength
				)
			;

			// 2. Use the buffer of that slice
			// to create a Float64View
			const finalValues = new Float64Array(rawBytes.buffer);
			this.data = {
				x: finalValues[0],
				y: finalValues[1],
				z: finalValues[2]
			};
		}

		this.clean = function(){
			// this clears geoget
			// unused if the iterator doesn't
			// return in the middle of the loop
			// which is mostly the case
			// so leave it empty for no op
		}

		this.remove = function(){
			const cret = this.app.Geomancy
				.Geomancy
				._geo_delete_tile(
					this.app.geom.ctxp,
					Number(this.id)
				)
			;

			if(cret){
				console.log("REMOVE FAILED: ", cret);

				return cret;
			}

			let index = this.app.cache.indexOf(this);
			if(index > -1){
				this.app.cache.splice(index, 1);
			}

			index = this.app.pcache.indexOf(this);
			if(index > -1){
				this.app.pcache.splice(index, 1);
			}

			return cret;
		}
	}
}
