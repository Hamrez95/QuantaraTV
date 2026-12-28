import unittest
from companion.calibration import fit, evaluate, wilson

class CalibrationTest(unittest.TestCase):
    def test_no_future(self):
        rows=[dict(start=1,end=2,family="trend",side=1,result="target"),
              dict(start=2,end=10,family="trend",side=1,result="stop"),
              dict(start=10,end=12,family="trend",side=1,result="stop")]
        table=fit(rows,10,1)
        self.assertEqual(table[("trend",1)]["n"],1)
        self.assertEqual(evaluate(rows,table,10,20)["brier"],1)
    def test_bounds(self):
        lo,hi=wilson(0,30)
        self.assertAlmostEqual(lo,0)
        self.assertLess(hi,1)
