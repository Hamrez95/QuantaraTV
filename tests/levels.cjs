const fs=require('fs'),assert=require('node:assert/strict'),{PineTS}=require('pinets')
const src=fs.readFileSync(process.argv[2]||'src/quantara_vision.pine','utf8').replace(/\r/g,'')
const extract=(a,b)=>{const i=src.indexOf(a),j=src.indexOf(b,i);assert(i>=0&&j>i);return src.slice(i,j)}
const ladder=extract('f_ladder(int','[l1,')
const loop=extract('if array.size(srPrices) > 0\n    for i = 0 to array.size(srPrices) - 1\n        float lp =','        if barstate.islast')
async function run(d){
 const bars=[0,5,0,0,-6,4,-6,-3].map((x,i)=>({openTime:1704067200000+i*60000,closeTime:1704067200000+(i+1)*60000-1,open:100+d*x,close:100+d*x,high:100+d*x+(i==7&&d==1?4:1),low:100+d*x-(i==7&&d==-1?4:1),volume:10}))
 const provider={getMarketData:async()=>bars,getSymbolInfo:async()=>({tickerid:'TEST:QV',ticker:'QV',type:'stock',currency:'USD',timezone:'UTC',mincontract:1,pointvalue:1,mintick:.01,pricescale:100,session:'24x7'})}
 const arrays={srPrices:'100.0',srTouches:'1',srIsSupport:d==1?'true':'false',widths:'1.0',srFresh:'0',pending:'0',strength:'10.0',srBrokenBar:'-1',vz:'0.0',srArmed:'false',srPivots:'1',srRevision:'0'}
 const decl=Object.entries(arrays).map(([k,v])=>'var '+k+'=array.from('+v+')').join('\n')
 const script=`//@version=6
indicator("test")
float atr=4
float relativeVolume=1
float breakoutAtr=0.1
float partOne=40
float partTwo=30
float tentativeCost=0.1
${decl}
${loop}
plot(srTouches.get(0),"visits")
plot(strength.get(0),"power")
plot(srIsSupport.get(0)?1:0,"role")
plot(pending.get(0),"wait")
${ladder}
if barstate.islast
    srPrices.clear()
    widths.clear()
    pending.clear()
    srIsSupport.clear()
    for x in array.from(3.0,1.3,1.0,1.2,2.0)
        srPrices.push(close+${d}*(x+1))
        widths.push(1.0)
        pending.push(0)
        srIsSupport.push(${d<0})
[a,b,c,n,r]=f_ladder(${d},1)
plot((a-close)*${d},"first")
plot((b-close)*${d},"second")
plot((c-close)*${d},"third")`
 const result=await new PineTS(provider,'TEST:QV','1',bars.length).run(script)
 const val=(k,i=-1)=>result.plots[k].data.at(i).value
 assert.deepEqual(['first','second','third'].map(k=>val(k)),[1,2,3])
 assert.equal(val('wait',5),0)
 assert.equal(val('role',5),+(d>0))
 assert.equal(val('role'),+(d<0))
 assert.equal(val('power'),0)
 assert.equal(val('visits'),1)
 if(src.includes('srArmed.get'))assert.deepEqual([val('visits',2),val('visits',3)],[2,2])
}
Promise.all([run(1),run(-1)]).then(()=>console.log('PASS mirrored zone and ladder fixtures')).catch(e=>{console.error(e.stack.slice(0,500));process.exitCode=1})
