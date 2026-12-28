LR"JS((()=>{
 if(location.hostname==='esia.gosuslugi.ru')return 'login'
 if(location.origin!=='https://www.gosuslugi.ru'||location.pathname!='/school/homework')return null
 const monday=new Date("WEEK_DATE"+"T12:00:00")
 const visible=node=>node.getClientRects().length>0
 const text=node=>(node.innerText||'').trim().replace(/\s+/g,' ')
 const buttons=[...document.querySelectorAll('button,[role=button]')].filter(visible)
 const week=buttons.filter(b=>/^\d{1,2}\s*(пн|вт|ср|чт|пт|сб|вс)/i.test(text(b)))
 if(week.length!==7)return 'calendar'
 const now=new Date()
 const current=new Date(now.getFullYear(),now.getMonth(),now.getDate()-(now.getDay()+6)%7,12)
 const dates=week.map((_,i)=>new Date(monday.getFullYear(),monday.getMonth(),monday.getDate()+i,12))
 const iso=d=>[d.getFullYear(),String(d.getMonth()+1).padStart(2,'0'),String(d.getDate()).padStart(2,'0')].join('-')
 const state=window.dzWeek??={days:[],started:Date.now()}
 if((iso(current)!==iso(monday)&&!state.chosen)||!week.every((b,i)=>parseInt(text(b))===dates[i].getDate())){
   if(Date.now()-state.started<1500)return "wait"
   if(!state.calendar){
     const calendar=document.querySelector('[aria-label="Календарь"],[alt="Календарь"],[title="Календарь"]')||buttons[buttons.indexOf(week[0])-1]
     if(!calendar)return 'noCalendar'
     const button=calendar.closest("button,[role=button]")||calendar
     button.click()
     state.calendar=true
     return 'calendar'
   }
   const overlay=document.querySelector(".cdk-overlay-pane")
   if(!overlay){state.calendar=false;return "no overlay"}
   const heading=text(overlay).toLowerCase().match(/([а-яё]+)\s*(\d{4})/i)
   if(!heading)return "month"
   const monthIndex=Array.from({length:12},(_,i)=>new Date(2026,i,1).toLocaleString("ru",{month:"long"}).toLowerCase()).indexOf(heading[1])
   if(monthIndex<0)return "month"
   const diff=12*(monday.getFullYear()-Number(heading[2]))+monday.getMonth()-monthIndex
   if(diff){
     const arrow=overlay.querySelector(diff>0?"button.next-month":"button.prev-month")
     if(arrow && (state.lastMonth!==heading[0]||Date.now()-state.changed>1300)){
       state.changed=Date.now()
       arrow.click()
       state.lastMonth=heading[0]
     }
     return "month"
   }
   if(state.lastMonth&&!state.settled){state.settled=true;return "month"}
   const matches=[...overlay.querySelectorAll('.calendar-grid-wrap:not(.out-of-area) .calendar-day-content')].filter(n=>text(n)===String(monday.getDate()))
   const box=overlay.getBoundingClientRect()
   const target=matches.find(n=>{
     const b=n.getBoundingClientRect()
     return b.width && b.x>=box.x && b.right<=box.right && b.y>=box.y && b.bottom<=box.bottom
   })||matches[Math.floor(matches.length/2)]
   if(target&&(!state.chosen||Date.now()-state.chosen>1700)){
     target.dispatchEvent(new MouseEvent("mousedown",{bubbles:true}))
     target.dispatchEvent(new MouseEvent("mouseup",{bubbles:true}))
     target.click()
     state.chosen=Date.now()
   }
   return 'date'
 }
 const index=state.days.length
 if(index===7)return {days:state.days}
 const date=iso(dates[index])
 if(!index&&!state.selected&&Date.now()-state.started<1500)return "wait"
 if(state.selected!==date){
   week[index].click()
   state.selected=date
   state.started=Date.now()
   state.last=null
   return 'day '+index
 }
 const links=[...document.querySelectorAll('a[href*="planReadyDate="]')].filter(a=>visible(a)&&new URL(a.href).searchParams.get('planReadyDate')===date)
 const tasks=links.map(a=>{
   const name=a.querySelector('h1,h2,h3,h4,h5,h6,[role=heading]')?.innerText.trim()||a.innerText.trim().split('\n')[0]
   let detail=a.innerText.trim().slice(name.length).trim()
   const ellipsis=detail.match(/(?:…|\.{3})$/)
   if(ellipsis){
     const body=detail.slice(0,-ellipsis[0].length)
     for(let i=Math.ceil(body.length/2);i<body.length-5;i++){
       if(body.startsWith(body.slice(i).trim())){
         detail=body.slice(0,i).trim()
         break
       }
     }
   }
   const icons=Array.from(a.querySelectorAll('[alt],[aria-label]'),n=>n.alt||n.getAttribute('aria-label')).join(' ')
   const materials=/материал|вложени|файл/i.test(icons)||!!a.querySelector('img[src*=material],img[src*=attach]')||/приложени/i.test(detail)
   return {name,detail,materials,path:a.pathname+a.search}
 })
 const page=text(document.body)
 const empty=/каникулы/i.test(page)?'Каникулы':/ничего не задано|нет заданий|ничего не задали/i.test(page)?'Нет заданий':''
 const day={date,tasks,empty:tasks.length?'':empty}
 const key=JSON.stringify(day)
 if((tasks.length||empty)&&state.last===key&&Date.now()-state.started>560){
   state.days.push(day)
 }else if(Date.now()-state.started>7500&&state.retry!==date){
   state.retry=date
   state.selected=null
   week[(index+1)%7].click()
 }else if(Date.now()-state.started>7500){
   state.days.push({date,tasks:[],empty:'Не удалось загрузить'})
 }
 state.last=key
 return 'day '+state.days.length
})())JS"









