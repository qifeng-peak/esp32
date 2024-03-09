'use strict';

var Native = require('native');
var path = Native.require('path');

function NodeModule(id, parent) {
    this.id = id;
    this.exports = {};
    this.filename = null;
    this.parent = parent;
}

NodeModule.cache = {};

NodeModule.resolveModulePath = function (id, parent) {
    if (process.builtin_modules[id]) {
        return id;
    }

    if (parent && id === parent.id) {
        return false;
    }

    var filepath = false;
    if (id[0] === '/') {
        filepath = id;
    } else if (!parent) {
        filepath = path.join(process.cwd(), id);
    } else {
        var root = path.dirname(parent.filename);
        filepath = path.join(root, id);
    }

    return filepath;
}

NodeModule.prototype.require = function (id) {
    return NodeModule.load(id, this);
}

NodeModule.load = function (id, parent) {
    var modulePath = NodeModule.resolveModulePath(id, parent);
    var cachedModule = NodeModule.cache[modulePath];
    if (cachedModule) {
        return cachedModule.exports;
    }
    if (process.builtin_modules[id]) {
        return Native.require(id)
    }

    if (!modulePath) {
        throw new Error('Module not found: ' + id)
    }

    var module = new NodeModule(id, parent);
    module.filename = modulePath;
    NodeModule.cache[modulePath] = module;

    var ext = path.extname(modulePath);
    if (ext === '.json') {
        var source = process.readSource(modulePath);
        module.exports = JSON.parse(source);
    } else {
        module.compile();
    }

    return module.exports;
}

NodeModule.prototype.compile = function () {
    var __filename = this.filename;
    var __dirname = path.dirname(__filename);
    var fn = process.compile(__filename);

    var _require = this.require.bind(this);
    _require.cache = NodeModule.cache;

    fn.apply(this.exports, [
        this.exports,             // exports
        _require,                 // require
        this,                     // module
        undefined,                // native
        __filename,               // __filename
        __dirname                 // __dirname
    ]);
}

NodeModule.runMain = function () {
    NodeModule.load('/index.js', undefined);
}

module.exports = NodeModule;