LR"HTML(<!doctype html><html lang="ru"><meta charset="utf-8">
<style>
*{box-sizing:border-box}body{margin:0;background:#f3f5fa;color:#192742;font:15px "Segoe UI";--panel:white;--line:#e6eaf2;--muted:#596984;--accent:#3758ce;--soft:#eef2ff}
body.dark{background:#101622;color:#eef3ff;--panel:#1a2334;--line:#303b50;--muted:#a9b7d1;--accent:#aabfff;--soft:#293853}
header,footer,.row,.tools{display:flex;align-items:center;gap:14px}
header,footer{background:var(--panel);padding:12px 2.5%;border-bottom:1px solid var(--line)}
header strong{font-size:21px;letter-spacing:-.6px}header b,.mark{background:var(--soft);color:var(--accent);border-radius:12px;padding:10px 13px;font-size:19px}
.push{margin-left:auto}small,footer,p{color:var(--muted);font-size:14px}small{display:block;margin-top:4px}
button{border:none;border-radius:10px;background:var(--soft);color:var(--accent);font:600 14px "Segoe UI";padding:12px 17px;cursor:pointer}
button:hover{filter:brightness(.93)}.primary{background:#3659d6;color:white}
main{width:95%;max-width:1560px;margin:22px auto}
h1{font-size:29px;margin:0;letter-spacing:-1px}
.grid{display:grid;grid-template-columns:1.04fr 1.1fr 1fr;gap:14px;margin-top:20px;align-items:start}
section{min-width:0;background:var(--panel);border-radius:16px;border:1px solid var(--line);overflow:hidden}
h2{display:flex;align-items:center;margin:0;padding:0 16px;height:60px;font-size:clamp(15px,1.4vw,20px);letter-spacing:-.4px}
.row{border-top:1px solid var(--line);height:56px;padding:0 16px;gap:10px;font-size:14px}
.row:hover{background:var(--soft)}
.row div{min-width:0;line-height:1.2}
.row small{font-size:12px;margin:3px 0 0}
#recent .row{height:auto;min-height:56px;padding-block:6px}
#recent small{line-height:1.35;overflow-wrap:anywhere}
#recent .work{color:var(--accent)}
.full .strip b:hover{outline:2px solid var(--accent);outline-offset:1px}
#markTip{position:fixed;z-index:10;pointer-events:none;visibility:hidden;opacity:0;
 max-width:min(330px,calc(100vw - 20px));padding:12px 15px;border-radius:14px;
 background:var(--panel);border:1px solid var(--line);box-shadow:0 6px 24px #172e5826,0 1px 4px #172e5812;
 font-size:14px;line-height:1.35;overflow-wrap:anywhere;transform:translateY(var(--shift,4px));
 transition:opacity .13s ease-out,transform .15s ease-out,visibility 0s .15s}
.dark #markTip{background:#202b40;border-color:#394966;box-shadow:0 8px 26px #05091280}
#markTip.visible{visibility:visible;opacity:1;transform:translateY(0);transition-delay:0s}
#markTip strong{display:block;font-weight:600}
#markTip small{font-size:12px;margin:6px 0 0}
#tipWeight{color:var(--accent);font-weight:600;white-space:nowrap}
#markTip #tipCaption{margin-top:10px;padding-top:8px;border-top:1px solid var(--line)}
#tipChange{display:flex;align-items:center;justify-content:space-between;gap:14px;margin-top:4px;font-variant-numeric:tabular-nums}
#tipDelta{font-size:12px;color:var(--accent);font-weight:600}
#tipAverage{white-space:nowrap}
@media(prefers-reduced-motion:reduce){#markTip{transition:none;transform:none}}
.row strong{margin-left:auto;white-space:nowrap;color:var(--accent);font-size:16px;font-variant-numeric:tabular-nums}
.row .mark{display:grid;place-items:center;min-width:33px;height:33px;padding:0;border-radius:9px;font-size:16px}
.row .prev{font-size:13px;font-weight:400;color:var(--muted)}
#more{background:transparent;text-decoration:underline;text-underline-offset:4px;color:var(--accent);width:100%;margin-top:5px}
footer{position:relative;width:100%;z-index:3;border-top:1px solid var(--line);display:grid;grid-template-columns:1fr auto 1fr}
.release{display:flex;align-items:center;gap:9px;font-size:.94em;white-space:nowrap}
#checkUpdate{background:none;color:inherit;padding:0;font:inherit;font-weight:600;font-variant-numeric:tabular-nums}
#checkUpdate:hover{color:var(--accent);text-decoration:underline;text-underline-offset:3px}
.release i{width:3px;height:3px;background:currentColor;border-radius:50%}
@media(max-width:820px){footer{grid-template-columns:auto 1fr auto;gap:6px}.release{justify-self:center;gap:5px}}
@media(max-width:570px){footer{grid-template-columns:auto 1fr;padding-block:5px}.release{grid-row:2;grid-column:1/-1}}
@media(max-width:1050px){.grid{gap:7px}.row,h2{padding:0 9px}.row{font-size:13px;gap:6px}.row strong{font-size:14px}.prev{display:block;text-align:right}.row div{overflow-wrap:anywhere}}
@media(max-width:740px){main{min-width:710px}header,.tools{flex-wrap:wrap}footer{font-size:12px}}::-webkit-scrollbar{width:12px;height:12px}
::-webkit-scrollbar-track{background:#e8edfb}
::-webkit-scrollbar-thumb{background:linear-gradient(#7997fa,#6352cb);border:3px solid transparent;background-clip:padding-box;border-radius:20px}
::-webkit-scrollbar-thumb:hover{border-width:1px}


#compact,.full #recent,.full #more,.full #scores small{display:none}
.full #compact{display:block}
.full main{max-width:none;width:97%;margin:1vh auto 0}
.full header,.full footer{padding:0 1.5%;height:8vh}
.full footer{height:4vh}
.full .tools{height:7vh}
.full h1{font-size:clamp(18px,2.7vh,28px)}
.full .tools>div{display:flex;align-items:center;gap:14px}
.full .grid{margin-top:1vh;grid-template-columns:1.55fr 1.15fr 1fr;gap:1vw}
.full h2{height:7vh;padding:0 1vw}
.full .row{height:calc(70vh / var(--count));padding:0 1vw;font-size:clamp(12px,1.65vh,18px);gap:.5vw}
.full .row strong{font-size:clamp(13px,1.8vh,19px)}
.full .row div{line-height:1.05}
.full .prev{display:inline}
.full .strip{display:flex;gap:3px;margin-left:auto}
.full .strip b{font-size:clamp(12px,1.6vh,18px);width:min(1.65vw,2.9vh);line-height:min(3vh,2vw);border-radius:5px;text-align:center;background:var(--soft);color:var(--accent)}
.full .strip b:first-child{color:white;background:#405bd2}
.full header b,.full button{padding:6px 12px}
.full small{margin-top:0}
.full #status{font-size:13px}
@media(max-width:1300px){
 .full #compact .row>div:first-child{flex:0 0 29%;font-size:clamp(10px,1vw,13px);overflow-wrap:anywhere}
 .full .strip{gap:2px}
 .full .strip b{width:1.7vw;line-height:2.6vh}
}
html{overflow:hidden}
body{height:100vh;overflow:hidden;display:grid;grid-template-rows:minmax(0,1fr) auto;grid-template-columns:minmax(0,1fr)}
#viewport{overflow:auto;min-height:0}
html.dark{background:#101622;color-scheme:dark}
body.dark #viewport::-webkit-scrollbar{background:#101622;width:13px}
body.dark #viewport::-webkit-scrollbar-track{background:#182139;border-radius:12px}
body.dark #viewport::-webkit-scrollbar-thumb{background:linear-gradient(180deg,#65e1ce,#899dfc 65%,#b49aff) padding-box;border:3px solid transparent;border-radius:20px}
body.dark #viewport::-webkit-scrollbar-thumb:hover{border-width:2px}
.full .strip b{position:relative;display:grid;place-items:center;height:min(3.35vh,2.4vw);line-height:1}
.full .strip b:has(.weight){padding:0 .28em .25em 0}
.full .weight{position:absolute;bottom:1px;right:2px;font:600 clamp(8px,.93vh,12px)/1 "Segoe UI";font-variant-numeric:tabular-nums}
#error{color:#ac3227;background:#fff0eb;padding:7px 12px;border-radius:10px;font-size:13px;margin:auto;text-align:center}
.dark #error{color:#ffcbba;background:#482d33}
#error:empty{display:none}
section{position:relative}
.busy section::before,.busy section::after{content:"";position:absolute;pointer-events:auto}
.busy section::before{inset:0;z-index:1;background:rgba(143,151,164,.42);backdrop-filter:blur(3px)}
.dark.busy section::before{background:rgba(91,101,119,.52)}
.busy section::after{z-index:2;left:50%;top:min(50%,28vh);width:38px;height:38px;margin:-23px;border:4px solid #ffffff99;border-top-color:#3659d6;border-radius:50%;animation:turn .8s linear infinite}
.full.busy section::after{top:50%}
@keyframes turn{to{transform:rotate(360deg)}}
.tabs{display:inline-flex;position:relative;background:var(--soft);border-radius:14px;padding:4px}
.tabs:before{content:"";position:absolute;inset:4px 50% 4px 4px;background:#3659d6;border-radius:11px;transition:transform .24s ease}
.dark .tabs:before{background:#c7d5ff}
.tasks .tabs:before{transform:translateX(100%)}
.tabs button,.full .tabs button{position:relative;background:transparent;color:var(--muted);width:105px;font-size:17px;padding:8px;transition:color .22s}
.tabs button[aria-pressed=true]{color:white}
.dark .tabs button[aria-pressed=true]{color:#162348}
.tasks .grid,.tasks #status,body:not(.tasks) #week,body:not(.tasks) #days{display:none}
.tasks main{height:calc(100vh - 146px);margin:12px auto 0;display:flex;flex-direction:column;gap:12px}
.tasks.full main{height:85vh}
#week{display:flex;gap:8px;align-items:center;font-weight:600}
#week button{font-size:20px;padding:5px 12px}
button:disabled{opacity:.55;cursor:default}
#days{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));grid-template-rows:repeat(2,minmax(0,1fr));gap:12px;flex:1;min-height:0}
.day{display:flex;flex-direction:column;gap:6px;padding:12px 15px;overflow:hidden;border-radius:15px;background:var(--panel);border:1px solid var(--line);text-align:left;color:inherit;font-weight:400}
.day:hover{border-color:var(--accent)}
.day strong{display:flex;justify-content:space-between;font-size:16px;color:var(--accent)}
.day article{border-top:1px solid var(--line);padding-top:5px;min-height:0;flex:1;overflow:hidden}
.day article b,.day article span{display:block;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.day article span{color:var(--muted);font-size:13px;margin-top:2px}
.day.compact article b,.day.compact article span{display:inline;font-size:12px}
.day.compact article{white-space:nowrap;text-overflow:ellipsis;line-height:1.15;padding-top:3px}
.day.compact article b:after{content:" · "}
.day.summary{background:var(--soft);justify-content:center;gap:10px}
.day.summary strong{font-size:22px}
#days>p{grid-area:1/1/3/5;place-self:center;font-size:18px}
dialog{background:var(--panel);color:inherit;border:0;border-radius:18px;width:min(560px,90vw);max-height:80vh;padding:24px;overflow-wrap:anywhere}
dialog::backdrop{background:#10162288;backdrop-filter:blur(3px)}
dialog p{white-space:pre-wrap}
dialog button{float:right}
@media(max-height:740px){.day{gap:3px;padding:8px 10px}.day strong{font-size:14px}.day article{padding-top:2px}}
#week #range{font-size:14px;padding:10px 12px}
#calendar{width:362px;padding:18px}
#calendar button,.download{float:none}
.monthNav{display:flex;align-items:center;justify-content:space-between}
#month:first-letter{text-transform:uppercase}
.weekNames,#weeks button{display:grid;grid-template-columns:repeat(7,1fr);text-align:center;align-items:center;padding:0;width:100%;height:38px}
.weekNames{font-size:12px;color:var(--muted)}
#weeks{margin-bottom:12px}
#weeks button{background:transparent;color:inherit}
#weeks button:hover{background:var(--soft)}
#weeks button.chosen{background:#3659d6;color:white}
.other{opacity:.52}
.today{text-decoration:underline;text-underline-offset:4px}
.dayTitle,.full .dayTitle{display:flex;justify-content:space-between;align-items:center;background:transparent;padding:0;color:var(--accent)}
.day:not(.summary){cursor:pointer}
.check{float:left;accent-color:#5273e8;margin:0 7px 0 0;width:16px;height:16px;cursor:pointer}
article:has(.check:checked)>b,article:has(.check:checked)>span{opacity:.55;text-decoration:line-through}
#contents article{padding:14px 0;border-top:1px solid var(--line)}
#contents p{margin:6px 0 6px 23px}
.download,.full .download{padding:4px 0;font-size:13px;background:transparent;color:var(--accent);text-decoration:underline;text-underline-offset:3px;text-align:left;overflow-wrap:anywhere}
#contents .download{display:block;margin-left:23px}
#saved{max-width:38vw;max-height:54px;overflow:auto}
.resource{color:var(--accent);text-decoration:underline;text-underline-offset:3px;overflow-wrap:anywhere}
.resource:hover{opacity:.8}
.material{margin:6px 0 6px 23px;font-size:14px}
body{--gold:#926200}
body.dark{--gold:#ffd364}
.row .goldName,#finals .posted strong{color:var(--gold)}
#finals .predicted strong{color:var(--muted)}
#summaryLink{background:none;color:var(--accent);padding:0;text-align:left;text-decoration:underline;font:inherit}
#celebration{max-width:none;max-height:none;width:100%;height:100%;border-radius:0;text-align:center;background:transparent;padding:0}
#celebration::backdrop{background:radial-gradient(ellipse at center,#f6f8ffe8 0%,#edf2ffc4 32%,#e8edfb59 78%);backdrop-filter:blur(5px)}
.dark #celebration::backdrop{background:radial-gradient(ellipse at center,#101827e6 0%,#101827bf 32%,#080e1c59 78%)}
#celebration::backdrop{transition:opacity .28s ease}
@starting-style{#celebration[open]::backdrop{opacity:0}}
#celebration[open]{display:flex;flex-direction:column;overflow:auto}
#celebration article{margin:auto;padding:28px 16px;width:min(100%,760px)}
#celebration svg{width:clamp(84px,19vh,166px)}
#celebration h1{font-size:clamp(32px,5vw,60px);letter-spacing:-.04em;margin:12px 0 6px}
#celebration p{font-size:clamp(17px,2vw,24px);margin:0}
#totals{display:flex;flex-wrap:wrap;justify-content:center;gap:12px;margin:clamp(18px,5vh,48px) 0}
#totals div{width:clamp(91px,14vw,128px);background:var(--soft);border-radius:16px;padding:15px 6px;color:var(--muted)}
#totals b{display:block;color:var(--accent);font-size:36px;margin-bottom:3px}
#celebration button{float:none;padding:12px 25px}
@media(prefers-reduced-motion:no-preference){
 #celebration[open] svg{animation:winCup .62s cubic-bezier(.2,.8,.25,1) both}
 #celebration[open] h1,#celebration[open] p{animation:winReveal .38s .19s both}
 #celebration[open] #totals div{animation:winReveal .36s calc(.35s + var(--place)*.08s) both}
}
@keyframes winCup{from{opacity:0;transform:translateY(22px) scale(.65)}65%{opacity:1;transform:translateY(-4px) scale(1.06)}to{opacity:1;transform:none}}
@keyframes winReveal{from{opacity:0;transform:translateY(14px)}to{opacity:1;transform:none}}
</style>
<div id="viewport"><header><b>33</b><strong>Журнал</strong><button id="site" onclick="send('site')">Госуслуги ↗</button><button id="saved" class="download" hidden onclick="send('reveal')"></button>
<span id="error" role="alert"></span><span class="push" style="text-align:right"><span id="account"></span><small id="period">Четверть не задана</small></span>
<button id="theme" onclick="toggle();send('theme')"></button>
<button id="screen" onclick="send('screen')" style="font-size:21px;padding:7px 13px">⛶</button></header>
<main><div class="tools"><div><nav class="tabs" aria-label="Раздел журнала"><button id="marksTab" aria-pressed="true" onclick="selectPage(false)">Оценки</button><button id="dzTab" aria-pressed="false" aria-label="Домашние задания" title="Домашние задания" onclick="selectPage(true)">Д/З</button></nav><small id="status"></small></div>
<div id="week"><button id="previous" aria-label="Предыдущая неделя" onclick="requestDays(shift(selected,-7))">‹</button><button id="range" onclick="openCalendar()"></button><button id="next" aria-label="Следующая неделя" onclick="requestDays(shift(selected,7))">›</button></div>
<dialog id="calendar">
<div class="monthNav"><button aria-label="Предыдущий месяц" onclick="drawCalendar(-1)">‹</button><strong id="month"></strong><button aria-label="Следующий месяц" onclick="drawCalendar(1)">›</button></div>
<div class="weekNames"><span>Пн</span><span>Вт</span><span>Ср</span><span>Чт</span><span>Пт</span><span>Сб</span><span>Вс</span></div>
<div id="weeks"></div>
<div class="monthNav"><button onclick="chooseWeek(weekOf(new Date()))">Эта неделя</button><button onclick="el('calendar').close()">Закрыть</button></div>
</dialog><button id="refresh" class="push primary" onclick="refreshPage()">↻　Обновить всё</button></div>
<div id="days"></div>
<dialog id="detail"><button onclick="this.parentElement.close()">Закрыть</button><div id="contents"></div></dialog><div class="grid">
<div><section><h2>Оценки</h2><div id="compact"></div><div id="recent"></div></section>
<button id="more" hidden>Загрузить больше оценок</button></div>
<section><h2>Средневзвешенный балл</h2><div id="scores"></div></section>
<section><h2 style="display:grid;align-content:center">Итоговые оценки<small style="font-weight:400;font-size:12px;letter-spacing:0"><span id="finalStatus"></span><button id="summaryLink" hidden onclick="el('celebration').showModal()">Итоги четверти</button></small></h2><div id="finals"></div></section>
</div></main></div><footer><span id="today"></span><span class="release"><button id="checkUpdate" title="Проверить обновления на GitHub" onclick="send('update')">Версия 1.5</button><i aria-hidden="true"></i>made by Codex</span><span class="push">Автообновление каждые 15 минут</span></footer>
<dialog id="celebration" aria-labelledby="congrats"><article>
<svg viewBox="0 0 160 140" aria-hidden="true">
<defs><linearGradient id="gold"><stop stop-color="#bf7605"/><stop offset=".38" stop-color="#ffe392"/><stop offset=".7" stop-color="#f8bd34"/><stop offset="1" stop-color="#ca7e04"/></linearGradient></defs>
<path d="M43 32H20Q20 78 59 78M117 32H140Q140 78 101 78" fill="none" stroke="#dc9b20" stroke-width="8" stroke-linejoin="round"/>
<path fill="url(#gold)" d="M41 21H119Q119 87 86 91V108L108 115V122H52V115L74 108V91Q41 87 41 21"/>
<rect x="36" y="16" width="88" height="9" rx="4" fill="#ffc845"/><path fill="#915407" d="M80 34L86 47L101 49L90 59L93 74L80 67L67 74L70 59L59 49L74 47Z"/>
<rect x="47" y="121" width="66" height="10" rx="4" fill="#96601c"/><path fill="#f3b526" d="M17 76l3 9 9 3-9 3-3 9-3-9-9-3 9-3zm119-75 3 8 8 3-8 3-3 8-3-8-8-3 8-3zm-4 90 4 11 11 4-11 4-4 11-4-11-11-4 11-4z"/>
</svg>
<h1 id="congrats">Поздравляем!</h1><p id="quarterName"></p>
<div id="totals"></div><button class="primary" onclick="el('celebration').close()">К оценкам</button>
</article></dialog>
<div id="markTip" role="tooltip"><strong id="tipWork"></strong><small><span id="tipSubject"></span> · <span id="tipWeight"></span></small>
<small id="tipCaption">Средневзвешенный балл</small>
<div id="tipChange"><b id="tipAverage"></b><span id="tipDelta"></span></div>
<small id="tipOrder" hidden>За день несколько оценок. Расчёт по порядку в журнале, точное время неизвестно.</small></div>
<script>
let celebrated='',pendingSummary=''
function showSummary(){
 if(!pendingSummary||document.body.classList.contains('tasks')||el('celebration').open)return
 el('celebration').showModal()
 celebrated=pendingSummary
 pendingSummary=''
 send('celebrate:'+celebrated)
}
const el=id=>document.getElementById(id)
const send=action=>window.chrome.webview.postMessage(action)
let completed=new Set()

let month
let fetching=false
let loaded=false
let fileBox=null
let waitingFile=false
let owner=''
const iso=d=>[d.getFullYear(),String(d.getMonth()+1).padStart(2,'0'),String(d.getDate()).padStart(2,'0')].join('-')
const parseDate=s=>new Date(s+'T12:00')
function shift(date,n){
 const d=parseDate(date)
 d.setDate(d.getDate()+n)
 return iso(d)
}
function weekOf(d){return shift(iso(d),-((d.getDay()+6)%7))}
let selected=weekOf(new Date())
const shortDate=s=>parseDate(s).toLocaleDateString('ru',{day:'numeric',month:'short'})
function openCalendar(){
 month=parseDate(selected)
 month.setDate(1)
 drawCalendar(0)
 el('calendar').showModal()
}
function drawCalendar(step){
 month.setMonth(month.getMonth()+step)
 el('month').textContent=month.toLocaleDateString('ru',{month:'long',year:'numeric'})
 const rows=el('weeks')
 rows.replaceChildren()
 const first=weekOf(month)
 const today=iso(new Date())
 for(let i=0;i<6;i++){
   const start=shift(first,i*7)
   if(i>3&&parseDate(start).getMonth()!==month.getMonth())break
   const row=add(rows,'button','',start===selected?'chosen':'')
   row.setAttribute('aria-label',shortDate(start)+' — '+shortDate(shift(start,6)))
   for(let j=0;j<7;j++){
     const date=shift(start,j)
     const d=parseDate(date)
     const cell=add(row,'span',d.getDate())
     if(d.getMonth()!==month.getMonth())cell.classList.add('other')
     if(date===today)cell.classList.add('today')
   }
   row.onclick=()=>chooseWeek(start)
 }
}
function chooseWeek(date){
 el('calendar').close()
 requestDays(date)
}
function refreshPage(){
 el("viewport").scrollTo(0,0)
 if(document.body.classList.contains('tasks'))requestDays(selected,true)
 else send('refresh')
}
function selectPage(tasks){
 el("viewport").scrollTo(0,0)
 document.body.classList.toggle('tasks',tasks)
 el('marksTab').setAttribute('aria-pressed',!tasks)
 el('dzTab').setAttribute('aria-pressed',tasks)
 send(tasks?'tasks':'grades')
 if(!tasks)showSummary()
 if(tasks&&!loaded&&!fetching&&!document.body.classList.contains('busy'))requestDays(selected)
}
function weekButtons(){
 const busy=fetching||waitingFile||document.body.classList.contains('busy')
 for(const id of ['previous','next','range','refresh','site'])el(id).disabled=busy
 el('range').textContent=shortDate(selected)+' — '+shortDate(shift(selected,6))+' ▾'
}
function requestDays(date,force=false){
 if(fetching||waitingFile)return
 selected=date
 fetching=true
 weekButtons()
 el('days').replaceChildren()
 add(el('days'),'p','Загружаем домашние задания…')
 send((force?'sync:':'week:')+date)
}
function taskKey(task,date){
 const key=JSON.stringify([owner,date,task.name,task.path.split('?')[0],task.detail])
 let a=5381,b=2166136261
 for(const ch of key){
   a=Math.imul(a,33)^ch.codePointAt(0)
   b=Math.imul(b^ch.codePointAt(0),16777619)
 }
 return [a,b].map(n=>(n>>>0).toString(16).padStart(8,'0')).join('')
}
function checkbox(parent,task,date){
 const box=add(parent,'input','','check')
 box.type='checkbox'
 box.dataset.key=taskKey(task,date)
 box.checked=completed.has(box.dataset.key)
 box.setAttribute('aria-label','Выполнено · '+task.name+' · '+shortDate(date))
 box.onclick=e=>e.stopPropagation()
 box.onchange=()=>{
   const key=box.dataset.key
   if(box.checked)completed.add(key)
   else completed.delete(key)
   send((box.checked?'done:':'undo:')+key)
   for(const other of document.querySelectorAll('.check'))if(other.dataset.key===key)other.checked=box.checked
   updateCount()
 }
}
function updateCount(){
 const all=document.querySelectorAll('#days .check')
 const count=document.querySelectorAll('#days .check:checked').length
 if(el('count'))el('count').textContent='Выполнено '+count+' из '+all.length
}
function linkIn(parent,raw,title=raw){
 const full=/^https?:\/\//i.test(raw)?raw:"https://"+raw
 let url
 try{url=new URL(full)}catch{return parent.append(title)}
 if(!["https:","http:"].includes(url.protocol))return parent.append(title)
 const a=add(parent,"a",title,"resource")
 a.href=url.href
 a.title=url.href
 a.onclick=event=>{
   event.stopPropagation()
   event.preventDefault()
   send("open:"+url.href)
 }
}
function linkedText(parent,text){
 const pattern=/(?:https?:\/\/|www\.)[^\s<>"«»]+|(?:[\p{L}\d-]+\.)+(?:ru|ру|рф|com|net|org|edu|io|su|online|school)(?![\p{L}\d-])(?:\/[^\s<>"«»]*)?/giu
 let offset=0
 for(const match of text.matchAll(pattern)){
   if(match.index&&/[\p{L}\d_@]/u.test(text[match.index-1]))continue
   const raw=match[0].replace(/[.,;:!?…]+$/u,"").replace(/\)$/,s=>match[0].includes("(")?s:"")
   parent.append(text.slice(offset,match.index))
   linkIn(parent,raw)
   offset=match.index+raw.length
 }
 parent.append(text.slice(offset))
}
function filesFor(task,box,index=-1){
 if(waitingFile||fetching||document.body.classList.contains('busy'))return
 fileBox={task,box,index}
 waitingFile=true
 weekButtons()
 el('error').textContent=''
 box.replaceChildren()
 add(box,'small',index< -1?'Открываем материал…':index<0?'Проверяем вложения…':'Скачиваем…')
 send('file:'+index+':'+task.path)
}
function showFiles(data){
 waitingFile=false
 weekButtons()
 if(!fileBox)return
 const {task,box}=fileBox
 if(data.files){task.files=data.files;task.links=data.links||[]}
 box.replaceChildren()
 if(data.fileError)add(box,'small','Не удалось получить файл. Повторите попытку.')
 if(!task.files){
   add(box,'button','Проверить вложения','download').onclick=()=>filesFor(task,box)
 }else if(!task.files.length&&!task.links?.length)add(box,'small','Нет файлов или ссылок')
 else task.files.forEach((name,i)=>{
   const link=add(box,'button','↓ Скачать · '+name,'download')
   link.onclick=()=>filesFor(task,box,i)
 })
 for(const entry of task.links||[]){
   if(entry.href){
     if(task.detail.includes(entry.href))continue
     const line=add(box,"div","","material")
     linkIn(line,entry.href,"↗ "+entry.label)
   }else{
     const button=add(box,"button","↗ "+entry.label,"download")
     button.onclick=()=>filesFor(task,box,-2-entry.index)
   }
 }
}
function showDay(day,title){
 const contents=el('contents')
 contents.replaceChildren()
 add(contents,'h3',title+', '+shortDate(day.date))
 if(day.empty)add(contents,'p',day.empty)
 for(const task of day.tasks){
   const line=add(contents,'article','')
   checkbox(line,task,day.date)
   add(line,'b',task.name)
   linkedText(add(line,'p',''),task.detail)
   const box=add(line,'div','')
   if(task.files&&!waitingFile){fileBox={task,box};showFiles({})}
   else if(task.materials&&!waitingFile)filesFor(task,box)
   else add(box,'button',task.materials?'Вложения':'Проверить вложения','download').onclick=()=>filesFor(task,box)
 }
 el('detail').showModal()
}
function displayDays(data){
 fetching=false
 weekButtons()
 loaded=!data.failed
 el("error").textContent=data.stale?"Госуслуги не ответили. Показана сохранённая неделя.":""
 const grid=el('days')
 grid.replaceChildren()
 if(!loaded){
   add(grid,'p','Госуслуги не ответили. Нажмите «Обновить всё».')
   return
 }
 const info=add(grid,'div','','day summary')
 add(info,'strong','Домашние задания')
 add(info,'div','').id='count'
 add(info,'small','Выберите день для просмотра заданий и вложений')
 for(const [index,day] of data.days.entries()){
   const card=add(grid,'div','','day')
   const title=['Понедельник','Вторник','Среда','Четверг','Пятница','Суббота','Воскресенье'][index]
   const heading=add(card,'button','','dayTitle')
   add(heading,'strong',title)
   add(heading,'span',shortDate(day.date))
   if(day.empty)add(card,'small',day.empty)
   for(const task of day.tasks){
     const item=add(card,'article','')
     checkbox(item,task,day.date)
     add(item,'b',task.name+(task.materials?' ↧':''))
     linkedText(add(item,'span',''),task.detail||'См. материалы учителя')
   }
   card.onclick=()=>showDay(day,title)
 }
 updateCount()
 fitDays()
}
function fitDays(){
 const grid=el("days")
 const height=(grid.clientHeight-12)/2
 for(const card of grid.querySelectorAll(".day:not(.summary)")){
   const count=card.querySelectorAll("article").length
   card.classList.toggle("compact",height<50+count*48)
 }
}
new ResizeObserver(fitDays).observe(el("days"))
const chipMarks=new WeakMap()
const tip=el('markTip')
let activeChip=null
function hideTip(){
 if(!activeChip)return
 activeChip=null
 tip.classList.remove('visible')
}
el('compact').addEventListener('pointerover',event=>{
 const chip=event.target.closest('.strip b')
 const mark=chipMarks.get(chip)
 if(!mark||activeChip===chip||!document.body.classList.contains('full'))return
 activeChip=chip
 el('tipWork').textContent=mark.work||'Тип работы не указан'
 el('tipSubject').textContent=mark.subject+' · '+mark.date
 el('tipWeight').textContent='Вес '+weightOf(mark)
 el('tipAverage').textContent=impactRange(mark)
 el('tipDelta').textContent=impactDelta(mark)
 el('tipOrder').style.display=mark.sameDay?'block':'none'
 const r=chip.getBoundingClientRect()
 const w=tip.offsetWidth,h=tip.offsetHeight
 const above=r.top>=h+20
 const left=Math.max(10,Math.min(innerWidth-w-10,r.left+(r.width-w)/2))
 const top=above?r.top-h-10:Math.min(innerHeight-h-10,r.bottom+10)
 tip.style.left=Math.round(left)+'px'
 tip.style.top=Math.max(10,Math.round(top))+'px'
 tip.style.setProperty('--shift',above?'4px':'-4px')
 tip.classList.add('visible')
})
el('compact').addEventListener('pointerout',event=>{
 if(activeChip&&!activeChip.contains(event.relatedTarget))hideTip()
})
el('viewport').addEventListener('scroll',hideTip,{passive:true})
window.addEventListener('blur',hideTip)
window.addEventListener('resize',hideTip)
let prepareMarks=null
function screenLabel(active){
 hideTip()
 document.body.classList.toggle("full",active)
 prepareMarks?.(active)
 if(active) el("viewport").scrollTo(0,0)
 const button=el("screen")
 button.title=active?"Выйти из полноэкранного режима (Esc)":"На весь экран (F11)"
 button.setAttribute("aria-label",button.title)
 button.textContent=active?"↙":"⛶"
}
function updateLabel(status){
 const button=el('checkUpdate')
 button.disabled=status!==0
 button.textContent=['Версия 1.5','Проверяем версию…','Скачиваем обновление…'][status]
}
screenLabel(false)
window.chrome.webview.addEventListener("message",event=>{
 if(typeof event.data==="object"){
   if('updater' in event.data)return updateLabel(event.data.updater)
   if(event.data.linkError){
     if(waitingFile&&fileBox?.index< -1){
       showFiles({})
       add(fileBox.box,'small','Не удалось открыть материал в браузере. Попробуйте ещё раз.')
     }else el("error").textContent="Не удалось открыть ссылку"
     return
   }
   if(event.data.saveError){el('error').textContent='Не удалось сохранить отметку';return}
   if(event.data.files||event.data.saved||event.data.fileError||event.data.opened)return showFiles(event.data)
   return displayDays(event.data)
 }
 if(typeof event.data==="string"&&event.data.startsWith("saved:")){
   el("saved").hidden=false
   el("saved").textContent="Скачано · "+event.data.slice(6)
   el("saved").title=event.data.slice(6)
   if(el("detail").open)el("detail").close()
   return
 }
 if(typeof event.data==="boolean") return screenLabel(event.data)
 if(event.data.startsWith("DZ")){
   el("days").firstElementChild.textContent="Загружаем домашние задания · "+event.data.slice(2)+"/7"
   return
 }
 const busy=event.data.startsWith("Обновление")
 document.body.classList.toggle("busy",busy)
 el("dzTab").disabled=busy
 el("marksTab").disabled=busy
 if(busy){el("previous").disabled=true;el("next").disabled=true}
 else weekButtons()
 el("error").textContent=busy?"":event.data
 el("status").textContent=busy?event.data:lastUpdate
 el("more").disabled=busy
 el("refresh").disabled=busy
 el("refresh").textContent=busy?"Обновляется…":"↻　Обновить всё"
})
function toggle(dark=!document.body.classList.contains('dark')){
 document.documentElement.classList.toggle("dark",dark)
 document.body.classList.toggle('dark',dark)
 el('theme').textContent=dark?'Светлая тема':'Тёмная тема'
}
function clock(){el('today').textContent=new Date().toLocaleDateString('ru',{dateStyle:'long'})}
function scheduleClock(){
 clock()
 const now=new Date()
 const midnight=new Date(now.getFullYear(),now.getMonth(),now.getDate()+1)
 setTimeout(scheduleClock,midnight-now+100)
}
scheduleClock()
window.addEventListener("focus",clock)
function timestamp(mark){
 const date=mark.date.split('.').reverse().join('-')
 return Date.parse(date)||0
}
function weightOf(mark){
 return mark.weight ?? 1
}
const showAverage=value=>value==null?'—':(value/100).toFixed(2).replace('.',',')
const impactRange=m=>showAverage(m.before)+' → '+showAverage(m.after)
function impactDelta(m){
 if(weightOf(m)===0)return 'Не учитывается'
 if(m.after==null)return 'Нет данных'
 if(m.before==null)return 'Первая оценка'
 const delta=m.after-m.before
 return delta===0?'Без изменений':(delta>0?'+':'−')+showAverage(Math.abs(delta))
}
function gradeStats(list){
 let sum=0,total=0,count=0,current=null
 // Newest first in the UI. Accumulate from the oldest, rounding only for display.
 for(let i=list.length-1;i>=0;i--){
   const m=list[i]
   const weight=weightOf(m)
   if(!Number.isFinite(weight)||weight<0)return {count:list.filter(x=>weightOf(x)>0).length,current:'—',before:'—'}
   m.sameDay=list[i-1]?.date===m.date||list[i+1]?.date===m.date
   m.before=current
   if(weight>0)count++
   sum+=m.value*weight
   total+=weight
   current=total?Math.round(sum*100/total):null
   m.after=current
 }
 return {count,current:showAverage(current),before:showAverage(list[0]?.before)}
}
function add(parent,tag,text,cls=''){
 const node=document.createElement(tag)
 node.className=cls
 node.textContent=text
 parent.append(node)
 return node
}
const mathPart=name=>/^(алгебра|геометрия|вероятность и статистика)$/i.test(name.trim().replace(/\s+/g,' '))
const isMath=name=>/^математика$/i.test(name.trim())
const isPosted=(finals,name)=>finals?.posted?.[name]===true&&/^[1-5]$/.test(finals.grades[name])
function quarterResult(names,finals,period){
 const quarter=period?.match(/^([1-4])\s*четверть$/i)?.[1]
 const required=names.filter(name=>!mathPart(name))
 const posted=required.filter(name=>isPosted(finals,name))
 const complete=!!quarter&&required.length>0&&posted.length===required.length&&
   (!names.some(mathPart)||required.some(isMath))
 const counts=[0,0,0,0,0,0]
 for(const name of posted)counts[Number(finals.grades[name])]++
 return {quarter,complete,counts,done:posted.length,total:required.length}
}
let lastUpdate=""
function render(data,dark){
 toggle(dark)
 owner=data?.account||""
 if(data?.period) el("period").textContent=data.period
 el('account').textContent=data?.account||'Имя недоступно'
 el('status').textContent=data?'Обновлено в '+new Date(data.time).toLocaleTimeString('ru'):'Нет данных из журнала'
 lastUpdate=el("status").textContent
 if(data && !data.finals) el("error").textContent="Госуслуги не вернули итоговые оценки"
 if(!data){
   add(el('recent'),'p','Нажмите «Обновить всё», чтобы загрузить оценки.')
   add(el('scores'),'p','Пока нет оценок для расчёта.')
   return
 }
 const groups=new Map(data.scores.map(item=>[item.name,[]]))
 const grades=data.finals?.grades??{}
 const mathDone=Object.keys(grades).some(n=>isMath(n)&&isPosted(data.finals,n))
 function subjectLabel(parent,name){
   const label=add(parent,'div','')
   const golden=isPosted(data.finals,name)||(mathDone&&mathPart(name))
   add(label,'span',name,golden?'goldName':'')
   label.title=name
   return label
 }
 for(const name of Object.keys(grades)){
   if(!groups.has(name)) groups.set(name,[])
 }
 const marks=data.marks
 for(const mark of marks) mark.time=timestamp(mark)
 marks.sort((a,b)=>b.time-a.time)
 for(const m of marks) groups.get(m.subject).push(m)
 let shown=0
 function appendMarks(end){
   for(const m of marks.slice(shown,end)){
     const row=add(el('recent'),'div','','row')
     add(row,'b',m.value,'mark')
     const info=subjectLabel(row,m.subject)
     const meta=add(info,'small',m.date+' · Вес '+weightOf(m)+(m.weight===0?' (не учитывается)':''))
     if(m.work)add(meta,'span',' · '+m.work,'work')
   }
   shown=Math.min(end,marks.length)
   el('more').hidden=shown>=marks.length
 }
 document.body.style.setProperty("--count",Math.max(groups.size,1))
 let expanded=false
 el('more').onclick=()=>{
   appendMarks(expanded?marks.length:shown+Math.ceil((marks.length-shown)/2))
   expanded=true
 }
 const result=quarterResult([...groups.keys()],data.finals,data.period)
 el("finalStatus").textContent=data.finals?'Выставлено '+result.done+' из '+result.total:'Итоги не загрузились'
 if(result.complete){
   el('finalStatus').textContent='Все выставлены · '
   el('summaryLink').hidden=false
   el('quarterName').textContent='Вы закончили '+result.quarter+'-ю четверть!'
   const labels=['','Единиц','Двоек','Троек','Четвёрок','Пятёрок']
   for(const v of [5,4,3,2,1]){
     if(v===1&&!result.counts[v])continue
     const cell=add(el('totals'),'div','')
     cell.style.setProperty('--place',5-v)
     add(cell,'b',result.counts[v])
     cell.append(labels[v])
   }
   const key=taskKey({name:data.period,path:'quarter',detail:JSON.stringify(result.counts)},new Date(data.time).getFullYear())
   if(key!==celebrated){pendingSummary=key;setTimeout(showSummary,0)}
 }
 prepareMarks=full=>{
   if(!full){
     if(!shown)appendMarks(groups.size)
     return
   }
   const target=el('compact')
   if(target.childElementCount)return
   for(const [name,list] of groups){
     const compact=add(target,"div","","row")
     subjectLabel(compact,name)
     const strip=add(compact,"div","","strip")
     for(const mark of list){
       const chip=add(strip,"b",mark.value)
       if(mark.weight!=null) add(chip,"span",mark.weight,"weight")
       chipMarks.set(chip,mark)
       chip.setAttribute('aria-label',[mark.value,mark.work||'Тип работы не указан',name,mark.date,'Вес '+weightOf(mark),'Средневзвешенный балл '+impactRange(mark),impactDelta(mark)].join(' · '))
     }
     if(!list.length)strip.textContent="—"
   }
 }
 for(const [name,list] of groups){
   const row=add(el("scores"),"div","","row")
   const label=subjectLabel(row,name)
   const {count,current,before}=gradeStats(list)
   add(label,'small','Учтено оценок: '+count)
   const ordered=list.length>1&&list[0].time>list[1].time
   const score=add(row,'strong','')
   if(ordered&&before!=='—'&&current!=='—') add(score,'span',before+' → ','prev')
   score.append(current)
   const finalRow=add(el('finals'),'div','','row')
   if(isPosted(data.finals,name)){
     finalRow.classList.add('posted')
     finalRow.title='Выставлено учителем'
   }else if(grades[name]){
     finalRow.classList.add('predicted')
     finalRow.title='Прогноз Госуслуг'
   }
   subjectLabel(finalRow,name)
   add(finalRow,'strong',grades[name]||'—')
 }
 prepareMarks(document.body.classList.contains('full'))
}
)HTML"
