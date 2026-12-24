// The broker emulator owns fills. The panel retains the separate conservative bar model.
if newCandidate and strategy.position_size==0
    strategy.entry("QV",signalDirection==1 ? strategy.long : strategy.short,qty=initialUnits,comment=setupName)
if activeState
    if not tp1Hit and tp1ClosePct>0
        strategy.exit("T1","QV",qty=initialUnits*tp1ClosePct/100,limit=tp1,stop=stop,oca_name="P1")
    if not tp2Hit and tp2ClosePct>0
        strategy.exit("T2","QV",qty=initialUnits*tp2ClosePct/100,limit=tp2,stop=stop,oca_name="P2")
    if tp1ClosePct+tp2ClosePct<100
        strategy.exit("T3","QV",qty=initialUnits*(100-tp1ClosePct-tp2ClosePct)/100,limit=tp3,stop=stop,oca_name="P3")
if planEndedNow
    strategy.cancel_all()
    strategy.close_all(comment=signalState,immediately=true)
plot(planEndedNow ? modelR : na,"QV closed R",display=display.data_window)
plot(planEndedNow ? maxAdv/stopDistance : na,"QV MAE",display=display.data_window)
plot(planEndedNow ? maxFav/stopDistance : na,"QV MFE",display=display.data_window)
