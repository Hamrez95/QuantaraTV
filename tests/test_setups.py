import unittest
from companion.research import Zone
from companion.setups import setup, protected_add

class SetupTest(unittest.TestCase):
    def test_sweep(self):
        z=Zone(99,101,0,1)
        self.assertEqual(setup((101,103,100,102),(100,104,97,103),z,1,"range",2),"sweep")
        self.assertEqual(setup((101,103,100,102),(100,104,97,100),z,1,"range",2),"wait")
    def test_gate(self):
        self.assertFalse(protected_add({"eligible":True},True,True,True,True))
        self.assertTrue(protected_add({"eligible":True},True,True,True))
