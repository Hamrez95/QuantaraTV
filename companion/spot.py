"""Fetch checksum-verified Binance spot 5m candles and aggregate in UTC."""
from pathlib import Path
import hashlib, csv, io, json, zipfile, urllib.request, time
from concurrent.futures import ThreadPoolExecutor
root=Path('../market')
root.mkdir(exist_ok=True)
def fetch(key):
    symbol,m=key
    name=f'{symbol}-5m-2025-{m:02}.zip'
    url=f'https://data.binance.vision/data/spot/monthly/klines/{symbol}/5m/{name}'
    for attempt in range(3):
        try:
            sha=urllib.request.urlopen(url+'.CHECKSUM',timeout=15).read().decode().split()[0]
            file=root/name
            raw=file.read_bytes() if file.exists() else urllib.request.urlopen(url,timeout=25).read()
            if hashlib.sha256(raw).hexdigest()!=sha: raise ValueError(name)
            file.write_bytes(raw)
            return name,sha
        except Exception as e:
            if attempt==2: raise
            time.sleep(1)
if __name__=='__main__':
    symbols=['BTCUSDT','ETHUSDT']
    with ThreadPoolExecutor(4) as pool:
        manifest=dict(pool.map(fetch,[(s,m) for s in symbols for m in range(1,13)]))
    for s in symbols:
        rows=[]
        for name in sorted(manifest):
            if name.startswith(s):
                with zipfile.ZipFile(root/name) as z:
                    rows.extend([[int(r[0])//1000,*map(float,r[1:6])] for r in csv.reader(io.TextIOWrapper(z.open(name[:-3]+'csv')))])
        assert len(rows)==105120 and all(r[0]==1735689600000+i*300000 for i,r in enumerate(rows))
        (root/(s+'.json')).write_text(json.dumps(rows))
    Path('docs/spot-hashes.json').write_text(json.dumps(manifest,indent=2))
