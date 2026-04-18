/**
 * @param {Uint8Array} data - The buffer from Wasm (e.g., instance.HEAPU8.subarray(...))
 * @param {string} fileName - What the user will see in their Downloads folder
 */
/*function downloadToUserFolder(data, fileName) {
  const blob = new Blob([data], { type: 'application/octet-stream' });
  const url = URL.createObjectURL(blob);
  
  const link = document.createElement('a');
  link.href = url;
  link.download = fileName;
  
  // Trigger the download
  document.body.appendChild(link);
  link.click();
  
  // Cleanup
  document.body.removeChild(link);
  setTimeout(() => URL.revokeObjectURL(url), 1000);
}*/

/**
 * Opens a file picker and saves the selected file into the OPFS root.
 */

const timer = function(ms){
	return new Promise(function(res){ setTimeout(res, ms); });
}

let Geomancy;
let geom;
let app;

async function media(){
	/*await geom.media.setPNG("app/res/bread32.png", 2, 1);
	await geom.media.setPNG("app/res/staff32.png", 3, 1);
	await geom.media.setPNGFrame("app/res/items", 6, 1, 1);*/

	let index = 0;
	for(const [ prefix, entries ] of Object.entries(JSON.parse(`
{
	"app/res/": [
		1,
		"geom32:1",
		"geom32:2",
		"geom32:3",
		"geom32:4",
		"geom32:5",
		"geom32:6",
		"geom32:7",
		"geom32:8",
		"geom32:9",
		"geom32:10",
		"geom32:11",
		"geom32:12",
		"geom32:13",
		"geom32:14",
		"geom32:15",
		"geom32:16",
		"geom32:17",
		"geom32:18"
	]
}
	`))){
		for(const entry of entries){
			if(typeof entry == 'number'){
				index = entry;

				continue ;
			}

			const path = `${prefix}/${entry}`;
			let frame = path.split(':');
			if(frame[1]){
				await geom.media.setPNGFrame(frame[0],
					frame[1],
					index,
					1
				);
			} else {
				await geom.media.setPNG(path, index, 1);
			}

			index++;
		}
	}

	geom.media.reload();
	alert("Media Registered");
}

async function dskdbg(){
	console.log("DSKDBG");
	// This lets you see if the file actually exists and its size
	const root = await navigator.storage.getDirectory();
	const fileHandle = await root.getFileHandle('geodbx.sqlite3');
	const file = await fileHandle.getFile();
	console.log(`Persistent File Size: ${file.size} bytes`);
	for await (const name of root.keys()) {
		console.log("Persistent file found:", name);
	}
	console.log("DSKDBG/OK");
}

async function fsinit(module){
	// Create the mount point directory
	module.FS.mkdir('/data');

	// Mount the OPFS backend to that directory
	// 'opfs' is a built-in identifier in WasmFS
	module.FS.mount(module
		.FS
		.filesystems
		.OPFS,
		{},
		'/data'
	);
}

class SignalElement {
	constructor(target){
		const element = this;

		this.timestamp = Date.now();
		this.element = target;

		SignalElement.list.push(this);
	}
}

SignalElement.list = [];
SignalElement.prototype.signal = function(){
	this.timestamp = Date.now() + 2000;
}

requestAnimationFrame(function f(){ for(const element of SignalElement.list){
	if(!(element.element instanceof Element))
		element.element = document
			.querySelector(element.element)
		;

	if(!(element.element instanceof Element))
		continue ;

	if(element.timestamp < Date.now()){
		element.element.classList.add("off");
	} else {
		element.element.classList.remove("off");
	}

	requestAnimationFrame(f);
} });

const signal = {
	store: new SignalElement(".signal.store")
}
function onCustomMessage(event){
	const [ type, data ] = event.data;

	if(type == 2){
		signal.store.signal();
	}

	if(type == 7)
		return ;

	console.log(`Received: ${type} / ${data}`);
}

// In your main thread (index.html or similar)
window.addEventListener('geo-event', function(e) {
	// Emscripten workers postMessage to the 'window' or 'self' 
	// depending on the build.
	if(e.detail && e.detail.data && !isNaN(e.detail.data[0])){
		onCustomMessage(e.detail);
	}
});

async function init(){
	const [
		GeomancyModule
	] = await Promise.all([
		GEOMANCY({
			preRun: [(module) => {
				Geomancy = { Geomancy: module };
			}],
			print: function(text){
				console.log(text);
			},
			printErr: function(text){
				console.error(text);
			},
			onRuntimeInitialized: function() {
				console.log("SDL3 Engine is ready!");
				//fsinit(Geomancy.Geomancy);
			}
		})
	]);

	const {
		Geo,
		GeoGets,
		GeoMedia,
		GeoPosition
	} = Geomancy = Object.assign(GEOMANCY_JS(GeomancyModule), {
		Geomancy: GeomancyModule
	});

	geom = new Geo();
	geom.position.x = 1;
	geom.position.y = 1;

	await media();

	const gdom = document.querySelector(".geomancy");
	const pad = document.querySelector(".geomancy .pad");
	pad.style.width = `${1280*100}px`;
	pad.style.height = `${1280*100}px`;

	gdom.addEventListener("scroll", function(ev){
		geom.position.x = ev.target.scrollLeft/2;
		geom.position.y = ev.target.scrollTop/2;
	});

	app = new App(Geomancy, geom);

}

function debugoff(){
	document.body.style.overflow = "hidden";
}

async function main(){
	debugoff();
	//await dskdbg();
	await init();
	/*await placeTile(3, 3, 0, 10);
	await placeTile(4, 3, 0, 10);
	await placeTile(5, 3, 0, 10);
	await placeTile(6, 3, 0, 10);
	await placeTile(7, 5, 0, 10);
	await placeTile(8, 3, 0, 10);
	await placeTile(9, 3, 0, 10);
	await placeTile(10, 4, 0, 10);
	await placeTile(11, 3, 0, 10);*/

	setInterval(function(){
		/*for(const el of document.querySelectorAll(".signal"))
			el.classList.toggle("off");*/
	}, 1000)

	const gdom = document.querySelector(".geomancy");
	let delv = 0;
	let lock = 0;
	let noscroll = 1;
	let next = [];
	let lx = 0;
	let ly = 0;
	let tilev = 0;
	let tilelayer = 0;
	gdom.addEventListener("touchmove", async function place(ev){
		//alert([ ev.clientX, ev.clientY ]);
		if(noscroll < 0)
			ev.preventDefault();
		else
			return ;

		if(lock)
			return next.push(ev);

		const t = ev.changedTouches[0];
		//const t = ev;
		const tx = ~~((geom.position.x + t.clientX) / 32);
		const ty = ~~((geom.position.y + t.clientY) / 32);

		if((lx == tx) && (ly == ty))
			return ;

		lx = tx;
		ly = ty;

		lock = 1;
		Geomancy.Geomancy._geo_lock(geom.ctxp);
		//console.log("ENTRY");

		let code;

		if(delv){ if((code = await app.paint(
			tx,
			ty,
			tilev,
			tilelayer
		))){
			console.log("SQLITE3 WRITE BLOCKED", code);
			for(const { text } of geom.integrity()){
				console.log("SQLITE3 INTEGRITY", text);
			}
			console.log(geom.error());
		} console.log("+ " + code); } else {
			code = await app.scrape(
				tx,
				ty,
				tilelayer
			);
		}

		Geomancy.Geomancy._geo_unlock(geom.ctxp);
		//console.log("OK");
		if(next[0]){
			requestAnimationFrame(async function(){
				await place(next.shift());

				lock = 0;
			})
		} else {
			//Geomancy.Geomancy._geo_unlock(geom.ctxp);
			lock = 0;
		}
	});

	const mode = document.querySelector(".mode");
	const center = document.querySelector(".center");
	center.addEventListener("click", async function(ev){
		if(mode.textContent == "paint")
			mode.textContent = "move";
		else
			mode.textContent = "paint";

		noscroll = noscroll * -1;
	});

	const dd = new RoteDropDown([
		"Null"
	], {
		autoExpand: false
	});
	dd.style.position = "fixed";
	dd.style.top = "0px";
	dd.style.left = "0px";
	dd.append(document.body);

	dd.on("select", function(el){
		console.log(el.textContent);
		//alert("selected " + el.textContent);
	});

	const tilep = [
		[ "teal", "green", 1 ],
		[ "cyan", "lightBlue", 0 ]
	];
	const tile = document.querySelector(".tile");
	tile.addEventListener("click", async function(){
		dd.clear([
			"Water",
			"Plain"
		]);

		dd.toggle();

		tilev++;
		tilev = tilev % 2;
		const [ base, mix, layer ] = tilep[tilev];

		tile.style.setProperty("--conic-color", base);
		tile.style.setProperty("--conic-color2", mix);
		tilelayer = layer;
	});

	const del = document.querySelector(".delete");
	del.addEventListener("click", async function(){
		let base, mix;
		if(delv == 1){
			base = "red";
			mix = "darkRed";
			delv = 0;
		} else {
			base = "teal";
			mix = "green";
			delv = 1;
		}

		del.style.setProperty("--conic-color", base);
		del.style.setProperty("--conic-color2", mix);
	});

	let savev = 0;
	const save = document.querySelector(".save");
	save.addEventListener("click", async function(){
		let base, mix;
		if(savev == 1){
			base = "red";
			mix = "darkRed";
			savev = 0;
		} else {
			base = "teal";
			mix = "green";
			savev = 1;
		}

		save.style.setProperty("--conic-color", base);
		save.style.setProperty("--conic-color2", mix);

		if(confirm("Download?")){
			await geom.opfs.download(
				"geodbx.sqlite3",
				`geodbx_${Date.now().toString(16)}.sqlite3`
			);
		} else if(confirm("Upload?")){
			await geom.opfs.upload(
				"geodbx.sqlite3"
			);

			window.location.reload();
		}
	});

	for(const el of [
		".memory",
		".store",
		".error"
	].map(el => document.querySelector(el))) el.classList.toggle("off");
}

window.addEventListener("load", main);




















/*
const tileCache = [];
let tileClock = 0;
requestAnimationFrame(function h(){
	if(++tileClock % 60 != 0){
		return requestAnimationFrame(h);
	}

	if(!geom)
		return requestAnimationFrame(h);

	tileClock = 0;
	tileCache.splice(0, tileCache.length);
	for(const tile of geom.read()){
		if(tile.image % 9 != 0)
			continue ;

		tileCache.push({
			x: tile.x,
			y: tile.y,
			z: tile.z,
			id: tile.id,
			clean(){},
			remove(){}
		});
	}

	console.log("Cache refresh");

	requestAnimationFrame(h);
});

async function placeTile(x, y, type = 0, layer){
	for(const tile of tileCache){
		//console.log([ tile.x, tile.y, x, y ].join(', '))
		if(x == ~~(tile.x/32)){
			if(y == ~~(tile.y/32)){
				//return alert(`${x}, ${y} occupied.`);
				//return remove();
				//remove();

				console.log("COLLISION ID:", tile.id);

				return console.log("COLLISION ",
					x, tile.x / 32,
					y, tile.y / 32
				);
			}
		}
		//return ;
	}

	console.log("CARR!");

	let code = 0;
	function insert(...args){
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
	//console.log(layer);
	//console.log("begin");
	const data = [ x, y, layer ];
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

	tileCache.push({
		x: x * 32, y: y * 32, z: layer,
		clean(){},
		remove(){}
	});

	//console.log("done");
}
*/



//window.alert = () => console.log("Alert disabled");
false && window.addEventListener("load", async function(){
	const [
		Geomancy
	] = await Promise.all([
		GEOMANCY({
			preRun: [(module) => {
				// Create the mount point directory
				module.FS.mkdir('/data');

				// Mount the OPFS backend to that directory
				// 'opfs' is a built-in identifier in WasmFS
				module.FS.mount(module
					.FS
					.filesystems
					.OPFS,
					{},
					'/data'
				);
			}],
			print: function(text){
				console.log(text);
			},
			printErr: function(text){
				console.error(text);
			},
			onRuntimeInitialized: function() {
				console.log("SDL3 Engine is ready!");
			}
		})
	]);

	const {
		Geo,
		GeoGets,
		GeoMedia,
		GeoPosition
	} = GEOMANCY_JS(Geomancy);

	//await timer(10);
	const geomancy = new Geo();
	const position = new GeoPosition();
	const geom = document.querySelector(".geomancy");
	geom.addEventListener("scroll", function(ev){
		position.x = ev.target.scrollLeft/2;
		position.y = ev.target.scrollTop/2;
	});

	position.x = 1;
	position.y = 1;

	let i = 0;
	function place(x, y){
		const ex = ~~((position.x + x) / 32);
		const ey = ~~((position.y + y) / 32);

		/* THIS LOOP CAUSES SEGFAULT */
		for(const { x, y, remove, clean } of geomancy.read()){
			console.log([ x, y, ex, ey ].join(', '))
			if(ex == ~~(x/32)){
				if(ey == ~~(y/32)){
					//return alert(`${x}, ${y} occupied.`);
					//return remove();
					//remove();
					return clean();
				}
			}
			//return ;
		}

		console.log("CARR!");

		const carr = [ 0, 0, 0 ];
		carr[i % 3] = 255;

		const img = 1 + (i % 2);

		geomancy.insert(ex, ey,
			img,
			Geo.rgba(...carr, 255),
			7,
			[ 34, 65 ]
		);

		i++;
	}
	geom.addEventListener("click", function(ev){
		//alert([ ev.clientX, ev.clientY ]);
		place(ev.clientX, ev.clientY);
	});

	let j = 0;
	requestAnimationFrame(function stress(){
		if(j++ % 100 == 0)
			place(Math.random() * 360, Math.random() * 720);
		requestAnimationFrame(stress);
	})

	const pad = geom.querySelector(".pad");
	pad.style.width = `${1280*100}px`;
	pad.style.height = `${1280*100}px`;

	function test_insert(){
	geomancy.insert(2, 2, 1, Geo.rgba(255, 0, 0, 255), 7, [ 34, 65 ]);
	geomancy.insert(3, 2, 1, Geo.rgba(0, 255, 0, 255), 8, [ 44, 265 ]);
	geomancy.insert(4, 2, 0, Geo.rgba(0, 0, 255, 255), 9, [ 84, 765 ]);
	geomancy.insert(5, 3, 0, Geo.rgba(0, 255, 0, 255), 10, [ 94, 465 ]);
	geomancy.insert(6, 3, 0, Geo.rgba(255, 0, 0, 255), 11, [ 104, 365 ]);
	geomancy.insert(7, 3, 0, Geo.rgba(0, 255, 0, 255), 12, [ 924, 265 ]);
	}

	setTimeout(function(){ return ;
		for(const {
			id,
			x,
			y,
			width,
			height,
			image,
			color,
			type,
			data
		} of geomancy.read()){
			alert("wap");
			alert([
				id,
				x,
				y,
				width,
				height,

				image,
				color,
				type,
				data
			].join(', '));
		}

	}, 2000);

	setTimeout(function(){
		test_insert();
	}, 1000);

	const [ ui, waiter ] = geomancy.media.ui();
	document.body.appendChild(ui);
	/*ui.style.position = "fixed";
	ui.style.bottom = "0px";
	ui.style.left = "100px";
	ui.style.width = "100px";
	ui.style.height = "100px";
	ui.style.zIndex = "970";*/

	new Promise(async function(res){ res();
		await geomancy.media.setPNG("res/bread32.png", 1, 1);
		await geomancy.media.setPNG("res/staff32.png", 2, 1);
		//await geomancy.media.setPNG(await waiter, 2, 1);

		geomancy.media.reload();
	});

	alert("Geomancy: OK");
});
