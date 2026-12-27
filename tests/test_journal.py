import os,sys,sqlite3,unittest,subprocess,urllib.request,urllib.error,time,json,tempfile
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from companion.journal import analyse,render,store

def fixture(n=1):
    return dict(plan_id=str(n),version='synthetic',events='TP3 CLOSED ',symbol='TEST',timeframe='15',score=80,setup='a',state='Closed TP3',session='NY',regime='up',r=1 if n%2 else -0.5,timestamp=n,qty=10,remaining=0,entry=10,stop=9,initial_stop=9,direction=1,hits=3,bars=6,pnl=10)

class Journal(unittest.TestCase):
    def setUp(self):
        self.db=sqlite3.connect(':memory:')
    def tearDown(self):
        self.db.close()
    def test_duplicates(self):
        self.assertEqual(store(self.db,fixture()),1)
        self.assertEqual(store(self.db,fixture()),0)
    def test_invalid(self):
        for r in (None,float('nan'),'1',True):
            with self.assertRaises(ValueError):
                store(self.db,fixture()|dict(r=r))
    def test_stats(self):
        for i in range(1,41):
            store(self.db,fixture(i))
        a=analyse(self.db)
        self.assertEqual(a['overall']['expectancy_R'],0.25)
        self.assertEqual(a['overall']['profit_factor_R'],2)
        self.assertEqual(a['overall']['max_drawdown_R'],0.5)
        self.assertEqual(len(a['walk_forward']),5)
        self.assertEqual(a['holdout_last_30pct']['n'],12)
        self.assertEqual(a,analyse(self.db))
    def test_open(self):
        store(self.db,fixture()|dict(events='CANDIDATE',risk=10,currency='USD',remaining=5))
        self.assertEqual(analyse(self.db)['open_initial_risk_equivalent'],{'USD':5})
        store(self.db,fixture()|dict(timestamp=2,setup='<img>'))
        self.assertEqual(analyse(self.db)['open_plans'],0)
        self.assertNotIn('<img>',render(analyse(self.db)))
    def test_local(self):
        with tempfile.TemporaryDirectory() as d:
            token='x'*30
            p=subprocess.Popen([sys.executable,str(Path(__file__).resolve().parents[1]/'companion/journal.py'),'serve'],cwd=d,env=dict(os.environ,QV_TOKEN=token))
            def post(key):
                req=urllib.request.Request('http://127.0.0.1:8765/events',json.dumps(fixture()).encode(),{'Authorization':'Bearer '+key})
                with urllib.request.urlopen(req,timeout=2) as r:
                    return r.status
            try:
                time.sleep(.5)
                self.assertIsNone(p.poll())
                with self.assertRaises(urllib.error.HTTPError) as err:post('invalid')
                self.assertEqual(err.exception.code,403)
                self.assertEqual(post(token),201)
                self.assertEqual(post(token),200)
            finally:
                p.terminate()
                p.wait()
if __name__=='__main__':unittest.main()
