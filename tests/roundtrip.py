import json,re,sqlite3,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from companion.journal import store,analyse
rows=[]
for line in sys.stdin:
    if '{"version"' in line:
        rows.append(json.loads(line[line.index('{'):]))
    else:print(line,end='')
assert any('TP1 TP2' in x['events'] for x in rows)
con=sqlite3.connect(':memory:')
for x in rows:
    assert store(con,x)==1
    assert store(con,x)==0
report=analyse(con)
assert report['overall']['n']==3 and report['open_plans']==0
assert report['overall']['ambiguous']==1
print('PASS Pine JSON → local journal',len(rows),'messages, 3 closed fixtures')
