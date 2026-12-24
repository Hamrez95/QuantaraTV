import os,sqlite3,sys,unittest
from pathlib import Path
from unittest.mock import patch
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'companion'))
import review
class Adapters(unittest.TestCase):
    def test_calendar(self):
        items=[dict(timestamp=100000000,title='X',tags=['BTC']),dict(timestamp=10,title='old',tags=['*']),dict(timestamp=100000000,title='Y',tags=['EUR'])]
        with sqlite3.connect(':memory:') as con:
            data=review.notes(con,'TEST:BTCUSD',items,100000000)
            self.assertEqual([x['title'] for x in data['news_and_calendar']],['X'])
    @patch('review.request',return_value={'response':'تحلیل نمونه'})
    def test_ai(self,req):
        self.assertEqual(review.explain({'sample':True},'test'),'تحلیل نمونه')
        self.assertTrue(req.call_args.args[0].startswith('http://127.0.0.1:'))
    @patch.dict(os.environ,QV_BOT_TOKEN='123:fixture',QV_CHAT_ID='local')
    @patch('review.request',return_value={'ok':True})
    def test_no_live_message(self,req):
        review.deliver('sample')
        self.assertEqual(req.call_args.args[1]['text'],'sample')
if __name__=='__main__':unittest.main()
