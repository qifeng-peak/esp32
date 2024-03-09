var SSID = 'guli';
var PASS = '123456789';

var wifi = require('wifi');
var nvsFlash = require('nvs_flash');

console.log('wifi app init');

function wifi_event(name, id, data) {
    console.log('receive event: %s %d %j', name, id, data);
    var ret;
    if (name === wifi.EVENT_NAME.WIFI_EVENT) {
        if (id === wifi.WIFI_EVENT_CODE.WIFI_EVENT_STA_START) {
            ret = wifi.connect();
            console.log('wifi connecting to AP', ret);
        }
    }
}

nvsFlash.init();
wifi.init(wifi.WIFI_MODE.STA);
wifi.setEventListener(wifi_event);
wifi.addListenEvent(wifi.EVENT_NAME.WIFI_EVENT);
wifi.addListenEvent(wifi.EVENT_NAME.IP_EVENT);
wifi.setMode(wifi.WIFI_MODE.STA);
wifi.setConfig(wifi.WIFI_MODE.STA, {
    ssid: SSID,
    password: PASS,
    auth: wifi.WIFI_AUTH_MODE.WIFI_AUTH_WPA2_PSK
});
wifi.start();
console.log('wifi start');