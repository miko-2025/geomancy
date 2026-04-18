//window.alert = () => console.log("Alert disabled");
window.addEventListener("load", async function(){
	const [
		Geomancy
	] = await Promise.all([
		GEOMANCY({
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
