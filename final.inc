LR"JS((()=>{
 if(location.origin!=='https://www.gosuslugi.ru'||location.pathname!=='/school/marks/final')return null
 const page=document.body.innerText
 if(!page.includes('Итоговые оценки'))return null
 const walker=document.createTreeWalker(document.body,NodeFilter.SHOW_TEXT)
 const tokens=[]
 while(walker.nextNode()){
   const node=walker.currentNode
   const value=node.data.trim()
   if(value && node.parentElement.getClientRects().length) tokens.push({value,node:node.parentElement})
 }
 const grades={}
 const posted={}
 for(let i=0;i+1<tokens.length;i++){
   const name=tokens[i+1].value
   const {value,node}=tokens[i]
   if(!/^[1-5]([.,]\d+)?$/.test(value))continue
   const mark=node.closest('.mark')
   if(!mark)continue
   if(!/^[А-ЯЁ]/.test(name)||name.length>90||name==='Год')continue
   grades[name]=value.replace('.',',')
   const style=getComputedStyle(mark)
   posted[name]=/^[1-5]$/.test(value)&&style.borderTopStyle==='solid'&&parseFloat(style.borderTopWidth)>0
 }
 if(!Object.keys(grades).length)return null
 const result={grades,posted}
 const signature=JSON.stringify(result)
 if(window.lastFinalGrades!==signature){
   window.lastFinalGrades=signature
   return null
 }
 return result
})())JS"
