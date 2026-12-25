var line entryLine = na
var line stopLine = na
var line tp1Line = na
var line tp2Line = na
var line tp3Line = na
var box riskBox = na
var box rewardBox = na
var array<line> archivedPlanLines = array.new<line>()
var array<label> archivedPlanLabels = array.new<label>()
if newCandidate and showRiskPlan and displayMode != "Radar Focus"
    line.delete(entryLine), line.delete(stopLine), line.delete(tp1Line), line.delete(tp2Line), line.delete(tp3Line)
    box.delete(riskBox), box.delete(rewardBox)
    entryLine := line.new(bar_index, entry, bar_index + 25, entry, color = C_INFO, extend = extend.none)
    stopLine := line.new(bar_index, stop, bar_index + 25, stop, color = C_BEAR, width = 2)
    tp1Line := line.new(bar_index, tp1, bar_index + 25, tp1, color = C_BULL)
    tp2Line := targets<2 ? na : line.new(bar_index, tp2, bar_index + 25, tp2, color = C_BULL)
    tp3Line := targets<3 ? na : line.new(bar_index, tp3, bar_index + 25, tp3, color = C_BULL, style = line.style_dashed)
    if showRiskZones
        riskBox := box.new(bar_index, math.max(entry, stop), bar_index + 25, math.min(entry, stop), bgcolor = color.new(C_BEAR, 94), border_color = color.new(C_BEAR, 72))
        rewardBox := box.new(bar_index, math.max(entry, tp3), bar_index + 25, math.min(entry, tp3), bgcolor = color.new(C_BULL, 95), border_color = color.new(C_BULL, 72))
if activeState and showRiskPlan and displayMode != "Radar Focus" and not na(entryLine)
    line.set_x2(entryLine, bar_index + 1), line.set_x2(stopLine, bar_index + 1), line.set_x2(tp1Line, bar_index + 1), line.set_x2(tp2Line, bar_index + 1), line.set_x2(tp3Line, bar_index + 1)
    line.set_y1(stopLine, stop), line.set_y2(stopLine, stop)
    if showRiskZones and not na(riskBox)
        box.set_right(riskBox, bar_index + 1), box.set_right(rewardBox, bar_index + 1)
        box.set_top(riskBox,math.max(stop,entry)), box.set_bottom(riskBox,math.min(stop,entry))
if planEndedNow
    lastPlanEndBar := bar_index
    lastPlanDirection := signalDirection
    if modelPnl<0
        consecutiveStops += 1
        lastStopBar := bar_index
    else
        consecutiveStops := 0
    if closedPlanHistorySize > 0
        string closedSummary = (signalDirection > 0 ? "▲ " : "▼ ") + setupName + " · " + signalState + (tp1Hit ? " · TP1" : "") + (tp2Hit ? " · TP2" : "") + " "+str.tostring(modelR,"#.##")+"R"
        array.push(closedPlanHistory, closedSummary)
        if array.size(closedPlanHistory) > closedPlanHistorySize
            array.shift(closedPlanHistory)
    if showArchivedPlans and archivedPlanLimit > 0 and showRiskPlan and displayMode != "Radar Focus"
        color archiveMain = signalState == "Closed TP3" ? C_BULL : signalState == "Closed Stop" ? C_BEAR : C_WARN
        line archivedEntry = line.new(activatedBar, entry, bar_index, entry, color = color.new(C_INFO, 82), width = 1)
        line archivedStop = line.new(activatedBar, stop, bar_index, stop, color = color.new(C_BEAR, 82), width = 1)
        line archivedTp1 = line.new(activatedBar, tp1, bar_index, tp1, color = color.new(C_BULL, 86), width = 1)
        line archivedTp2 = line.new(activatedBar, tp2, bar_index, tp2, color = color.new(C_BULL, 86), width = 1)
        line archivedTp3 = line.new(activatedBar, tp3, bar_index, tp3, color = color.new(C_BULL, 88), width = 1, style = line.style_dashed)
        array.push(archivedPlanLines, archivedEntry)
        array.push(archivedPlanLines, archivedStop)
        array.push(archivedPlanLines, archivedTp1)
        array.push(archivedPlanLines, archivedTp2)
        array.push(archivedPlanLines, archivedTp3)
        label archivedTag = label.new(bar_index, entry, "ARCHIVED · " + signalState, style = signalDirection > 0 ? label.style_label_down : label.style_label_up, color = color.new(C_PANEL, 45), textcolor = color.new(archiveMain, 25), size = size.tiny, tooltip = "Finished Quantara model plan. This is not a broker-confirmed fill record.")
        array.push(archivedPlanLabels, archivedTag)
        if array.size(archivedPlanLabels) > archivedPlanLimit
            label.delete(array.shift(archivedPlanLabels))
            for archiveLine = 0 to 4
                line.delete(array.shift(archivedPlanLines))
    line.delete(entryLine), line.delete(stopLine), line.delete(tp1Line), line.delete(tp2Line), line.delete(tp3Line)
    box.delete(riskBox), box.delete(rewardBox)
    entryLine := na
    stopLine := na
    tp1Line := na
    tp2Line := na
    tp3Line := na
    riskBox := na
    rewardBox := na
plot(showVwap and volumeAvailable ? vwapValue : na, "VWAP", color.new(C_CRYPTO, 20), 1, display = display.pane)
plot(showFastEma ? emaFast : na, "Fast EMA", color.new(C_INFO, 45), 1, display = display.pane)
plot(showSlowEma ? emaSlow : na, "Slow EMA", color.new(C_NEUTRAL, 45), 1, display = display.pane)
barcolor(colorBars ? color.new(f_dir_color(structureDir), 65) : na)

f_tag(array<label> pool,float price,string name,color c) =>
    if not na(price)
        int shift = 3
        for other in pool
            if math.abs(other.get_y()-price)<atr*0.3
                shift += 11
        pool.push(label.new(bar_index+shift,price,name+" "+f_fmt(price)+" · "+str.tostring((price/close-1)*100,"#.##")+"%",style=label.style_label_left,textcolor=c,color=C_PANEL,size=panelSizeEff))
var array<label> tags = array.new_label()
var array<line> guides = array.new_line()
if barstate.islast
    while tags.size()>0
        label.delete(tags.pop())
    while guides.size()>0
        line.delete(guides.pop())
    if activeState and showRiskPlan and displayMode!="Radar Focus"
        f_tag(tags,entry,"IN",C_INFO)
        f_tag(tags,stop,"SL",C_BEAR)
        f_tag(tags,tp1,"T1",C_BULL)
        f_tag(tags,targets>=2 ? tp2 : na,"T2",C_BULL)
        f_tag(tags,targets>=3 ? tp3 : na,"T3",C_BULL)
    if mapLevels and timeframe.isintraday and not mobile
        prices = array.from(dHigh,dLow,wHigh,wLow,dOpen,wOpen,rangeTop,rangeBot,eqHigh ? lastHigh : na,eqLow ? lastLow : na,midpoint,bullStructure ? lastLow : bearStructure ? lastHigh : na)
        names = array.from("PDH","PDL","PWH","PWL","DO","WO","ORH","ORL","EQH","EQL","50%","Protected")
        for [idx,px] in prices
            if not na(px) and math.abs(close-px)<atr*(learn ? 10 : 3) and (idx<4 or learn)
                guides.push(line.new(math.max(0,bar_index-45),px,bar_index+3,px,color=color.new(C_INFO,50),style=line.style_dotted))
                f_tag(tags,px,names.get(idx),C_INFO)
plotshape(newCandidate and signalDirection==1,"Long plan",shape.labelup,location.belowbar,C_BULL,text="LONG",textcolor=C_PANEL,size=size.small)
plotshape(newCandidate and signalDirection==-1,"Short plan",shape.labeldown,location.abovebar,C_BEAR,text="SHORT",textcolor=C_PANEL,size=size.small)

plotshape(watchMarkers and earlyWatch and not earlyWatch[1] and not activeState and barstate.isconfirmed and displayMode!="Radar Focus","Watch only",shape.diamond,location.abovebar,C_WARN,size=size.tiny)
