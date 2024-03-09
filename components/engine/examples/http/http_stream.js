var SSID = 'guli';
var PASS = '123456789';

var wifi = require('wifi');
var HttpClient = require('http_client');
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
    if (name === wifi.EVENT_NAME.IP_EVENT) {
        if (id === wifi.IP_EVENT_CODE.IP_EVENT_STA_GOT_IP) {
            setTimeout(function () {
                request();
            }, 3000);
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

function request() {
    console.log('start request http...');
    var client = new HttpClient.ClientRequest({
        url: 'http://httpbin.org/get',
        timeout: 3000,
        authType: 0,
        method: 0,
        transportType: 1
    });
    console.log('create httpRequestClient');
    var ret = client.open(0);

    console.log('httpclient open', ret);

    var contentLength = client.fetchHeaders();
    console.log('httpclient fetch headers', contentLength);

    var httpStatus = client.getStatusCode();
    console.log('httpclient response http code', httpStatus);

    if (httpStatus === 200) {
        var response = client.read(contentLength);
        if (typeof response === 'number') {
            console.log('httpclient read response error', response);
        } else {
            console.log('httpclient response:', response);
        }
    }
}