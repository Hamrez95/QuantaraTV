"""Offline advisory research. Prices and quantities use linear quote currency units."""
from dataclasses import dataclass
from math import floor, ceil

@dataclass(frozen=True)
class Zone:
    low: float
    high: float
    confirmed: int
    side: int  # +1 support, -1 resistance

@dataclass(frozen=True)
class Fill:
    price: float
    qty: float
    fee: float = 0

def position(fills, side, exit_fee=0):
    if side not in (-1, 1) or not fills or exit_fee < 0:
        raise ValueError("invalid position")
    if any(f.qty <= 0 or f.price <= 0 or f.fee < 0 for f in fills):
        raise ValueError("invalid fill")
    qty = sum(f.qty for f in fills)
    avg = sum(f.qty*f.price for f in fills)/qty
    # exit_fee is a fixed quote currency estimate
    be = avg + side*(sum(f.fee for f in fills)+exit_fee)/qty
    return qty, avg, be

def add_preview(fills, side, proposed, stop, market, equity, max_risk,
                max_leverage, lot, exit_fee=0, liquidation=None):
    if min(market, equity, max_risk, max_leverage, lot) <= 0:
        raise ValueError("positive limits required")
    qty, avg, be = position([*fills, proposed], side, exit_fee)
    risk = max(0, side*(avg-stop)*qty + sum(f.fee for f in fills)
               + proposed.fee + exit_fee)
    reason = None
    if abs(proposed.qty/lot-round(proposed.qty/lot)) > 1e-8:
        reason = "lot"
    elif side*(market-stop) <= 0 or side*(stop-be) < 0:
        reason = "unprotected"
    elif liquidation is not None and side*(stop-liquidation) <= 0:
        reason = "liquidation"
    elif risk > equity*max_risk:
        reason = "risk"
    elif qty*market > equity*max_leverage:
        reason = "leverage"
    return dict(eligible=reason is None, reason=reason, quantity=qty,
                average=avg, break_even=be, stop_risk=risk)

def reaction_count(bars, zone, departure):
    """Count visits only after a departure on the relevant side."""
    if departure <= 0 or zone.low > zone.high:
        raise ValueError("invalid zone")
    armed, count = True, 0
    for i, (low, high) in enumerate(bars):
        if i < zone.confirmed:
            continue
        if armed and low <= zone.high and high >= zone.low:
            count += 1
            armed = False
        elif (low > zone.high+departure if zone.side == 1
              else high < zone.low-departure):
            armed = True
    return count

def outcome(bars, side, stop, target, horizon):
    """Bars begin at fill. Gap through stop takes precedence at open."""
    if side not in (-1, 1) or horizon < 1:
        raise ValueError("invalid outcome")
    for op, hi, lo, close in bars[:horizon]:
        if side*(op-stop) <= 0:
            return "stop"
        if side*(op-target) >= 0:
            return "target"
        s = lo <= stop if side == 1 else hi >= stop
        t = hi >= target if side == 1 else lo <= target
        if s and t:
            return "ambiguous"
        if s:
            return "stop"
        if t:
            return "target"
    return "timeout" if len(bars) >= horizon else "censored"

def probability(outcomes, minimum=30):
    """Conservative bounds include ambiguous results. Exclude censored."""
    observed = [o for o in outcomes if o in ("target","stop","timeout","ambiguous")]
    n = len(observed)
    if n < minimum:
        return dict(n=n, bounds=None)
    wins = observed.count("target")
    return dict(n=n, bounds=(wins/n,(wins+observed.count("ambiguous"))/n))
