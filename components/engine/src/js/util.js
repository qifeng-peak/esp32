'use strict';

function isString(arg) {
    return typeof arg === 'string';
}

function jsonReplacer(key, value) {
    return value;
}

function format(s) {
    if (!isString(s)) {
        var arrs = [];
        for (var i0 = 0; i0 < arguments.length; ++i0) {
            arrs.push(this.formatValue(arguments[i0]));
        }
        return arrs.join(' ');
    }

    var i = 1;
    var args = arguments;
    var arg_string;
    var str = '';
    var start = 0;
    var end = 0;

    while (end < s.length) {
        if (s.charAt(end) !== '%') {
            end++;
            continue;
        }

        str += s.slice(start, end);

        switch (s.charAt(end + 1)) {
            case 's':
                arg_string = String(args[i]);
                break;
            case 'd':
                arg_string = Number(args[i]);
                break;
            case 'j':
                try {
                    arg_string = JSON.stringify(args[i]);
                } catch (_) {
                    arg_string = '[Circular]';
                }
                break;
            case '%':
                str += '%';
                start = end = end + 2;
                continue;
            default:
                str = str + '%' + s.charAt(end + 1);
                start = end = end + 2;
                continue;
        }

        if (i >= args.length) {
            str = str + '%' + s.charAt(end + 1);
        } else {
            i++;
            str += arg_string;
        }

        start = end = end + 2;
    }

    str += s.slice(start, end);

    while (i < args.length) {
        str += ' ' + formatValue(args[i++]);
    }

    return str;
}

function formatValue(v) {
    if (v === undefined)
        return 'undefined';
    if (v === null)
        return 'null';

    if (v instanceof Error) {
        return v.name + ': ' + v.message + '\n' + v.stack;
    }

    if (v instanceof Date) {
        return v.toString();
    }

    if (Array.isArray(v)) {
        return '[ ' + v.map(formatValue).join(', ') + ' ]';
    }
    if (typeof v === 'object') {
        return JSON.stringify(v, jsonReplacer, 2);
    }
    return v.toString();
}

exports.isString = isString;
exports.format = format;
exports.formatValue = formatValue;
