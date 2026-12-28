const fs = require('fs')
const zlib = require('zlib')
function integer(n) {
  const b = Buffer.alloc(4)
  b.writeUInt32BE(n >>> 0)
  return b
}
function chunk(type, bytes) {
  const data = Buffer.concat([Buffer.from(type), bytes])
  let crc = -1
  for (const byte of data) {
    crc ^= byte
    for (let bit=0; bit<8; bit++) crc = (crc>>>1) ^ ((crc&1) ? 0xedb88320 : 0)
  }
  return Buffer.concat([integer(bytes.length), data, integer(~crc)])
}
// Custom slanted double-bowl numeral with flat terminals.
function three(x,y) {
  const dy = Math.abs(y-128)
  const dx = Math.max(0,x-39)
  const radius = Math.hypot(dx,dy-31)
  return x>=0 && radius<=44 && radius>=18 && (dy>=14 || x>=16)
}
function render(size) {
  const pixels=Buffer.alloc(size*(4*size+1))
  let p=0
  for(let j=0;j<size;j++){
    p++
    for(let i=0;i<size;i++){
      let cover=0,ink=0
      for(let u=0;u<8;u++)for(let v=0;v<8;v++){
        const x=(i+(u+.5)/8)*256/size,y=(j+(v+.5)/8)*256/size
        if(Math.hypot(Math.max(0,Math.abs(x-128)-71),Math.max(0,Math.abs(y-128)-71))>54)continue
        cover++
        const local=x+(y-128)*.11
        if(three(local-37,y)||three(local-136,y))ink++
      }
      const t=ink/(cover||1)
      const position=Math.max(0,Math.min(1,((j+.5)*256/size-53)/150))
      const start=position<.65?[101,225,206]:[137,157,252]
      const end=position<.65?[137,157,252]:[180,154,255]
      const fraction=position<.65?position/.65:(position-.65)/.35
      const background=[22,26,49]
      for(let channel=0;channel<3;channel++){
        const fg=start[channel]+(end[channel]-start[channel])*fraction
        pixels[p++]=Math.round(background[channel]*(1-t)+fg*t)
      }
      pixels[p++]=Math.round(255*cover/64)
    }
  }
  // Classic 32-bit Windows icons for shell thumbnails and taskbar sizes.
  if(size<256){
    const maskStride=Math.ceil(size/32)*4
    const bitmap=Buffer.alloc(40+size*(size*4+maskStride))
    bitmap.writeUInt32LE(40,0)
    bitmap.writeUInt32LE(size,4)
    bitmap.writeUInt32LE(size*2,8)
    bitmap.writeUInt16LE(1,12)
    bitmap.writeUInt16LE(32,14)
    bitmap.writeUInt32LE(size*size*4,20)
    for(let y=0;y<size;y++){
      for(let x=0;x<size;x++){
        const source=(size-y-1)*(4*size+1)+1+x*4
        const dest=40+4*(y*size+x)
        bitmap[dest]=pixels[source+2]
        bitmap[dest+1]=pixels[source+1]
        bitmap[dest+2]=pixels[source]
        bitmap[dest+3]=pixels[source+3]
        if(!bitmap[dest+3]) bitmap[40+size*size*4+y*maskStride+(x>>3)]|=128>>(x%8)
      }
    }
    return bitmap
  }
  return Buffer.concat([Buffer.from('89504e470d0a1a0a','hex'),
    chunk('IHDR',Buffer.concat([integer(size),integer(size),Buffer.from([8,6,0,0,0])])),
    chunk('IDAT',zlib.deflateSync(pixels)),chunk('IEND',Buffer.alloc(0))])
}
const sizes=[16,20,24,32,40,48,64,96,128,256]
const header=Buffer.alloc(6+16*sizes.length)
header.writeUInt16LE(1,2)
header.writeUInt16LE(sizes.length,4)
let offset=header.length
const images=sizes.map((size,index)=>{
  const png=render(size)
  const pos=6+16*index
  header[pos]=header[pos+1]=size&255
  header.writeUInt16LE(1,pos+4)
  header.writeUInt16LE(32,pos+6)
  header.writeUInt32LE(png.length,pos+8)
  header.writeUInt32LE(offset,pos+12)
  offset+=png.length
  return png
})
fs.writeFileSync('33.ico',Buffer.concat([header,...images]))
fs.writeFileSync('build/preview.png',images.at(-1))

