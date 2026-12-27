"""Bounded adverse averaging simulation, with initial risk reserved in advance."""
from .research import Fill, position

def adverse_add(fills, side, proposed, original_stop, planned_zone,
                original_budget, costs=0):
    if side not in (-1,1) or original_budget <= 0 or costs < 0:
        raise ValueError("invalid limits")
    low, high = planned_zone
    if low > high:
        raise ValueError("invalid zone")
    if len(fills) != 1:
        return {"eligible":False,"reason":"one additional leg maximum"}
    if not low <= proposed.price <= high or side*(proposed.price-fills[0].price)>=0:
        return {"eligible":False,"reason":"outside planned adverse zone"}
    qty, avg, be = position([*fills,proposed],side,costs)
    risk = max(0,side*(avg-original_stop)*qty+sum(f.fee for f in [*fills,proposed])+costs)
    ok = proposed.qty <= fills[0].qty and side*(proposed.price-original_stop)>0 and risk<=original_budget
    return dict(eligible=ok,reason=None if ok else "risk or invalidation",
                average=avg,break_even=be,risk=risk)
