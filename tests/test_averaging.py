import unittest
from companion.research import Fill
from companion.averaging import adverse_add as simulate
from functools import partial
adverse_add=partial(simulate, planned_at=1, entered_at=2, confirmed=True, valid=True)

class AveragingTest(unittest.TestCase):
    def test_budget_and_boundary(self):
        args=([Fill(100,1)],1,Fill(94,1),90,(93,95))
        self.assertTrue(adverse_add(*args,15)["eligible"])
        self.assertFalse(adverse_add(*args,10)["eligible"])
        self.assertEqual(adverse_add(*args,15)["break_even"],97)
    def test_short(self):
        self.assertTrue(adverse_add([Fill(100,1)],-1,Fill(106,1),110,(105,107),15)["eligible"])

    def test_invalidation(self):
        for band,options in [((89,95),{}),((93,95),dict(gap=True)),((93,95),dict(planned_at=3)),((93,95),dict(confirmed=False))]:
            self.assertFalse(adverse_add([Fill(100,1)],1,Fill(94,1),90,band,15,**options)["eligible"])
