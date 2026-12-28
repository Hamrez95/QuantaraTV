"""Empirical outcome estimates for chronological, completed setup records."""
from math import sqrt

def wilson(wins, n, z=1.96):
    if n <= 0 or not 0 <= wins <= n:
        raise ValueError("invalid counts")
    p=wins/n
    den=1+z*z/n
    center=(p+z*z/(2*n))/den
    half=z*sqrt(p*(1-p)/n+z*z/(4*n*n))/den
    return max(0,center-half),min(1,center+half)

def fit(records, cutoff, minimum=30):
    """Only outcomes known strictly before cutoff may enter the table."""
    groups={}
    for r in records:
        if r['end'] >= cutoff or r['result'] not in ('target','stop','timeout'):
            continue
        key=(r['family'],r['side'])
        wins,n=groups.get(key,(0,0))
        groups[key]=(wins+(r['result']=='target'),n+1)
    return {k:dict(p=w/n,interval=wilson(w,n),n=n) for k,(w,n) in groups.items() if n>=minimum}

def evaluate(records, table, cutoff, end):
    errors=[]
    for r in records:
        if not cutoff<=r['start']<end or r['end']>=end or r['result'] not in ('target','stop','timeout'):
            continue
        est=table.get((r['family'],r['side']))
        if est:
            errors.append((est['p']-(r['result']=='target'))**2)
    return dict(n=len(errors),brier=sum(errors)/len(errors) if errors else None)
