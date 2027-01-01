#pragma once
#include <pgmspace.h>

static const char DASHBOARD[] PROGMEM = R"HTML(<!doctype html>
<html lang="sr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>DNS Shield</title>
<style>
:root{color-scheme:dark;--bg:#141526;--line:#2a2d4a;--text:#f2f3fa;--dim:#9194b3;--cyan:#21d4d9;--violet:#b18cff}
body{margin:0;background:var(--bg);color:var(--text);font:15px/1.5 system-ui,sans-serif}
main{max-width:760px;margin:auto;padding:24px 16px}
header{display:flex;justify-content:space-between;flex-wrap:wrap;gap:8px}
h1{margin:0;font-size:20px}
h2{font-size:16px;margin:32px 0 8px}
#state,.dim{color:var(--dim)}
#ring{--p:0;width:min(280px,75vw);aspect-ratio:1;margin:32px auto;border-radius:50%;display:grid;place-items:center;
 background:conic-gradient(from 225deg,var(--cyan),var(--violet) calc(var(--p)*2.7deg),var(--line) 0 270deg,#0000 0)}
#ring>div{width:88%;aspect-ratio:1;border-radius:50%;background:var(--bg);display:grid;place-content:center;text-align:center}
#pct{font-size:64px;font-weight:200;line-height:1}
.row{display:grid;grid-template-columns:repeat(3,1fr);text-align:center;border-block:1px solid var(--line);padding:16px 0}
.row b{display:block;font-size:28px;font-weight:300}
.scroll{overflow-x:auto}
table{width:100%;border-collapse:collapse}
td{padding:8px 6px;border-bottom:1px solid var(--line);white-space:nowrap}
td:nth-child(2){white-space:normal;word-break:break-all;width:100%}
.block{color:var(--violet)}
.ok{color:var(--cyan)}
</style>
</head>
<body>
<main>
<header><h1>DNS Shield</h1><a href="/add" style="color:var(--cyan)">Domeni</a><span id="state">Povezivanje…</span></header>
<div id="ring"><div><span id="pct">0%</span><span class="dim">blokirano</span></div></div>
<div class="row">
<div><b id="total">0</b><span class="dim">ukupno</span></div>
<div><b id="blocked" class="block">0</b><span class="dim">blokirano</span></div>
<div><b id="forwarded" class="ok">0</b><span class="dim">prosleđeno</span></div>
</div>
<p class="dim" id="device"></p>
<h2>Poslednji upiti</h2>
<div class="scroll"><table><tbody id="events"></tbody></table></div>
</main>
<script>
const $ = id => document.getElementById(id);
const time = s => s < 60 ? s + ' s' : s < 3600 ? Math.floor(s / 60) + ' min' : Math.floor(s / 3600) + ' h ' + Math.floor(s % 3600 / 60) + ' min';

async function refresh() {
  try {
    const d = await (await fetch('/api/stats', {signal: AbortSignal.timeout(5000)})).json();
    const p = d.total ? Math.round(d.blocked / d.total * 100) : 0;
    $('pct').textContent = p + '%';
    $('ring').style.setProperty('--p', p);
    for (const k of ['total', 'blocked', 'forwarded']) $(k).textContent = d[k];
    $('device').textContent = `IP ${d.ip}, signal ${d.rssi} dBm, radi ${time(d.uptime)}`;
    $('state').textContent = 'Povezano';
    $('events').replaceChildren(...d.events.map(e => {
      const tr = document.createElement('tr');
      for (const [text, css] of [[e.blocked ? 'Blokiran' : 'Dozvoljen', e.blocked ? 'block' : 'ok'],
                                 [e.name], [e.ip, 'dim'], ['pre ' + time(e.ago), 'dim']]) {
        const td = tr.insertCell();
        td.textContent = text;
        td.className = css || '';
      }
      return tr;
    }));
  } catch {
    $('state').textContent = 'Nema veze sa uređajem';
  }
  setTimeout(refresh, 3000);
}
refresh();
</script>
</body>
</html>)HTML";
