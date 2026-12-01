// No browser is launched. This validates generated control logic against a
// minimal DOM/timer surrogate; it does not establish browser compatibility.
const fs = require('node:fs');
const vm = require('node:vm');
const assert = require('node:assert/strict');
const file = process.argv[2];
assert.ok(file, 'Usage: node gauge_preview_controls_tests.cjs <generated-index.html>');
const match = fs.readFileSync(file, 'utf8').match(/<script>([\s\S]*?)<\/script>/);
assert.ok(match, 'generated script exists');
const elements = new Map();
let interval = null;
let visibility = null;
const document = {
    hidden: false,
    getElementById(id) {
        if (!elements.has(id)) elements.set(id, {value: '0', textContent: '', innerHTML: '', disabled: false});
        return elements.get(id);
    },
    addEventListener(name, callback) {
        if (name === 'visibilitychange') visibility = callback;
    }
};
vm.runInNewContext(match[1], {
    document,
    setInterval(callback) { interval = callback; return 1; },
    clearInterval() { interval = null; }
});
const el = id => elements.get(id);
assert.equal(el('title').textContent, 'Startup');
assert.equal(el('previous').disabled, true);
el('next').onclick();
assert.equal(el('title').textContent, 'Current telemetry');
assert.ok(el('screen').innerHTML.includes('>1500</text>'));
el('step').value = '4';
el('step').oninput();
assert.equal(el('title').textContent, 'Loss, exact deadline');
assert.ok(el('screen').innerHTML.includes('STALE'));
assert.ok(!el('screen').innerHTML.includes('>1500</text>'));
el('previous').onclick();
assert.equal(el('title').textContent, 'Loss, before deadline');
el('play').onclick();
assert.ok(interval);
interval();
assert.equal(el('title').textContent, 'Loss, exact deadline');
document.hidden = true;
visibility();
assert.equal(interval, null);
el('step').value = '11';
el('step').oninput();
assert.equal(el('next').disabled, true);
el('play').onclick();
assert.equal(el('title').textContent, 'Startup');
el('play').onclick();
assert.equal(interval, null);
console.log('PASS: replay startup, navigation, slider, stale pixels, play/pause, end boundary, replay reset and hidden-document pause (DOM/timer surrogate)');
