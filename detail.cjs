const fs=require('fs'),{PineTS}=require('pinets'),bars=require('./bars.json')
const data=tf=>{
 let a=[],t=({D:1440,'1D':1440,'1W':10080,W:10080}[tf]||Number(tf))*60000
 if(!t)throw Error(tf)
 for(let [ms,o,h,l,c,v] of bars){
 const shift=t===604800000?259200000:0,openTime=Math.floor((ms+shift)/t)*t-shift
 let p=a.at(-1)
 if(!p||openTime!==p.openTime)a.push({openTime,closeTime:openTime+t-1,open:o,high:h,low:l,close:c,volume:v})
 else {p.high=Math.max(p.high,h);p.low=Math.min(p.low,l);p.close=c;p.volume+=v}
 }
 return a.filter(x=>x.openTime>=bars[0][0]&&x.closeTime<bars.at(-1)[0]+900000)
}
const id='BINANCE:BTCUSDT',provider={getMarketData:async(sym,tf)=>sym===id?data(tf):[],getSymbolInfo:async()=>({tickerid:id,ticker:'BTCUSDT',type:'crypto',basecurrency:'BTC',currency:'USDT',timezone:'UTC',mincontract:0.00001,pointvalue:1,mintick:0.01,pricescale:100,session:'24x7'})}
let src=fs.readFileSync(process.argv[2],'utf8').replace('"Balanced", "Resource','"Chart Focus", "Resource').replace('true, "Enable Configured','false, "Enable Configured').replace('true,"Require MTF alignment"','false,"Require MTF alignment"')
src=src.replace(', calc_bars_count=750','')
src+='\nplot(planEndedNow ? modelR : na,"resultR")\nplot(planEndedNow ? modelPnl : na,"usd")\nplot(newCandidate?1:0,"entryFlag")\nplot(longSetupReady or shortSetupReady?1:0,"setups")\nplot(mtfAvailable,"mtfN")\nplot(planEndedNow ? (tp1Hit?1:0) : na,"hit1")\nplot(planEndedNow ? (tp2Hit?1:0) : na,"hit2")\nplot(planEndedNow ? (tp3Hit?1:0) : na,"hit3")\n'
src+='\nplot(signalDirection,"sideZ")\nplot(entry,"inZ")\nplot(initialStop,"slZ")\nplot(tp1,"tZ")\nplot(invalidatedNow ? 1 : 0,"stoppedZ")\nplot(activatedBar,"idxZ")\nplot(targets,"countZ")\nplot(str.contains(setupName,"Sweep") ? 1 : str.contains(setupName,"Retest") ? 2 : str.contains(setupName,"Range") ? 3 : str.contains(setupName,"Failed") ? 4 : str.contains(setupName,"Reversal") ? 5 : 6,"familyZ")\nplot(str.contains(entryRegime,"up") ? 1 : str.contains(entryRegime,"down") ? -1 : entryRegime=="Range" or entryRegime=="Choppy" ? 0 : 2,"phaseZ")\n'
new PineTS(provider,id,'60',8760).run(src).then(r=>{
 let v=(k,i)=>r.plots[k].data[i].value,rows=[]
 for(let i=0;i<8760;i++)if(Number.isFinite(v('resultR',i)))rows.push([i,...['resultR','usd','hit1','hit2','hit3','sideZ','inZ','slZ','tZ','stoppedZ','idxZ','countZ','familyZ','phaseZ'].map(k=>v(k,i))])
 console.log(rows.length,v('mtfN',8759),r.plots.setups.data.filter(x=>x.value).length,r.plots.entryFlag.data.filter(x=>x.value).length)
 fs.writeFileSync(process.argv[3],JSON.stringify(rows))
}).catch(e=>console.log(e.stack.slice(0,1200)))


