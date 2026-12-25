const {PineTS}=require('pinets'),fs=require('fs'),assert=require('node:assert/strict')
const variant=process.argv[3]||'default'
let data=Array.from({length:variant==='default'?360:100},(_,i)=>{
 const open=100+Math.sin(i/9)*3
 return {openTime:1704067200000+i*900000,closeTime:1704067200000+(i+1)*900000-1,open,high:open+1,low:open-1,close:open+Math.cos(i/9)*0.7,volume:100+i%30}
})
let source=fs.readFileSync(process.argv[2],'utf8')
if(variant==='fixture'){
 // Inject candidate terms solely for deterministic long/short OHLC path testing.
 data=data.map((x,i)=>({...x,open:100,high:101,low:99,close:100, ...({
  31:{high:106,close:105},32:{open:105,high:108,low:104,close:107},
  61:{low:94,high:103},91:{high:104,close:103},92:{open:103,high:104,low:100,close:101}
 })[i]}))
 source=source.replace('var string signalState',`
candidate := bar_index==30 or bar_index==60 or bar_index==90
rawDirection := bar_index==60 ? -1 : 1
nL := 3
nS := 3
l1 := 103
s1 := 97
l3 := 107
s3 := 93
tentativeLongStop := 98
tentativeShortStop := 102
tentativeLongTarget := 105
tentativeShortTarget := 95
proposedQty := f_qty(100,2,0.12)
tentativeCost := 0.12
var string signalState`)+
 '\nplot(remaining,"left")\nplot(initialUnits,"start")\nplot(modelPnl,"pnl")\nplot(stop,"protect")\nplot(ambiguousBar?1:0,"unknown")\nplot(planEndedNow?1:0,"end")\n'
}
if(variant==='radar')source=source.replace('false,"Suppress correlated','true,"Suppress correlated').replace('false,"Separate tables','true,"Separate tables').replace('input.string("Compact", "Display','input.string("Education", "Display').replace('input.string("Compact", "State','input.string("Expanded", "State').replace('false,"Experimental','true,"Experimental')
if(variant==='fx')source=source.replace('input.string("Compact", "Display','input.string("Mobile", "Display').replace('true, "Show Levels"','false, "Show Levels"').replace('true, "Show MTF Strip"','false, "Show MTF Strip"')
if(variant==='macro')source=source.replace('input.string("Balanced", "Resource','input.string("Macro Focus", "Resource').replace('false,"Use configured','true,"Use configured').replace('"","Open interest','"TEST:OI","Open interest').replace('"","Funding ticker','"TEST:FR","Funding ticker')
if(variant==='fixture')source+='\nif hasPlan and events!=""\n    log.info(jsonAlert)\n'
const provider={
 getMarketData:async(sym,tf)=>data.map((x,i)=>{const interval=(tf==='1D'||tf==='D'?1440:parseInt(tf)||1)*60000;return {...x,openTime:1704067200000+i*interval,closeTime:1704067200000+(i+1)*interval-1}}),
 getSymbolInfo:async()=>({tickerid:'TEST:QV',ticker:'QV',type:variant==='fx'?'forex':['radar','macro'].includes(variant)?'crypto':'stock',basecurrency:variant==='fx'?'EUR':'QV',currency:'USD',timezone:'UTC',mincontract:1,pointvalue:1,mintick:0.01,pricescale:100,session:'24x7'})
}
new PineTS(provider,'TEST:QV','15',data.length).run(source).then(r=>{
 const value=(field,i)=>r.plots[field].data[i].value
 assert.ok(r.plots['Long plan'] && r.plots['Short plan'])
 if(variant==='fixture'){
  const check=(field,i,n)=>assert.ok(Math.abs(value(field,i)-n)<1e-5,field+' '+i+' = '+value(field,i)+' expected '+n)
  check('start',30,47);check('left',31,14.1);check('start',31,47);check('left',32,0);check('end',32,1)
  check('unknown',61,1);check('pnl',61,-99.64);check('left',61,0)
  check('left',91,28.2);check('protect',91,100.12);check('left',92,0);check('pnl',92,54.144)
 }
 console.log('PASS',process.argv[2],variant,data.length,'synthetic bars')
}).catch(e=>{console.log(e.stack.slice(0,500));process.exitCode=1})
