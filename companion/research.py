"""Offline advisory research. Prices and quantities use linear quote currency units."""
from dataclasses import dataclass
from math import isfinite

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
    if not isfinite(exit_fee) or any(not all(map(isfinite,(f.price,f.qty,f.fee))) or f.qty <= 0 or f.price <= 0 or f.fee < 0 for f in fills):
        raise ValueError("invalid fill")
    qty = sum(f.qty for f in fills)
    avg = sum(f.qty*f.price for f in fills)/qty
    # exit_fee is a fixed quote currency estimate
    be = avg + side*(sum(f.fee for f in fills)+exit_fee)/qty
    return qty, avg, be

def reduce_position(fills, side, quantity, price, fee=0, funding=0, exit_fee=0):
    """One partial reduction under weighted average accounting."""
    qty, avg, _ = position(fills, side, exit_fee)
    if not all(map(isfinite,(quantity,price,fee,funding))) or not 0 < quantity < qty or price<=0 or fee<0:
        raise ValueError("invalid reduction")
    left = qty-quantity
    paid = sum(f.fee for f in fills)+funding
    realized = side*(price-avg)*quantity-fee-paid*quantity/qty
    leg = avg+side*(paid/qty+exit_fee/left)
    return dict(quantity=left,average=avg,realized=realized,leg_be=leg,plan_be=leg-side*realized/left)


def add_preview(fills, side, proposed, stop, market, equity, max_risk,
                max_leverage, lot, exit_fee=0, liquidation=None, *, mode=None,
                original_stop=None, stress=None, buffer=None, fresh=False):
    limits=(market,equity,max_risk,max_leverage,lot,stop)
    if not all(map(isfinite,limits)) or min(limits)<=0 or max_risk>1 or not fills:
        raise ValueError("invalid limits")
    qty, avg, be = position([*fills, proposed],side,exit_fee)
    loss = None
    giveback = None
    reason = None
    if mode not in ("spot","isolated") or not fresh or original_stop is None or stress is None or not isfinite(original_stop) or original_stop<=0 or not isfinite(stress) or stress<0:
        reason = "unknown exposure"
    else:
        stressed = stop-side*stress
        loss = max(0,side*(be-stressed)*qty)
        giveback = side*(market-stressed)*(qty-proposed.qty)+side*(proposed.price-stressed)*proposed.qty+exit_fee+proposed.fee
        if mode=="spot" and side<0:
            reason="spot short"
        elif any(abs(q/lot-round(q/lot))>1e-8 for q in (qty,proposed.qty)):
            reason="lot"
        elif stressed<=0 or min(side*(market-stop),side*(proposed.price-stop))<=0 or side*(stressed-be)<0 or side*(stop-original_stop)<0:
            reason="unprotected"
        elif mode=="isolated" and (not liquidation or not buffer or not isfinite(liquidation+buffer) or min(liquidation,buffer)<=0 or side*(stressed-liquidation)<=buffer):
            reason="liquidation"
        elif max(loss,giveback)>equity*max_risk:
            reason="risk"
        elif qty*max(market,proposed.price)>equity*(min(1,max_leverage) if mode=="spot" else max_leverage):
            reason="leverage"
    return dict(eligible=reason is None, reason=reason, quantity=qty, average=avg,
                break_even=be, stop_risk=loss, giveback=giveback, effective_leverage=qty*market/equity)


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
