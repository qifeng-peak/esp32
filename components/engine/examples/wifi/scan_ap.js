var wifi = require('wifi');
var nvsFlash = require('nvs_flash');
var espERROR = require('esp_error');

console.log('wifi app init');

function wifi_event(name, id, data) {
    console.log('receive event: %s %d %j', name, id, data);

    if (name === wifi.EVENT_NAME.WIFI_EVENT) {
        if (id === wifi.WIFI_EVENT_CODE.WIFI_EVENT_SCAN_DONE) {
            console.log('wifi scan done');
        }
    }
}

nvsFlash.init();
wifi.init(wifi.WIFI_MODE.STA);
wifi.setEventListener(wifi_event);
wifi.addListenEvent(wifi.EVENT_NAME.WIFI_EVENT);
wifi.setMode(wifi.WIFI_MODE.STA);
wifi.start();

console.log('wifi start');

var ret = wifi.scanASync({
    channel: 0,
    showHidden: false,
    scanType: wifi.SCAN_TYPE.ACTIVE
});
if (typeof ret === 'number') {
    console.log('wifi scan error', espERROR.esp_err_to_name(ret));
} else {
    console.log('wifi scan result', ret);
}