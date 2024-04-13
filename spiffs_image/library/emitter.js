'use strict';

var Emitter = (function () {
    const __defaultNamespace = "default";
    var namespaceCache = {};

    /**
     * 用于表示事件被投递的优先级
     */
    var EventPriority = {
        Low: 1,
        Normal: 2,
        High: 3,
    };

    /**
     * 持续订阅某个事件以及接收事件的回调处理
     * @param {string 发送的事件} event 
     * @param {asyncCallback<Any> 接收订阅事件时的回调处理} fn 
     * @param {EventPriority 事件处理优先级} priority 
     * @param {Object 指定命名空间的事件集合} listeners
     */
    function _on(event, fn, priority, listeners) {
        if (!listeners[event]) {
            listeners[event] = [];
        }
        listeners[event].push({ fn: fn, priority: priority || EventPriority.Normal });
    }

    /**
     * 单次订阅某个事件以及接收事件的回调处理，接收到回调处理后自动取消订阅
     * @param {string 发送的事件} event 
     * @param {asyncCallback<Any> 接收订阅事件时的回调处理} fn
     * @param {EventPriority 事件处理优先级} priority 
     * @param {Object 指定命名空间的事件集合} listeners
     */
    function _once(event, fn, priority, listeners) {
        function onceFn() {
            fn.apply(null, arguments);
            _off(event, onceFn, listeners);
        }
        _on(event, onceFn, priority, listeners);
    }

    /**
     * 取消订阅某个事件
     * @param {string 发送的事件} event 
     * @param {syncCallback<Any> 取消订阅事件时的回调函数} fn 
     * @param {Object 指定命名空间的事件集合} listeners
     * @returns 
     */
    function _off(event, fn, listeners) {
        if (!listeners[event]) return;

        if (!fn) {
            delete listeners[event];
            return
        }
        var i = listeners[event].length;
        while (i--) {
            if (listeners[event][i].fn === fn) {
                listeners[event].splice(i, 1);
                break
            }
        }
    }

    /**
     * 发送一个事件到事件队列
     * @param {string 发送的事件} event 
     * @param {object|string 事件携带的数据} data 
     * @param {Object 指定命名空间的事件集合} listeners
     * @returns 
     */
    function _emit(event, data, listeners) {
        if (!listeners[event]) return false;

        var listenersCopy = listeners[event].slice();
        listenersCopy.sort(function (a, b) {
            return a.priority - b.priority;
        });

        var i = listenersCopy.length
        while (i--) {
            listenersCopy[i].fn(data);
        }
        return true
    }

    function _init(namespace) {
        namespace = namespace || __defaultNamespace;
        if (!namespaceCache[namespace]) {
            var listeners = {};
            namespaceCache[namespace] = {
                on: function (event, fn, priority) {
                    _on(event, fn, priority, listeners);
                    return {
                        unsubscribe: function () {
                            _off(event, fn, listeners)
                        }
                    }
                },
                once: function (event, fn, priority) {
                    _once(event, fn, priority, listeners);
                },
                off: function (event, fn) {
                    _off(event, fn, listeners);
                },
                emit: function (event, data) {
                    return _emit(event, data, listeners);
                }
            };
        }
        return namespaceCache[namespace];
    }

    return Object.freeze({
        init: _init,
        on: function (event, fn, priority) {
            var namespace = this.init();
            return namespace.on(event, fn, priority)
        },
        once: function (event, fn, priority) {
            var namespace = this.init();
            namespace.once(event, fn, priority)
        },
        off: function (event, fn) {
            var namespace = this.init();
            namespace.off(event, fn)
        },
        emit: function (event, data) {
            var namespace = this.init();
            return namespace.emit(event, data);
        },
        EventPriority: EventPriority,
    });
})();

module.exports = Emitter;
