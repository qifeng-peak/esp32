var events = require('/library/emitter.js');
var namespace = "test_events";

events.init(namespace).on("events", (msg) => {
    console.log("msg = ", msg);
}, events.EventPriority.Normal);

events.init(namespace).emit("events", "Hello World...");