function GEOMANCY_JS(Geomancy){
const timer = (ms) => new Promise(res => setTimeout(res, ms));
class Geo extends EventSystem {
	constructor(Geomancy){
		super();
		
		if(!Geomancy._context)
			throw new Error("CONTEXT IS NULL");
			
		this.ctxp = Geomancy._context;
		this.media = new GeoMedia(this);
		this.position = new GeoPosition(this);
		this.opfs = new GeoOPFS(this);
		Geo.list.set(this.ctxp, this);
	}
}
Geo.list = new Map();
Geo.emit = function(ctxp, event, data){
	return this.list.get(ctxp).emit(event, data);
}

Geo.rgba = function(r, g, b, a) {
	return ((r << 24) | (g << 16) | (b << 8) | a) >>> 0;
}

Geo.prototype.insertLegacy = function(
	x, y,
	image,
	color,
	type,
	layer,
	data
){
	data = new Uint8Array(data);
	const memsize = data.length * data.BYTES_PER_ELEMENT;
	const ptr = Geomancy._malloc(memsize);

	//console.log("LAYER: ", layer);

	Geomancy.HEAPU8.set(data, ptr);
	const code = (Geomancy._geo_add_tile_simple(
		this.ctxp,
		x,
		y,
		image,
		color,
		0,
		layer,
		ptr,
		memsize
	));

	Geomancy._free(ptr);
	return code;
}

Geo.prototype.insert = function(
	x, y,
	w, h,
	rotation,
	invert,
	image,
	color,
	type,
	layer,
	data
){
	//data = new Uint8Array(data);
	const memsize = data.length * data.BYTES_PER_ELEMENT;
	const ptr = Geomancy._malloc(memsize);

	console.log("IDATA", data);

	//console.log("LAYER: ", layer);

	Geomancy.HEAPU8.set(data, ptr);
	const code = (Geomancy._geo_point_insert_simple(
		this.ctxp,
		x,
		y,
		w,
		h,
		rotation,
		invert,
		image,
		color,
		0,
		layer,
		ptr,
		memsize
	));

	Geomancy._free(ptr);
	return code;
}


Geo.prototype.read = function(){
	return new GeoGetsTile(this.ctxp);
}

Geo.prototype.integrity = function(){
	return new GeoGetsIntegrity(this.ctxp);
}

Geo.prototype.begin = function(){
	return Geomancy._geo_sqlite3_begin(this.ctxp);
}

Geo.prototype.commit = function(){
	return Geomancy._geo_sqlite3_commit(this.ctxp);
}

Geo.prototype.rollback = function(){
	return Geomancy._geo_sqlite3_rollback(this.ctxp);
}

Geo.prototype.error = function(){
	const ptr = Geomancy._geo_sqlite3_errmsg(this.ctxp);

	return Geomancy.UTF8ToString(ptr)
}

class GeoOPFS extends EventSystem {

}

GeoOPFS.prototype.upload = async function(name){
	// 1. Open the File Picker (User selects a
	//file from their computer)
	const [fileHandle] = await window.showOpenFilePicker();
	const file = await fileHandle.getFile();

	// 2. Access OPFS
	const opfsRoot = await navigator.storage.getDirectory();

	// 3. Create a matching file in OPFS
	const opfsFileHandle = await opfsRoot.getFileHandle(
		name,
		{ create: true }
	);

	// 4. Create a writable stream and pipe the data in
	const writable = await opfsFileHandle.createWritable();
	await writable.write(file);
	await writable.close();

	return opfsFileHandle;
}

GeoOPFS.prototype.download = async function(path, to){
	// 1. Get the file from OPFS
	const root = await navigator.storage.getDirectory();
	const handle = await root.getFileHandle(path);
	const ofile = await handle.getFile();

	// 2. Ask the user where to save it on their computer
	// (Must be triggered by a user click!)
	const file = await window.showSaveFilePicker({
		suggestedName: to
	});

	// 3. Create a WritableStream for the user's local file
	const writable = await file.createWritable();

	// 4. Stream the data directly from OPFS to the User's Disk
	// .stream() provides a ReadableStream, and .pipeTo() handles the chunks
	await ofile.stream().pipeTo(writable);
}

GeoOPFS.prototype.downloadfallback = async function(opfsFileName, to){
	const root = await navigator.storage.getDirectory();
	const handle = await root.getFileHandle(opfsFileName);
	const file = await handle.getFile();

	// Warning: This creates a 1GB Blob in RAM
	const url = URL.createObjectURL(file);

	const a = document.createElement('a');
	a.href = url;
	a.download = to;
	a.click();

	setTimeout(() => URL.revokeObjectURL(url), 1000);
}

GeoOPFS.prototype.downloadptr = async function(wasmBuffer, to) {
	// 1. Ask the user where to save (Native Save Dialog)
	const handle = await window.showSaveFilePicker({
		suggestedName: to,
	});

	// 2. Create a Writable Stream
	const writable = await handle.createWritable();

	// 3. Write the Wasm buffer directly to disk
	// This streams it rather than creating a secondary Blob URL
	await writable.write(wasmBuffer);

	// 4. Close the file
	await writable.close();
}

class GeoMedia {
	constructor(geo){
		this.geo = geo;
		this.ctxp = geo.ctxp;
	}
}

GeoMedia.prototype.setPNG = async function setPNG(url, id, type, source){
	let uint8View;
	let buffer;
	//console.log(url, id, type, source);
	if(typeof url == "string"){
		if(source && source[url]){
			url = source[url]
			//console.log("Found ", url);
			return await setPNG.call(this, url, id, type, source);
		} else {
			const response = await fetch(url);
			buffer = await response.arrayBuffer();
		}
	} else {
		if(url instanceof ArrayBuffer)
			buffer = url;
			
		else if(url instanceof Uint8Array){
			uint8View = url;
		}
	}

	if(!buffer && !uint8View)
		throw new Error("setPNG: url is neither a "
			+ "string nor ArrayBuffer"
		);
		
	
	if(!uint8View)
		uint8View = new Uint8Array(buffer);
	const ptr = Geomancy._malloc(uint8View.length);

	Geomancy.HEAPU8.set(uint8View, ptr);

	const result = Geomancy._geosdl_media_set_png(
		this.ctxp,
		BigInt(id),
		type,
		ptr,
		uint8View.length
	);

	Geomancy._free(ptr);
	return result;
}

GeoMedia.prototype.setPNGFrame = async function(prefix, index, ...args){
	if(typeof index != "string")
		index = `${index}`;

	let frame = '00000'.slice(index.length) + index;
	frame = `${prefix}+frame_${frame}.png`;

	return this.setPNG(frame, ...args);
}

/*moonsole.log = function(){}
moonsole.warn = function(){}
moonsole.error = function(){}*/

GeoMedia.prototype.ui = function(element){
	//const input = document.querySelector('input[type="file"]');
	let input = element || document.createElement("input");
	if(typeof input == "string")
		input = document.querySelector(input);

	if(!input)
		throw new Error(`Expected DOMElement: ${element} is Null`);

	input.setAttribute("type", "file");

	let resolve;
	input.addEventListener('change', (e) => {
		const file = e.target.files[0];
		const reader = new FileReader();

		reader.onload = () => {
			const buffer = reader.result;
			//("ArrayBuffer ready:", buffer);
			resolve(buffer);
		};

		reader.readAsArrayBuffer(file);
	});

	return [ input, new Promise(function(res, rej){
		resolve = res;
	}) ];
}

GeoMedia.prototype.reload = function(){
	Geomancy._geosdl_media_reload(this.ctxp);
}

class GeoGetsIntegrity {
	constructor(ctxp){
		Geomancy._geo_sync_position(ctxp);
		this.ggptr = Geomancy._geo_get_integrity(
			this.ctxp = ctxp
		);
	}
}

GeoGetsIntegrity.prototype.next = function(){
	return Geomancy._geo_get_integrity_next(this.ggptr);
}

GeoGetsIntegrity.prototype.free = function(){
	return Geomancy._geo_get_free(this.ggptr);
}

GeoGetsIntegrity.prototype.getText = function(){
	const ptr = Geomancy._geo_get_integrity_get_text(this.ggptr);

	return Geomancy.UTF8ToString(ptr)
}

GeoGetsIntegrity.prototype[Symbol.iterator] = function *(){
	const g = this;
	const control = Object.create(null, {
		text: {
			get(){
				return g.getText();
			}
		},

		clean: {
			value(){
				return g.clean();
			}
		},

		free: {
			value(){
				return g.free();
			}
		}
	});

	//alert("pq" + g.next());
	while(g.next() != 0){
		yield control;

		control.clean();
	}

	control.free();
	console.log("INTEGRITY DONE");
}

GeoGetsIntegrity.prototype.clean = function(){
	return Geomancy._geo_get_integrity_free(this.ggptr);
}

class GeoGetsTile {
	constructor(ctxp, Geomancy){
		Geomancy._geo_sync_position(ctxp);
		this.ggptr = Geomancy._geo_get_tiles(
			this.ctxp = ctxp
		);
	}
}

GeoGetsTile.prototype.next = function(){
	return Geomancy._geo_get_tiles_next(this.ggptr);
}

GeoGetsTile.prototype.getID = function(){
	const ptr = Geomancy._geo_get_tiles_getstr_id(this.ggptr);
	const id = BigInt(Geomancy.UTF8ToString(ptr));

	Geomancy._free(ptr);
	return id;
}

GeoGetsTile.prototype.getX = function(){
	//console.log("TRIP X");
	return Geomancy._geo_get_tiles_get_x(this.ggptr);
}

GeoGetsTile.prototype.getY = function(){
	const y = Geomancy._geo_get_tiles_get_y(this.ggptr);
	//console.log(`TRIP Y ${y}`);
	return y;
}

GeoGetsTile.prototype.getZ = function(){
	const z = Geomancy._geo_get_tiles_get_z(this.ggptr);
	//console.log(`TRIP Y ${y}`);
	return z;
}

GeoGetsTile.prototype.getWidth = function(){
	return Geomancy._geo_get_tiles_get_width(this.ggptr);
}

GeoGetsTile.prototype.getHeight = function(){
	return Geomancy._geo_get_tiles_get_height(this.ggptr);
}


GeoGetsTile.prototype.getImage = function(){
	return Geomancy._geo_get_tiles_get_image(this.ggptr);
}

GeoGetsTile.prototype.getColor = function(){
	return Geomancy._geo_get_tiles_get_color(this.ggptr);
}

GeoGetsTile.prototype.getType = function(){
	return Geomancy._geo_get_tiles_get_type(this.ggptr);
}

GeoGetsTile.prototype.getData = function(){
	const ptr = Geomancy._geo_get_tiles_get_data(this.ggptr);
	//console.log("GDPTR: ", ptr);
	return ptr;
}

GeoGetsTile.prototype.setImage = function(x){
	return Geomancy._geo_get_tiles_set_image(this.ggptr, x);
}

GeoGetsTile.prototype.setColor = function(x){
	return Geomancy._geo_get_tiles_set_color(this.ggptr, x);
}

GeoGetsTile.prototype.setType = function(x){
	return Geomancy._geo_get_tiles_set_type(this.ggptr, x);
}

GeoGetsTile.prototype.clean = function(){
	return Geomancy._geo_get_tiles_free(this.ggptr);
}

GeoGetsTile.prototype.free = function(){
	return Geomancy._geo_get_free(this.ggptr);
}

GeoGetsTile.prototype.setData = function(x, memsize){
	throw 'Unimplemented';
}

GeoGetsTile.prototype.remove = function(){
	//console.log("TRIP R");

	return Geomancy._geo_get_tiles_delete(this.ctxp, this.ggptr);
}

GeoGetsTile.prototype[Symbol.iterator] = function *(){
	const g = this;
	const control = Object.create(null, {
		id: {
			get(){
				return g.getID();
			},

			set(x){
				throw new Error("id is read-only");
			}
		},
		x: {
			get(){
				return g.getX();
			},

			set(x){
				//return g.setX(x);
			}
		},
		y: {
			get(){
				return g.getY();
			},

			set(x){
				//return g.setY(x);
			}
		},
		z: {
			get(){
				return g.getZ();
			},

			set(x){
				//return g.setY(x);
			}
		},
		width: {
			get(){
				return g.getWidth();
			},

			set(x){
				//return g.setWidth(x);
			}
		},
		height: {
			get(){
				return g.getHeight();
			},

			set(x){
				//return g.setHeight(x);
			}
		},
		image: {
			get(){
				return g.getImage();
			},

			set(x){
				return g.setImage(x);
			}
		},
		color: {
			get(){
				return g.getColor();
			},

			set(x){
				return g.setColor(x);
			}
		},
		type: {
			get(){
				return g.getType();
			},

			set(x){
				return g.setType(x);
			}
		},
		remove: {
			value(...args){
				return g.remove(...args);
			}
		},
		clean: {
			value(...args){
				return g.clean(...args);
			}
		},
		free: {
			value(...args){
				return g.free(...args);
			}
		},
		data: {
			get(){
				return g.getData();
			}
		}
	});

	//alert("pq" + g.next());
	while(g.next() != 0){
		yield control;

		//console.log("CLEAN");
		control.clean();
		//console.log("NEXT");
	}

	control.free();
}

class GeoPosition {
	constructor(){
		this.realloc(
			Geomancy._position,
			Geomancy._update
		);
	}

	realloc(pp, up){
		this._addr = {
			position: pp,
			update: up
		}

		this._view = {
			position: new Float32Array(
				Geomancy.HEAPF32.buffer,
				this._addr.position,
				4
			),
			update: new Int32Array(
				Geomancy.HEAP32.buffer,
				this._addr.update,
				1
			)
		}
	}
}

Object.defineProperties(GeoPosition.prototype, {
	x: {
		get(){
			return this._view.position[0];
		},

		set(n){
			this._view.position[0] = n;
		}
	},
	y: {
		get(){
			return this._view.position[1];
		},

		set(n){
			this._view.position[1] = n;
		}
	},
	w: {
		get(){
			return this._view.position[2];
		},

		set(n){
			this._view.position[2] = n;
		}
	},
	h: {
		get(){
			return this._view.position[3];
		},

		set(n){
			this._view.position[3] = n;
		}
	},
	update: {
		get(){
			return this._view.update[0];
		},

		set(n){
			this._view.update[0] = n;
		}
	}
});

class GeoSpline {
	constructor(coords){
		coords = new Float64Array(coords);
		const n = coords.length * coords.BYTES_PER_ELEMENT;
		this.cptr = Geomancy._malloc(n);
		Geomancy.HEAPF64.set(coords, this.cptr >> 3);

		this.spline = Geomancy._geo_create_spline(
			this.cptr,
			coords.length
		);
	}
}

GeoSpline.prototype.at = function(pos){
	const xPtr = Geomancy._malloc(8);
	const yPtr = Geomancy._malloc(8);

	Geomancy._geo_spline_at(this.spline, pos, xPtr, yPtr);

	const x = Geomancy.HEAPF64[xPtr >> 3];
	const y = Geomancy.HEAPF64[yPtr >> 3];

	Geomancy._free(xPtr);
	Geomancy._free(yPtr);

	return [ x, y ];
}

GeoSpline.prototype.destroy = function(){
	Geomancy._free(this.cptr);
	Geomancy._geo_spline_free(this.spline);
}


return {
	Geo,
	GeoGetsTile,
	GeoMedia,
	GeoPosition,
	Geomancy,
	GeoOPFS,
	GeoSpline
} };

if(typeof module == "object"){
	module.exports = GEOMANCY_JS;
	// TODO: nodejs wasm
}
