import subprocess,pathlib,hashlib,json
from concurrent.futures import ThreadPoolExecutor
out=pathlib.Path('../market')
hashes={}
for name in ['quantara_vision','quantara_validation_strategy']:
 raw=subprocess.check_output(['git','show','515c5ec:src/'+name+'.pine']).replace(b'\r\n',b'\n')
 (out/(name+'.pine')).write_bytes(raw)
 hashes[name]=hashlib.sha256(raw).hexdigest()
pathlib.Path('docs/baseline-hashes.json').write_text(json.dumps(hashes,indent=2))
def job(args):
 s,t,p=args
 src='../market/quantara_vision.pine' if p=='baseline' else 'src/quantara_vision.pine'
 subprocess.run(['node','--max-old-space-size=4096','replay.cjs',s,t,'0',src,p],check=True)
with ThreadPoolExecutor(2) as pool:
 list(pool.map(job,[(s,t,p) for t in ['60','15','5'] for s in ['BTCUSDT','ETHUSDT'] for p in ['local','baseline']]))
