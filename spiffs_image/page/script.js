module.exports = {
    onCreate() {
        console.info("Pagelication onCreate");

        var uiControl = require('ui');

        var cont = new uiControl.createDom(null, "div");
        cont.setDomStyle("width", 240, 0);
        cont.setDomStyle("height", 280, 0);
        cont.setDomStyle("align", 9, 0);

        var label = new uiControl.createDom(cont, "label");
        label.setDomAttr("text", "hello word");

        var button = new uiControl.createDom(cont, "button");
        button.setDomStyle("width", 100, 0);
        button.setDomStyle("height", 50, 0);
        button.setDomStyle("align", 9, 0);
        button.setDomStyle("radius", 5, 0);
        button.setDomStyle("background-color", "#FF7B00", 0);

        var button_label = new uiControl.createDom(button, "label");
        button_label.setDomAttr("text", "hello");
        button_label.setDomStyle("align", 9, 0);

        button.setDomEvent("click", (key) => {
            console.log("key =", key);
        });
    },

    onDestroy() {
        console.info("Pagelication onDestroy");
    }
};