LR"JS((()=>{
 const read=()=>{
 if(location.hostname==='esia.gosuslugi.ru') return 'login'
 if(location.origin!=='https://www.gosuslugi.ru'||!location.pathname.startsWith('/school/marks/stats')) return null
 const text=node=>{
   const walker=document.createTreeWalker(node,NodeFilter.SHOW_TEXT)
   const tokens=[]
   while(walker.nextNode()){
     const part=walker.currentNode
     if(part.parentElement.getClientRects().length) tokens.push(part.data.trim())
   }
   return tokens.join(" ").trim().replace(/\s+/g," ")
 }
 const items=Array.from(document.querySelectorAll('li')).filter(li=>li.getClientRects().length)
 const labels=items.map(text)
 const rows=items.map((li,i)=>({li,match:labels[i].match(/^(.+?[а-яё.])\s*([1-5](?:[.,]\d+)?)$/i)})).filter(r=>r.match)
 const months='января февраля марта апреля мая июня июля августа сентября октября ноября декабря'.split(' ')
 const page=document.body.innerText
 if(!window.journal33){
   if(!rows.length||!page.includes('Все предметы'))return null
   window.journal33={scores:rows.map(r=>({name:r.match[1]})),marks:[],index:0,
      period:page.match(/\d+\s+четверть/i)?.[0],account:document.querySelector('a[href*="/school/portfolio"]')?.innerText.trim()}
 }
 const state=window.journal33
 const subject=state.scores[state.index]
 if(!subject) return {...state,time:Date.now()}
 if(rows.length&&page.includes('Все предметы')){
   if(state.opening) return null
   const row=rows.find(r=>r.match[1]===subject.name)
   if(!row)return null
   state.opening=true
   const link=row.li.querySelector('a,[role=link]')||row.li.firstElementChild||row.li
   link.click()
   return null
 }
 if(!state.opening||!page.includes('Средний балл'))return null

 const marks=[]
 const now=new Date()
 for(const label of labels){
   const parts=label.match(/^([1-5])\s*(?:(\d{1,3})\s+)?(\d{1,2})\s+([а-яё]+)\s*(.*)$/i)
   if(!parts)continue
   const month=months.indexOf(parts[4])+1
   if(!month)continue
   const year=now.getFullYear()-(month>=9&&now.getMonth()<8?1:0)
   const date=[parts[3].padStart(2,'0'),String(month).padStart(2,'0'),year].join('.')
   const work=parts[5].trim().replace(/^[·,:–—-]\s*/,'')
   marks.push({subject:subject.name,date,value:+parts[1],weight:parts[2]?+parts[2]:null,work})
 }
 if(!marks.length || marks.length!==labels.filter(label=>/^[1-5]\s/.test(label) && !/^\d{1,2} [а-яё]+$/i.test(label)).length)return null
 if(state.pending!==marks.length){
   state.pending=marks.length
   return null
 }
 state.pending=0
 state.marks.push(...marks)
 state.index++
 state.opening=false

 const back=document.querySelector('button[aria-label="Назад"],[role=button][aria-label="Назад"]')
 if(back)back.click()
 else document.querySelector("main button,main [role=button],button")?.click()
 return null
 }
 const result=read()
 const state=window.journal33
 if(!result && state && location.origin==="https://www.gosuslugi.ru" && location.pathname==="/school/marks/stats")
   return state.index+"/"+state.scores.length
 return result
})())JS"
