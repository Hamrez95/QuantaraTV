import unittest
from companion.paired import simulate,summary

class Replay(unittest.TestCase):
    def test_gap_and_ambiguity(self):
        for d in (1,-1):
            signal=[0,100,101,99,100,0,d,100-5*d,100+5*d]
            start=[1,100,101,99,100,0,0,0,0,0,0,0,0,0,None,None,2,0,None,0,None,None]
            gap=[2,100-6*d,108,92,100]
            self.assertEqual(simulate([signal,start,gap],0)['result'],'stop')
            self.assertEqual(simulate([signal,start,[2,100,108,92,100]],0)['result'],'ambiguous')
            self.assertEqual(simulate([signal,gap],0)['result'],'unfilled')
            self.assertEqual(simulate([signal,start],0)['result'],'censored')
    def test_timeout(self):
        signal=[0,100,101,99,100,0,1,95,105]
        bars=[[i,100,101,99,100,0,0,0,0,0,0,0,0,0,None,None,2,0,None,0,None,None] for i in range(1,21)]
        r=simulate([signal]+bars,0)
        self.assertEqual(r['result'],'timeout')
        self.assertLess(r['net'],0)
        self.assertEqual(summary([r,{'result':'unfilled'}])['n'],1)
