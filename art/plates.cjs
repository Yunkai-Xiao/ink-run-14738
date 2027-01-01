// Original plates, native units. Run node art/plates.cjs with sharp installed.
const fs=require('node:fs'),path=require('node:path'),sharp=require('sharp')
const D='#0b1723',L='#fee9bd',C='#42f3e1',O='#ff9446',R='#ff5368',G='#627e83',V='#b796ff'
let seed=14738
const rnd=()=>((seed=seed*16807%2147483647)/2147483647)
const repeat=(n,f)=>Array.from({length:n},(_,i)=>f(i)).join('')
const b=(x,y,w,h,k,r=0)=>'<rect x="'+x+'" y="'+y+'" width="'+w+'" height="'+h+'" fill="'+k+'" rx="'+r+'"/>'
const p=(d,c,s='none',w=1)=>'<path d="'+d+'" fill="'+c+'" stroke="'+s+'" stroke-width="'+w+'" stroke-linejoin="round"/>'
const c=(x,y,r,k,s='none',w=1)=>'<circle cx="'+x+'" cy="'+y+'" r="'+r+'" fill="'+k+'" stroke="'+s+'" stroke-width="'+w+'"/>'
const g=(x,y,f,a=0)=>'<g transform="translate('+x+' '+y+') rotate('+a+')">'+f+'</g>'
const rad=(n,r,f)=>repeat(n,i=>g(0,0,g(0,-r,f),360*i/n))
async function plate(n,w,h,f,scale=3){
 const svg='<svg xmlns="http://www.w3.org/2000/svg" width="'+w*scale+'" height="'+h*scale+'" viewBox="0 0 '+w+' '+h+'">'+f+'</svg>'
 fs.writeFileSync(path.join(__dirname,n+'.svg'),svg)
 for(const q of ['starter/InkLab','reference/InkRun'])
 await sharp(Buffer.from(svg)).png().toFile(path.join(__dirname,'..',q,'Content/Print',n+'.png'))
}
let field=b(0,0,1024,548,'#112433')
field+=repeat(10,j=>repeat(17,i=>g(i*64,j*64,b(1,1,63,63,['#1a3240','#19313e','#1b3441','#18313f'][Math.floor(rnd()*4)],4)+b(4,2,56,1,'#29434a')+c(6,6,1.5,'#101f2e')+b(51,57,6,2,'#223e4a'))))
field+=g(512,274,c(0,0,161,'none','#2b4955',2)+c(0,0,142,'none','#284755',6)+rad(48,151,b(-1,-4,2,9,'#38525d'))+rad(4,180,b(-1,-14,2,30,'#38525d')))
field+=repeat(2,i=>g(36,100+i*348,repeat(49,k=>b(k*20,0,11,2,'#365460'))))
field+=repeat(2,i=>g(72+i*878,274,rad(4,45,b(-9,-2,18,4,'#3c5762'))+c(0,0,37,'none','#354e55',2)))
field+=repeat(16,i=>g(32+i*64,274,p('M-6 -8L2 0L-6 8','none','#325361',3)))
field+=repeat(2400,i=>b(rnd()*1024,rnd()*548,1+rnd()*2,1,i%2?'#253e4a':'#182b38'))
field+=repeat(2,j=>g(j?1024:0,j?548:0,b(0,0,1024,12,D)+b(0,0,12,548,D)+b(12,12,1000,2,G)+b(12,12,2,524,G)+repeat(32,i=>b(6+32*i,3,16,5,'#405760'))+repeat(16,i=>b(3,20+i*32,5,18,'#405760'))+p('M6 64V6H76','none',O,5),j*180))
plate('Bed',1024,548,field,1)
const track=b(-26,-24,48,14,D,5)+b(-24,-22,43,10,G,3)+repeat(7,i=>b(-22+6*i,-22,3,10,D))
plate('Cab',80,80,g(40,40,track+g(0,0,track,180)+p('M-24 -13L-13 -20H8L22 -9V9L8 20H-13L-24 13Z',L,D,3)+b(-23,-12,11,24,D,3)+b(-20,-10,6,8,C)+b(-20,2,6,8,O)+c(0,0,14,'#315368',D,3)+b(1,-9,32,18,D,3)+b(10,-6,23,5,C)+b(10,1,23,5,O)+c(0,0,10,L,D,2)+p('M-5 -6L6 0L-5 6Z',D)))
for(let [i,k] of [R,O,V,'#f593c0',L].entries()){
 const fins=i===1?rad(3,29,p('M-12 8L0 -8L12 8Z',O,D,3)):i===2?rad(4,26,b(-10,-7,20,16,V,4)):rad(8,26,b(-5,-6,10,13,k,2))
 const eye=i===2?c(-6,0,4,k)+c(6,0,4,k):p('M-12 -4L0 -1L12 -4L7 4H-7Z',k)
 plate(['Roller','Rush','Fork','Chip','Master'][i],84,84,g(42,42,c(0,3,33,D)+fins+c(0,0,26,k,D,3)+c(0,0,21,'#303047',D,2)+rad(8,18,b(-2,-2,4,4,k))+c(0,0,15,D)+eye+(i==4?rad(3,34,p('M-17 5L-10 -6H10L17 5Z',R,D,2)):'')))
}
plate('Crate',76,140,b(0,0,76,140,D,6)+b(3,3,70,129,'#577079',5)+b(7,6,62,118,'#a9aca0',3)+b(10,11,56,109,'#444d56',4)+repeat(7,i=>g(14,17+i*14,b(0,0,48,10,D,1)+b(1,1,46,4,'#657078')))+repeat(5,i=>p('M'+(8+i*12)+' 128l5 -7h8l-5 7Z',O)))
for(let [j,k]of [C,O,R].entries())plate(['Cyan','Amber','Red'][j],36,24,g(18,12,p('M-18 0L2 -7L10 0L2 7Z',k)+c(5,0,8,k,D,2)+c(6,0,4,L)))
plate('Register',100,100,g(50,50,c(0,0,40,'none',C,2)+rad(4,40,p('M-7 -7L0 1L7 -7Z',C,D,1))))
