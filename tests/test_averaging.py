import unittest
from companion.research import Fill
from companion.averaging import adverse_add

class AveragingTest(unittest.TestCase):
    def test_budget_and_boundary(self):
        args=([Fill(100,1)],1,Fill(94,1),90,(93,95))
        self.assertTrue(adverse_add(*args,15)["eligible"])
        self.assertFalse(adverse_add(*args,10)["eligible"])
        self.assertEqual(adverse_add(*args,15)["break_even"],97)
    def test_short(self):
        self.assertTrue(adverse_add([Fill(100,1)],-1,Fill(106,1),110,(105,107),15)["eligible"])
