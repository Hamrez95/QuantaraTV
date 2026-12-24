"""Private model journal. All reports refer to closed plans, never to actual fills."""
import argparse, html, json, math, os, random, sqlite3, statistics
from collections import defaultdict
from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path
from secrets import compare_digest

def store(con, event):
    if not isinstance(event,dict):
        raise ValueError('JSON object required')
    for k in ('events','symbol','timeframe','version','state'):
        if not isinstance(event.get(k),str) or not 1<=len(event[k])<=512:
            raise ValueError(k)
    if type(event.get('timestamp')) is not int or not 0<event['timestamp']<10**14:
        raise ValueError('timestamp')
    closed='CLOSED' in event['events'].split()
    if event.get('plan_id') or closed:
        if not isinstance(event.get('plan_id'),str) or not event['plan_id']:
            raise ValueError('plan_id')
        for k in ('r','qty','remaining','entry','stop','initial_stop','score','direction','hits','bars','pnl'):
            if type(event.get(k)) not in (int,float) or not math.isfinite(event[k]) or abs(event[k])>1e20:
                raise ValueError(k)
        if not 0<=event['remaining']<=event['qty'] or event['direction'] not in (-1,1) or closed and event['remaining']!=0:
            raise ValueError('plan')
        if not 0<=event['score']<=100 or any(type(event.get(k)) is not str for k in ('session','setup','regime')):
            raise ValueError('metadata')
        for k in ('mae','mfe','risk'):
            if event.get(k) is not None and (type(event[k]) not in (int,float) or not math.isfinite(event[k])):
                raise ValueError(k)
    payload=json.dumps(event,ensure_ascii=False,allow_nan=False)
    ident=json.dumps([event[k] for k in ('version','symbol','timeframe','timestamp')]+[event.get('plan_id'),event['events']])
    with con:
        con.execute('CREATE TABLE IF NOT EXISTS journal (id TEXT PRIMARY KEY, ts INTEGER, payload TEXT)')
        return con.execute('INSERT OR IGNORE INTO journal VALUES (?,?,?)',(ident,event['timestamp'],payload)).rowcount

def drawdown(values):
    high=total=worst=0
    for v in values:
        total+=v
        high=max(high,total)
        worst=max(worst,high-total)
    return worst

def summary(rows):
    if not rows:
        return {'n':0}
    r=[x['r'] for x in rows]
    avg=statistics.mean(r)
    losses=-sum(min(v,0) for v in r)
    sigma=statistics.pstdev(r)
    downside=math.sqrt(statistics.mean(min(v,0)**2 for v in r))
    def ratio(a,b):
        return round(a/b,4) if b else None
    d=dict(n=len(r),win_pct=ratio(100*sum(v>0 for v in r),len(r)),expectancy_R=round(avg,4),
           profit_factor_R=ratio(sum(max(v,0) for v in r),losses),max_drawdown_R=round(drawdown(r),4),
           sharpe_per_plan=ratio(avg,sigma),sortino_per_plan=ratio(avg,downside),
           ambiguous=sum('AMBIGUOUS' in x['events'] for x in rows))
    for k in ('bars','mae','mfe'):
        valid=[x[k] for x in rows if x.get(k) is not None]
        d[k]=round(statistics.mean(valid),4) if valid else None
    for i in (1,2,3):
        d[f'TP{i}_pct']=ratio(100*sum(x['hits']>=i for x in rows),len(rows))
    return d

def analyse(con):
    con.execute('CREATE TABLE IF NOT EXISTS journal (id TEXT PRIMARY KEY, ts INTEGER, payload TEXT)')
    plans={}
    for (raw,) in con.execute('SELECT payload FROM journal ORDER BY ts,rowid'):
        e=json.loads(raw)
        if e.get('plan_id'):
            key=e['version'],e['plan_id']
            if key not in plans or 'CLOSED' not in plans[key]['events'].split():
                plans[key]=e
    rows=sorted((x for x in plans.values() if 'CLOSED' in x['events'].split()), key=lambda x:x['timestamp'])
    groups=defaultdict(list)
    exposure=defaultdict(float)
    for x in plans.values():
        if x['remaining'] and x.get('risk') is not None:
            exposure[str(x.get('currency'))]+=x['risk']*x['remaining']/x['qty']
    for x in rows:
        for key in ('version','symbol','setup','direction','session','regime','timeframe'):
            groups[f"{key} / {x[key]}"].append(x)
        groups[f"score / {min(9,int(x['score']//10))*10}s"].append(x)
    result={'overall':summary(rows),'groups':{k:summary(v) for k,v in sorted(groups.items())},
            'open_initial_risk_equivalent':dict(exposure),'open_plans':sum(x['remaining']>0 for x in plans.values())}
    if len(rows)>=20:
        rng=random.Random(137)
        values=[x['r'] for x in rows]
        result['bootstrap_95_drawdown_R']=round(sorted(drawdown(rng.choices(values,k=len(rows))) for _ in range(500))[474],4)
        result['extra_cost_R']={str(c):round(statistics.mean(values)-c,4) for c in (0,.025,.05,.1)}
        result['holdout_last_30pct']=summary(rows[int(len(rows)*.7):])
        folds=[]
        for j in (5,6,7,8,9):
            train=rows[:len(rows)*j//10]
            test=rows[len(train):len(rows)*(j+1)//10]
            choices=[(statistics.mean(y),cut) for cut in (0,60,70,80,90) if len(y:=[x['r'] for x in train if x['score']>=cut])>=10]
            cut=max(choices,key=lambda p:(p[0],-p[1]))[1]
            folds.append(dict(score_floor=cut,baseline=summary(test),held_out=summary([x for x in test if x['score']>=cut])))
        result['walk_forward']=folds
    return result

def render(report):
    esc=html.escape
    def cell(x):
        return '<td>'+esc(str(x) if x is not None else '—')+'</td>'
    allrows={'کل':report['overall'],**report['groups']}
    keys=list(report['overall'])
    head=''.join(cell(x) for x in ['گروه']+keys)
    body=''.join('<tr>'+cell(name)+''.join(cell(stats.get(k)) for k in keys)+'</tr>' for name,stats in allrows.items())
    rest={k:v for k,v in report.items() if k not in ('groups','overall')}
    return '''<!doctype html><html lang="fa" dir="rtl"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Quantara | ژورنال</title><style>body{background:#0b0f14;color:#e6edf3;font:16px/1.9 Tahoma,sans-serif;margin:4vw}h1{color:#2dd4bf}section,pre{background:#111821;overflow:auto;border-radius:12px;padding:18px}table{border-collapse:collapse;white-space:nowrap}td{padding:10px 14px;border-bottom:1px solid #263243}thead,tr:first-child{color:#a78bfa}tbody tr:hover{background:#18212d}pre{direction:ltr}</style>
<h1>Quantara Vision · ژورنال برنامه‌ها</h1><p>نتایج مدل بر اساس هشدارهای دریافتی است. هر R برابر با ریسک اولیهٔ همان برنامه است. نسبت‌ها به ازای هر برنامه‌اند. نبود پیام پایانی می‌تواند تعداد برنامه‌های باز را بیش از واقع نشان دهد.</p>
<section dir="ltr"><table><thead><tr>'''+head+'</tr></thead><tbody>'+body+'</tbody></table></section><h2>ریسک باز و آزمون‌های زمانی</h2><pre>'+esc(json.dumps(rest,ensure_ascii=False,indent=2))+'</pre></html>'

def serve(con,token):
    if len(token)<24 or not token.isascii():
        raise ValueError('Set QV_TOKEN to at least 24 ASCII characters')
    class Handler(BaseHTTPRequestHandler):
        def log_message(self,*args): pass
        def do_POST(self):
            if self.path!='/events' or not compare_digest(self.headers.get('Authorization','').encode(),('Bearer '+token).encode()):
                return self.send_error(403)
            try:
                n=int(self.headers.get('Content-Length','0'))
                if not 1<=n<=32768:
                    return self.send_error(413)
                self.connection.settimeout(3)
                added=store(con,json.loads(self.rfile.read(n)))
            except (ValueError,TypeError,OverflowError,RecursionError,TimeoutError):
                return self.send_error(400)
            self.send_response(201 if added else 200)
            self.end_headers()
    HTTPServer(('127.0.0.1',8765),Handler).serve_forever()

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('action',choices=['import','serve','report'])
    parser.add_argument('--db',default='journal.sqlite')
    parser.add_argument('--file',default='events.jsonl')
    args=parser.parse_args()
    con=sqlite3.connect(args.db)
    if args.action=='serve':
        return serve(con,os.getenv('QV_TOKEN',''))
    if args.action=='import':
        with open(args.file,encoding='utf8') as f:
            print('Added',sum(store(con,json.loads(line)) for line in f if line.strip()))
    result=analyse(con)
    Path('journal.html').write_text(render(result),encoding='utf8')
    Path('summary.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf8')
    print(result['overall'])
if __name__=='__main__':
    main()
