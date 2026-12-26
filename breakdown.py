import csv,json,datetime,pathlib
out=pathlib.Path('../../outputs')
d=json.load(open('detail.json'));a=json.load(open('bars.json'))
def dt(i):return (datetime.datetime(2025,1,1)+datetime.timedelta(hours=i)).isoformat()
assert [x[:6] for x in d]==json.load(open('final.json'))
with (out/'plans.csv').open('w',newline='') as f:
 w=csv.writer(f)
 w.writerow('entry_bar_utc exit_bar_utc setup regime side entry initial_stop TP1 targets net_R net_USDT hit1 hit2 hit3 stopped stopped_before_T1_then_T1_within_6h'.split())
 for i,r,p,h,j,k,side,e,sl,t,st,b,n,g,m in d:
  rec=bool(st and not h and any((x[2]>=t if side==1 else x[3]<=t) for x in a[4*i+4:4*i+28]))
  w.writerow([dt(b),dt(i),['','Sweep','Retest','Range','Failed','Reversal','Pullback'][g],{1:'Up',-1:'Down',0:'Range/Chop',2:'Other'}[m],side,e,sl,t,n,r,p,h,j,k,st,int(rec)])
with (out/'plans.csv').open() as f:
 rows=list(csv.DictReader(f))
 print('Revisits',sum(int(x['stopped_before_T1_then_T1_within_6h']) for x in rows))
 for key in ['setup','regime','side']:
  for k in sorted(set(x[key] for x in rows)):
   vals=[float(x['net_R']) for x in rows if x[key]==k]
   print(k,len(vals),round(sum(vals),2))
