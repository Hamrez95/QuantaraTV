"""Chronological evaluation for externally supplied setup records."""
from dataclasses import dataclass
from .research import probability

@dataclass(frozen=True)
class Record:
    id: str
    parent: str
    family: str
    side: int
    start: int
    end: int
    result: str
    net_r: float

def validate(records):
    ids = set()
    for r in records:
        if r.id in ids or r.end < r.start or r.side not in (-1,1):
            raise ValueError("invalid or duplicate record")
        ids.add(r.id)
    return sorted(records, key=lambda r:(r.start,r.id))

def fold(records, cutoff, test_end):
    rows = validate(records)
    test = [r for r in rows if cutoff <= r.start < test_end and r.end < test_end]
    parents = {r.parent for r in test}
    train = [r for r in rows if r.end < cutoff and r.parent not in parents]
    return train, test

def metrics(rows):
    equity = peak = drawdown = 0.0
    gains = losses = 0.0
    for r in sorted(rows,key=lambda r:(r.end,r.id)):
        equity += r.net_r
        peak = max(peak,equity)
        drawdown = max(drawdown,peak-equity)
        gains += max(0,r.net_r)
        losses += max(0,-r.net_r)
    return dict(count=len(rows), net_r=equity, drawdown=drawdown,
                expectancy=equity/len(rows) if rows else None,
                profit_factor=gains/losses if losses else None)

def evaluate(records, cutoff, end, minimum=30):
    train,test = fold(records,cutoff,end)
    groups = {}
    for r in train:
        groups.setdefault((r.family,r.side),[]).append(r.result)
    errors = []
    for r in test:
        bounds = probability(groups.get((r.family,r.side),[]),minimum)["bounds"]
        if bounds and bounds[0] == bounds[1] and r.result in ("target","stop","timeout"):
            errors.append((bounds[0]-(r.result=="target"))**2)
    return dict(train=len(train),test=metrics(test),calibration_n=len(errors),
                brier=sum(errors)/len(errors) if errors else None)
