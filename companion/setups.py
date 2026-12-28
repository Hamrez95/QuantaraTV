"""Confirmed candle setup rules for research. No orders or inferred fills."""
def setup(previous, current, zone, side, regime, atr):
    # OHLC tuples. Caller supplies only completed candles and confirmed zones.
    if atr <= 0 or side not in (-1,1) or zone.low > zone.high:
        raise ValueError("invalid setup")
    op,hi,lo,cl = current
    prev = previous[3]
    edge = zone.high if side == 1 else zone.low
    far = zone.low if side == 1 else zone.high
    close_out = side*(cl-edge)>0
    candle = side*(cl-op)>0
    touch = lo <= zone.high and hi >= zone.low
    swept = lo < far if side == 1 else hi > far
    if swept and close_out and candle and regime == "range":
        return "sweep"
    if touch and close_out and candle and side*(prev-edge)>0 and regime == "trend":
        return "pullback"
    return "wait"

def protected_add(preview, confirmed, fresh, room, event=False):
    return bool(preview["eligible"] and confirmed and fresh and room and not event)
