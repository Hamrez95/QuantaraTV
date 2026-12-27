import unittest
from companion.walkforward import Record, fold, evaluate

class WalkTest(unittest.TestCase):
    def test_purge(self):
        rows=[Record("a","a","trend",1,1,6,"target",1),
              Record("b","b","trend",1,4,12,"stop",-1),
              Record("c","c","trend",1,10,14,"target",2)]
        train,test=fold(rows,10,20)
        self.assertEqual([r.id for r in train],["a"])
        self.assertEqual([r.id for r in test],["c"])
        self.assertEqual(evaluate(rows,10,20)["test"]["net_r"],2)
