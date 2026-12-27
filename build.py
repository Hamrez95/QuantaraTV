from pathlib import Path
import sys
root=Path(__file__).resolve().parent
def read(name):
    return (root/'modules'/(name+'.inc')).read_text().strip()
common='\n\n'.join(read(x) for x in 'inputs structure context decision lifecycle chart radar evidence manual panel events'.split())
for strategy in (False,True):
    header=read('header')
    if strategy:
        header=header.replace('indicator(', 'strategy(').replace('Vision v','Vision Validation v').replace('overlay = true','overlay = true, initial_capital=10000, pyramiding=0, commission_type=strategy.commission.percent, commission_value=0.05, slippage=1, process_orders_on_close=true')
    text='//@version=6\n'+header+'\n\n'+common+'\n\n'+read('orders' if strategy else 'conditions')+'\n'
    path=root/'src'/('quantara_validation_strategy.pine' if strategy else 'quantara_vision.pine')
    if '--check' in sys.argv:
        assert path.read_text()==text, path
    else:
        path.write_text(text)
