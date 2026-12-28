LR"JS((()=>{
 if(location.hostname==='esia.gosuslugi.ru')return 'login'
 if(location.origin!=='https://www.gosuslugi.ru'||!location.pathname.startsWith('/school/homework/'))return null
 const root=document.querySelector('main,[role=main]')||document.body
 if(!root.innerText.includes('Задание')||root.querySelector('[role=progressbar]'))return null
 const elements=[...root.querySelectorAll('a,button,[role=button]')].filter(n=>n.getClientRects().length)
 const files=[]
 const links=[]
 const resources=[]
 const addLink=(href,label)=>{
   if(!/^https?:\/\//i.test(href)||links.some(link=>link.href===href))return
   links.push({href,label:label||href})
 }
 for(const node of elements){
   if(node.closest('nav,header,footer'))continue
   const label=(node.innerText||node.title||node.getAttribute('aria-label')||'').trim()
   const row=node.closest('li')
   const description=(row?.innerText||label).trim()
   const name=description.split('\n')[0]
   const href=node.href||''
   if(/отметить выполненным|отменить выполнение/i.test(description))continue
   const download=node.hasAttribute('download')||/скачать/i.test([label,node.title,node.getAttribute('aria-label')].join(' '))
   const filename=/\.(pdf|docx?|pptx?|xlsx?|jpe?g|png|zip|rar|7z|txt|rtf|mp3|mp4|odt|ods|odp|webp|gif|csv)(\s|$|[?#])/i
   if(download||filename.test(description)||filename.test(href)){
     if(!download&&row?.querySelector('[download],[aria-label*="Скачать"],[title*="Скачать"]'))continue
     files.push({node,name:name||'Файл '+(files.length+1)})
     continue
   }
   if(href && (new URL(href).origin!==location.origin||/\/edu-content\//.test(href)||row&&!href.includes('/school/'))){
     addLink(href,label)
   }else if(row&&/edu-content|образовательный контент/i.test(description)){
     resources.push(node)
     links.push({label:name,index:resources.length-1})
   }else if(row){
     const url=description.match(/https?:\/\/[^\s<>"]+/i)
     if(url)addLink(url[0],name)
   }
 }
 for(const line of root.querySelectorAll('li,p')){
   if(line.closest('nav,header,footer')||!line.getClientRects().length||line.querySelector('a,button'))continue
   for(const match of line.innerText.matchAll(/https?:\/\/[^\s<>"«»]+/gi)){
     addLink(match[0].replace(/[.,;:!?…]+$/u,''))
   }
 }
 if(!window.filesReadyAt)window.filesReadyAt=Date.now()
 if(Date.now()-window.filesReadyAt<900)return null
 const index=FILE_INDEX
 if(index===-1)return {files:files.map(f=>f.name),links}
 if(index< -1){
   const button=resources[-index-2]
   if(!button)return {fileError:true}
   if(!window.resourceRequested){
     window.resourceRequested=true
     window.openHomeworkResource=()=>button.click()
     return 'resourceReady'
   }
   return null
 }
 if(!files[index])return {fileError:true}
 if(!window.downloadRequested){
   window.downloadRequested=true
   files[index].node.click()
 }
 return null
})())JS"
