from pathlib import Path
import unittest,re
root=Path(__file__).resolve().parents[1]
src=(root/'src/quantara_vision.pine').read_text()
strategy=(root/'src/quantara_validation_strategy.pine').read_text()
class Build(unittest.TestCase):
    def test_identical(self):
        self.assertEqual(src.split('\n',2)[2].split('alertcondition(')[0],strategy.split('\n',2)[2].split('// The broker emulator')[0])
    def test_inputs(self):
        for name in re.findall(r'^(?:\w+) (\w+) = input\.',src,re.M):
            self.assertGreater(len(re.findall(r'\b'+name+r'\b',src)),1,name)
    def test_requests(self):
        for line in src.splitlines():
            if 'barmerge.lookahead_on' in line and not line.startswith('//'):
                self.assertTrue('f_mtf_data(' in line or '[1]' in line or 'closedRadar ?' in line)
        self.assertIn('int n = closedRadar ? 1 : 0',src)
        self.assertEqual(next(x for x in src.splitlines() if 'MtfData.new(ta.ema' in x).count('[1]'),11)
    def test_output(self):
        self.assertEqual(len(re.findall(r'^    alert\(',src,re.M)),1)
        self.assertNotIn('"READY"',src)
        self.assertIn('strategy.exit("T3"',strategy)
        self.assertNotIn('strategy.entry(',src)
        self.assertIn('alert.freq_once_per_bar_close',src)
