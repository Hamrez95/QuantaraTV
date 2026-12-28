const fs=require('fs'),{PineTS}=require('pinets')
const [ticker,tf,limit,source='src/quantara_vision.pine',profile='default']=process.argv.slice(2)
const bars=require('../market/'+ticker+'.json')
const data=tf=>{
 let a=[],t=({D:1440,'1D':1440,'1W':10080,W:10080}[tf]||Number(tf))*60000
 if(!t)throw Error(tf)
 for(let [ms,o,h,l,c,v] of bars){
 const shift=t===604800000?259200000:0,openTime=Math.floor((ms+shift)/t)*t-shift
 let p=a.at(-1)
 if(!p||openTime!==p.openTime)a.push({openTime,closeTime:openTime+t-1,open:o,high:h,low:l,close:c,volume:v})
 else {p.high=Math.max(p.high,h);p.low=Math.min(p.low,l);p.close=c;p.volume+=v}
 }
 return a.filter(x=>x.openTime>=bars[0][0]&&x.closeTime<bars.at(-1)[0]+300000)
}
const id='BINANCE:'+ticker
const provider={getMarketData:async(sym,t)=>sym===id?data(t):[],getSymbolInfo:async()=>({tickerid:id,ticker,type:'crypto',basecurrency:ticker.slice(0,3),currency:'USDT',timezone:'UTC',mincontract:0.00001,pointvalue:1,mintick:0.01,pricescale:100,session:'24x7'})}
let src=fs.readFileSync(source,'utf8').replace(', calc_bars_count=750','')
if(profile!=='default')src=src.replace('true,"Require MTF alignment"','false,"Require MTF alignment"')
const fields=['time','open','high','low','close','mtfAvailable','newCandidate?signalDirection:0','initialStop','tp1','tp2','tp3','targets','setupName','entryRegime','nearestSupport','nearestResistance','atr','structureDir','planEndedNow?modelR:na','eventBlackout?1:0','signalDirection>0?f_edge(nearestSupport,-1):f_edge(nearestResistance,1)','signalDirection>0?f_edge(nearestSupport,1):f_edge(nearestResistance,-1)']
fields.forEach((f,i)=>src+='\nplot('+f+',"out'+i+'")')
const n=Number(limit)||data(tf).length
new PineTS(provider,id,tf,n).run(src,n).then(r=>{
 let columns=fields.map((_,i)=>r.plots['out'+i].data)
 const rows=columns[0].map((_,i)=>columns.map(c=>c[i].value))
 console.log(ticker,tf,rows.length,rows.at(-1)[5],rows.filter(r=>r[6]).length,rows.find(r=>r[6])?.slice(6,14))
 fs.writeFileSync('../market/'+ticker+'-'+tf+'-'+profile+'.json',JSON.stringify(rows))
}).catch(e=>{console.error(e.stack.slice(0,500));process.exitCode=1})
