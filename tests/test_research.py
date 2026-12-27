import unittest
from companion.research import *

class ResearchTest(unittest.TestCase):
    def test_position(self):
        self.assertEqual(position([Fill(100,2),Fill(106,1)],1,0.3),(3,102,102.1))
        self.assertAlmostEqual(position([Fill(100,2),Fill(94,1)],-1,0.3)[2],97.9)
    def test_add(self):
        args=([Fill(100,2)],1,Fill(106,1))
        self.assertFalse(add_preview(*args,101,106,10000,.01,2,1)["eligible"])
        self.assertTrue(add_preview(*args,103,106,10000,.01,2,1)["eligible"])
    def test_visits(self):
        self.assertEqual(reaction_count([(99,101)]*5+[(104,105),(99,101)],Zone(99,101,0,1),2),2)
    def test_outcomes(self):
        self.assertEqual(outcome([(100,110,90,100)],1,95,105,1),"ambiguous")
        self.assertEqual(outcome([],1,95,105,1),"censored")
        self.assertIsNone(probability(["target"])["bounds"])
