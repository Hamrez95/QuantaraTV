"""Run a causal research baseline on local 15-minute OHLCV bars."""
import json, csv, argparse, hashlib
from pathlib import Path
from statistics import mean
from .calibration import fit, evaluate

def run(bars):
    records=[]
    atr=0
    fast=slow=None
    for i,(ts,o,h,l,c,v) in enumerate(bars):
        prev=bars[i-1][4] if i else o
        tr=max(h-l,abs(h-prev),abs(l-prev))
        atr=tr if i==0 else (atr*13+tr)/14
        fast=c if fast is None else fast+(c-fast)*2/21
        slow=c if slow is None else slow+(c-slow)*2/51
        if i<100 or i+21>=len(bars) or atr<=0:
            continue
        # A completed candle must touch and reclaim the fast average.
        side=1 if fast>slow and l<=fast and c>fast and c>o else -1 if fast<slow and h>=fast and c<fast and c<o else 0
        if not side: continue
        entry=bars[i+1][1]
        stop=entry-side*1.5*atr
        target=entry+side*2*atr
        risk=abs(entry-stop)
        end=i+20
        result='timeout'
        exitprice=bars[end][4]
        for j in range(i+1,i+21):
            _,op,hi,lo,cl,_=bars[j]
            if side*(op-stop)<=0:
                result='stop';exitprice=op;end=j;break
            if side*(op-target)>=0:
                result='target';exitprice=target;end=j;break
            st=lo<=stop if side>0 else hi>=stop
            tg=hi>=target if side>0 else lo<=target
            if st or tg:
                result='ambiguous' if st and tg else 'stop' if st else 'target'
                exitprice=stop if st else target
                end=j;break
        # 5 bps fees plus 1 bp slippage per side.
        net=(side*(exitprice-entry)-(entry+exitprice)*0.0006)/risk
        records.append(dict(start=i+1,end=end,ts=bars[i+1][0],family='ema_pullback',side=side,result=result,net_r=net))
    return records

def report(rows,bars):
    out=[]
    # Quarterly tests, with expanding training and a 20-bar embargo.
    for q in range(1,4):
        cutoff=q*len(bars)//4
        end=(q+1)*len(bars)//4
        train=[r for r in rows if r['end']<cutoff-20]
        test=[r for r in rows if cutoff<=r['start'] and r['end']<end]
        calibrated=evaluate(test,fit(train,cutoff),cutoff,end)
        errors=[]
        for r in test:
            cohort=[t for t in train if t['side']==r['side']]
            if len(cohort)>=30 and r['result']!='ambiguous':
                p=sum(t['result']=='target' for t in cohort)/len(cohort)
                errors.append((p-(r['result']=='target'))**2)
        equity=peak=dd=0
        for r in sorted(test,key=lambda x:x['end']):
            equity+=r['net_r'];peak=max(peak,equity);dd=max(dd,peak-equity)
        out.append(dict(fold=q,train=len(train),test=len(test),net_r=round(equity,3),
                        expectancy=round(equity/len(test),4) if test else None,
                        drawdown_r=round(dd,3),ambiguous=sum(r['result']=='ambiguous' for r in test),
                        brier=round(mean(errors),4) if errors else None,
                        calibrated_n=calibrated['n'],calibrated_brier=round(calibrated['brier'],4) if calibrated['brier'] is not None else None))
    return out

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('bars')
    p.add_argument('--output',default='research-report.json')
    args=p.parse_args()
    raw=Path(args.bars).read_bytes()
    bars=json.loads(raw)
    if any(b[0]-a[0]!=900000 for a,b in zip(bars,bars[1:])):
        raise ValueError('Expected contiguous 15m bars')
    result=dict(sha256=hashlib.sha256(raw).hexdigest(),bars=len(bars),
                first_ms=bars[0][0],last_ms=bars[-1][0],
                assumptions='EMA 20/50 pullback, ATR14, stop 1.5 ATR, target 2 ATR, 20 bars, 6 bps per side. Independent overlapping opportunities. Instrument provenance unverified.',
                folds=report(run(bars),bars))
    Path(args.output).write_text(json.dumps(result,indent=2))
    print(json.dumps(result['folds']))
