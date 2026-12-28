"""Score frozen Pine-generated opportunities. Independent close and next-open ledgers."""
import json, statistics as stats, hashlib
from pathlib import Path
from collections import Counter,defaultdict
from datetime import datetime,timezone
from .calibration import wilson
root=Path('../market')
def simulate(rows,i,delay=1,cost=.0006,variant='control'):
    r=rows[i]
    side,stop,tp=r[6:9]
    start=i+delay
    if start>=len(rows):return {'result':'censored'}
    entry=rows[start][1] if delay else r[4]
    first=max(i+1,start)
    if side*(entry-stop)<=0 or side*(tp-entry)<=0:return {'result':'unfilled'}
    risk=side*(entry-stop)+cost*(entry+stop)
    qty=1
    basis=entry
    added=False
    band=None
    # Reserve half the risk before entry for adverse simulations.
    adverse=variant=='reserve'
    if adverse:
        qty=.5
        near=r[14 if side==1 else 15]
        if near and side*(near-stop)>.2*r[16] and side*(entry-near)>.2*r[16]:
            band=(near-.18*r[16],near+.18*r[16])
    result='timeout'
    for j in range(first,first+20):
        if j>=len(rows):return {'result':'censored'}
        b=rows[j]
        op,hi,lo,cl=b[1:5]
        worst,best=(lo,hi) if side==1 else (hi,lo)
        st=side*(worst-stop)<=0
        tg=side*(best-tp)>=0
        if side*(op-stop)<=0:result='stop';price=op;break
        if side*(op-tp)>=0:result='target';price=tp;break
        if st or tg:
            result='ambiguous' if st and tg else 'stop' if st else 'target'
            price=stop if st else tp
            break
        price=cl
        if added or b[19] or j>=first+19:continue
        if adverse and band and lo<=band[1] and hi>=band[0]:
            edge=band[1 if side==1 else 0]
            band=None
            if side*(cl-edge)>0 and side*(cl-op)>0 and side*(entry-cl)>0:
                basis=(entry+cl)/2
                qty=1
                added=True
        if variant=='protected' and j>first:
            prev=rows[j-1]
            outer,inner=prev[20:22]
            if outer is None or inner is None:continue
            proposal=outer-side*.25*prev[16]
            avg=(entry+.5*cl)/1.5
            if (side*(inner-entry)>0 and side*(prev[4]-inner)>.5*prev[16]
                and side*(worst-inner)<=0 and side*(worst-proposal)>0
                and 0<side*(cl-inner)<=.5*prev[16] and side*(cl-op)>0 and side*b[17]>0
                and side*(proposal-avg)>=cost*(avg+proposal) and side*(proposal-stop)>0
                and side*(tp-cl)>=1.5*side*(cl-proposal) and 1.5*side*(cl-proposal)<=risk):
                basis=avg;qty=1.5;stop=proposal;added=True
    return dict(result=result,end=rows[j][0],entry=entry,exit=price,added=added,
                net=qty*(side*(price-basis)-cost*(price+basis))/risk)
def summary(records):
    a=sorted((r for r in records if 'net' in r),key=lambda r:r['end'])
    v=[r['net'] for r in a]
    equity=peak=dd=0
    for x in v:
        equity+=x;peak=max(peak,equity);dd=max(dd,peak-equity)
    loss=-sum(x for x in v if x<0)
    return dict(outcomes=dict(Counter(r['result'] for r in records)),n=len(a),adds=sum(r['added'] for r in a),
                meanR=round(stats.mean(v),4) if v else None,drawdownR=round(dd,3),
                tailR=round(stats.mean(sorted(v)[:max(1,len(v)//20)]),3) if v else None,
                pf=round(sum(x for x in v if x>0)/loss,3) if loss else None)
def run(path):
    rows=json.loads(path.read_bytes())
    step=int(path.stem.split('-')[1])*60000
    if len(rows)!=31536000000//step or any(len(r)!=22 or r[0]!=1735689600000+i*step for i,r in enumerate(rows)):
        raise ValueError(f'Incomplete 2025 replay in {path}')
    cells=defaultdict(list)
    test=[]
    out=root/(path.stem+'.jsonl')
    with out.open('w',newline='\n') as f:
        for i,r in enumerate(rows):
            if not r[6]:continue
            rec=dict(id=f'{path.stem}-{r[0]}',signal_open_ms=r[0],family=r[12],side=r[6],regime=r[13],stop=r[7],tp1=r[8],
                     control=simulate(rows,i),close_fill=simulate(rows,i,0),stress=simulate(rows,i,2,.0012),
                     protected=simulate(rows,i,variant='protected'),reserve=simulate(rows,i,variant='reserve'))
            f.write(json.dumps(rec)+'\n')
            def split(t):
                month=datetime.fromtimestamp(t/1000,timezone.utc).month
                return 0 if month<=6 else 1 if month<=9 else 2
            k=split(r[0])
            if split(rows[min(i+21,len(rows)-1)][0])!=k:continue
            if k==2:test.append(rec)
            v=rec['control']
            if v['result'] in ('target','stop','timeout'):
                cells[(r[12],r[6],k)].append(int(v['result']=='target'))
    cohorts=[]
    for family,d in sorted({key[:2] for key in cells}):
        a,b,c=[cells[family,d,k] for k in range(3)]
        row=dict(family=family,side=d,n=list(map(len,[a,b,c])),status='sparse')
        if min(len(a),len(b),len(c))>=30:
            p=(sum(a)+1)/(len(a)+2)
            q=(sum(b)+10*p)/(len(b)+10)
            error=lambda x: stats.mean((x-y)**2 for y in c)
            row.update(status='research',baseBrier=error(p),brier=error(q),observed=stats.mean(c),interval=wilson(sum(c),len(c)))
        cohorts.append(row)
    report={k:summary([r[k] for r in test]) for k in ['control','close_fill','stress','protected','reserve']}
    report.update(candidates=sum(bool(r[6]) for r in rows),cohorts=cohorts,ledger_sha256=hashlib.sha256(out.read_bytes()).hexdigest())
    return report
if __name__=='__main__':
    paths=[root/f'{s}-{t}-{v}.json' for s in ('BTCUSDT','ETHUSDT') for t in (5,15,60) for v in ('baseline','local')]
    result={p.stem:run(p) for p in paths}
    Path('docs/paired.json').write_text(json.dumps(result,indent=2))
    for k,v in result.items():
        print(k,v['candidates'],v['control']['n'],v['control']['meanR'],v['stress']['meanR'],v['protected']['adds'],v['reserve']['adds'])
