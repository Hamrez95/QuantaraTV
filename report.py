import csv,json,datetime,pathlib
out=pathlib.Path('../../outputs')
with (out/'replay.csv').open('w',newline='') as f:
 w=csv.writer(f)
 w.writerow(['version','exit bar UTC','sample','net R','net USDT','TP1','TP2','TP3'])
 for ver,file in [('0.7.0-rc1','base'),('1.0.0','final')]:
  data=json.load(open(file+'.json'))
  for i,*row in data:w.writerow([ver,(datetime.datetime(2025,1,1)+datetime.timedelta(hours=i)).isoformat(),'late' if i>=6132 else 'early',*row])
  for part in [data,[x for x in data if x[0]<6132],[x for x in data if x[0]>=6132]]:
   print(ver,len(part),sum(x[2] for x in part),sum(x[1]>0 for x in part))
