// The broker emulator owns fills. The panel retains the separate conservative bar model.
var float submittedQty = na
if newCandidate and strategy.position_size==0
    submittedQty := math.floor(math.min(initialUnits,math.max(0,strategy.equity*0.95/(close*syminfo.pointvalue)))/syminfo.mincontract)*syminfo.mincontract
    if submittedQty>0
        strategy.entry("QV",signalDirection==1 ? strategy.long : strategy.short,qty=submittedQty,comment=setupName)
if activeState
    if not tp1Hit and tp1ClosePct>0
        strategy.exit("T1","QV",qty=submittedQty*tp1ClosePct/100,limit=tp1,stop=stop,oca_name="P1")
    if not tp2Hit and tp2ClosePct>0
        strategy.exit("T2","QV",qty=submittedQty*tp2ClosePct/100,limit=tp2,stop=stop,oca_name="P2")
    if tp1ClosePct+tp2ClosePct<100
        strategy.exit("T3","QV",qty=submittedQty*(100-tp1ClosePct-tp2ClosePct)/100,limit=tp3,stop=stop,oca_name="P3")
if planEndedNow
    strategy.cancel_all()
    strategy.close_all(comment=signalState,immediately=true)
plot(planEndedNow ? modelR : na,"QV closed R",display=display.data_window)
plot(planEndedNow ? maxAdv/stopDistance : na,"QV MAE",display=display.data_window)
plot(planEndedNow ? maxFav/stopDistance : na,"QV MFE",display=display.data_window)
