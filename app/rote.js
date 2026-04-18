class EventSystem {
	constructor(){
		this._events = [];
	}
}

EventSystem.prototype.prependListener = function(name, f){
	return this._events[name]
		? this._events[name].unshift(f)
		: this._events[name] = [ f ]
	;
}

EventSystem.prototype.removeListener = function(name, f){
	return this._events[name]
		&& this._events[name].splice(this._events[name].indexOf(f), 1)
	;
}

EventSystem.prototype.on = function(name, f){
	return this._events[name]
		? this._events[name].push(f)
		: this._events[name] = [ f ]
	;
}

EventSystem.prototype.once = function(name, f){
	const _this = this;
	return new Promise(function(rs, rj){
		_this.on(name, function f2(...args){
			_this.removeListener(name, f2);
			f && f.call(_this, ...args);
			rs();
		});
	});
}

EventSystem.prototype.emit = function(name, ...args){
	return (this._events[name] && [ ...this._events[name] ]
		.map(f => f.call(this, ...args))
	) || [];
}

class Rote {
	constructor(){
		throw RoteNoInstance();
	}
}

class RoteNoInstance extends Error {
	constructor(){
		super(`RoteError: This Class prohibit new`);
	}
}

class RoteUnimplemented extends Error {
	constructor(){
		super("RoteError: Unimplemented");
	}
}

class RoteBadArgument extends Error {
	constructor(type, target){
		super(`RoteError: Expected ${type}, got `
			+ `${!target ? target : target.constructor.name}`
		);
	}
}

class RoteMultiline {
	constructor(f){
		let string = f.toString()
			.split('/\*')[1];

		if(!string)
			return this.string = '';

		string = string
			.split('*\/')[0];

		return this.string = string;
	}
}

RoteMultiline.prototype.toString = function(){
	return this.string;
}

class RoteCSS extends EventSystem {
	constructor(rules, expects){
		super();

		const rcss = this;
		this.rules = rules;
		this.main = document.querySelector(".main-css");
		if(!this.main)
			window.addEventListener("DOMContentLoaded",
				function(ev){
					rcss.main = document
						.querySelector(".main-css");

					if(!rcss.main) rcss.main = document
						.createElement("style");

					rcss.apply();
				}
			);
		else
			this.apply();
	}
}

RoteCSS.prototype.apply = function(){
	this.main.sheet.insertRule(this.rules, this.main.sheet
		.cssRules
		.length
	);
}

class RoteElement extends EventSystem {
	constructor(element, dict){
		super();
		this.opt = {};

		if(!(element instanceof Element))
			this.generate(element);
		else
			this.object = element;

		if(dict) for(const [ k, v ] of Object.entries(dict)){
		 	this.set(k, v);
		 	this.opt[k] = v;
		}
	}
}

Object.defineProperties(RoteElement.prototype, {
	style: {
		get(){
			return this.object.style;
		}
	}
});

RoteElement.prototype.generate = function(){
	throw new RoteUnimplemented();
}

RoteElement.prototype.set = function(key, value){
	if(!value)
		return ;

	this.style.setProperty(`--${key}`, value);
}

RoteElement.prototype.append = function(target){
	if(typeof target == "string"){
		target = document.querySelector(target);
	}

	if(!(target instanceof Element)){
		throw new RoteBadArgument("String|Element", target);
	}

	target.appendChild(this.object);
}

class RoteDropDown extends RoteElement {
	constructor(element, dict = {}){
		super(element, dict);
	}
}

RoteDropDown.style = new RoteCSS(`@media all {
	.rote.drop-down {
		background-color: rgba(34, 200, 166, 0.6);
		border-radius: 6px;
		margin: 0.1em;
	}

	.rote.drop-down ul {
		max-height: var(--max-height, 2em);
		line-height: 0em;
		overflow-y: hidden;
		z-index: 999;
		display: var(--display, inline-block);
		transition:
			line-height 0.5s,
			max-height 0.5s
		;
		overflow: hidden;
		padding: 1em;
		padding-top: 0.2em;
		padding-bottom: 0.2em;
	}

	.rote.drop-down.expand ul {
		max-height: 1000vh;
		line-height: var(--line-height, 2em);
		transition:
			line-height 0.5s,
			max-height 0.5s
		;
	}

	.rote.drop-down li {
		opacity: 0;
		transition:
			opacity 0.2s
		;
	}

	.rote.drop-down.expand li {
		opacity: 1;
	}

	.rote.drop-down li {
		background: linear-gradient(
			to bottom,
			rgba(255,255,255,0.3) 0%,
			rgba(255,255,255,0.1) 50%,
			rgba(0,0,0,0.1) 51%,
			rgba(0,0,0,0.0) 100%
		), #4a687A;
		color: white;
		font-weight: bold;
		text-align: center;
		font-size: 0.7em;
		padding: 0.5em;
		padding-top: 0.1em;
		padding-bottom: 0.1em;
		margin: 0.2em;
		margin-bottom: 0.5em;
		list-style-type: none;
		border-radius: 6px;
	}

	.rote.drop-down li.select {
		background: linear-gradient(
			to bottom,
			rgba(255,255,255,0.3) 0%,
			rgba(255,255,255,0.1) 50%,
			rgba(0,0,0,0.1) 51%,
			rgba(0,0,0,0.0) 100%
		), #3a4853;
	}
}`, [
	"max-height",
	"line-height",
	"display"
]);

RoteDropDown.prototype.toggle = function(expand){
	const obj = this.object;
	if(expand == 1)
		obj.classList.add("expand");
	else if(expand === 0)
		obj.classList.remove("expand");
	else
		obj.classList.toggle("expand");
}

RoteDropDown.prototype.generate = function(options){
	const drop = this;
	const obj = this.object = document.createElement("div");
	function toggle(expand){
		if(drop.opt.autoExpand !== false)
			drop.toggle(expand);
	}

	const ul = this.ul = document.createElement("ul");
	obj.appendChild(ul);
	obj.classList.add("rote", "drop-down");
	obj.addEventListener("pointerdown", function(ev){
		drop.emit("pointerdown", ev, toggle);

		if(ev.target.parentElement == ul){
			ev.target.classList.add("select");
			drop.emit("select", ev.target, toggle, ev);
		}
	});
	obj.addEventListener("pointerup", function(){
		toggle();
	});

	window.addEventListener("pointerup", function(){
		for(const el of obj.querySelectorAll("*.select")){
			el.classList.remove("select");
		}
	});

	this.clear(options);
}

RoteDropDown.prototype.clear = function(options){
	this.ul.textContent = '';
	let current = document.createElement("li");
	let next = current.cloneNode(1);
	let copt = null;

	while(copt = options.shift()){
		this.ul.appendChild(current);
		const [ cls, text ] = copt.split(':');
		current.textContent = text || cls;
		current.classList.add(cls);
		current = next.cloneNode(1);
	}
}
