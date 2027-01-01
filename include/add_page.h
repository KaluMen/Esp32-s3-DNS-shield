#pragma once
#include <pgmspace.h>

static const char ADD_PAGE[] PROGMEM = R"HTML(<!doctype html>
<html lang="sr"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>DNS Shield domeni</title>
<style>
:root{color-scheme:dark}
body{margin:0 auto;max-width:760px;padding:24px 16px;background:#141526;color:#f2f3fa;font:15px/1.5 system-ui,sans-serif}
a{color:#21d4d9}h2{font-size:16px;margin-top:32px}
input,button{font:inherit;color:inherit;background:#1e2038;border:1px solid #2a2d4a;border-radius:20px;padding:6px 14px}
button{cursor:pointer}input{width:min(320px,100%)}
table{width:100%;border-collapse:collapse}td{padding:6px;border-bottom:1px solid #2a2d4a;word-break:break-all}
td+td{text-align:right;white-space:nowrap}.b{color:#b18cff}
</style></head><body>
<a href="/">Nazad na dashboard</a>
<h1>Domeni</h1>
<input id="domain" placeholder="primer.com"> <button id="add">Blokiraj</button> <button id="free">Dozvoli</button>
<p id="msg" role="status"></p>
<h2>Viđeni u poslednjih 200 upita</h2>
<button id="reload">Osveži</button><table id="seen"></table>
<h2>Moja pravila</h2><table id="mine"></table>
<script>
const $ = id => document.getElementById(id);

function row(table, name, label, css, action) {
  const tr = $(table).insertRow();
  const td = tr.insertCell();
  td.textContent = name;
  td.className = css;
  const b = document.createElement('button');
  b.textContent = label;
  b.onclick = () => change(name, action);
  tr.insertCell().append(b);
}

async function load() {
  try {
    const d = await (await fetch('/api/domains')).json();
    $('seen').replaceChildren();
    $('mine').replaceChildren();
    for (const x of d.domains)
      row('seen', x.n, x.b ? 'Odblokiraj' : 'Blokiraj', x.b ? 'b' : '', x.b ? 'allow' : 'block');
    for (const n of d.block) row('mine', n, 'Obriši (blokiran)', 'b', 'remove');
    for (const n of d.allow) row('mine', n, 'Obriši (dozvoljen)', '', 'remove');
  } catch {
    $('msg').textContent = 'Nema veze sa uređajem';
  }
}

async function change(name, action) {
  const r = await fetch('/api/rule', {method: 'POST', headers: {'X-Shield': '1'},
    body: new URLSearchParams({name, action})}).catch(() => null);
  $('msg').textContent = r && r.ok ? 'Sačuvano: ' + name : 'Nije sačuvano, proveri domen';
  load();
}

const typed = () => $('domain').value.trim().toLowerCase().replace(/^https?:\/\//, '').split('/')[0].replace(/^www\./, '');
$('add').onclick = () => change(typed(), 'block');
$('free').onclick = () => change(typed(), 'allow');
$('reload').onclick = load;
load();
</script>
</body></html>)HTML";
