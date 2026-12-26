var table panel = table.new(f_pos(panelPos), 4, 45, bgcolor = color.new(C_PANEL, 0), frame_color = C_BORDER, frame_width = 1, border_color = C_BORDER)
bool independent = splitPanels and panelPos!=radarPos and panelPos!=contextPos and radarPos!=contextPos and not mobile
var table radarPanel = independent ? table.new(f_pos(radarPos),4,16,bgcolor=C_PANEL) : panel
var table ctxPanel = independent ? table.new(f_pos(contextPos),4,12,bgcolor=C_PANEL) : panel
f_radarPanel(int c, int r, string txt, color txtColor = #E6EDF3, color bg = #111821, string align = text.align_left, string tip = "") => table.cell(radarPanel, c, r, txt, text_color = txtColor==#E6EDF3 ? C_TEXT : txtColor, bgcolor = mobile ? (r==0 ? (light ? #E4EFFA : #20364C) : r%2==0 ? C_PANEL : (light ? #F2F6FB : #182535)) : bg==#111821 ? C_PANEL : bg, text_size = panelSizeEff, text_halign = align, tooltip = showTooltips ? tip : "")
f_ctxPanel(int c, int r, string txt, color txtColor = #E6EDF3, color bg = #111821, string align = text.align_left, string tip = "") => table.cell(ctxPanel, c, r, txt, text_color = txtColor==#E6EDF3 ? C_TEXT : txtColor, bgcolor = mobile ? (r==0 ? (light ? #E4EFFA : #20364C) : r%2==0 ? C_PANEL : (light ? #F2F6FB : #182535)) : bg==#111821 ? C_PANEL : bg, text_size = panelSizeEff, text_halign = align, tooltip = showTooltips ? tip : "")
f_cell(int c, int r, string txt, color txtColor = #E6EDF3, color bg = #111821, string align = text.align_left, string tip = "") => table.cell(panel, c, r, txt, text_color = txtColor==#E6EDF3 ? C_TEXT : txtColor, bgcolor = mobile ? (r==0 ? (light ? #E4EFFA : #20364C) : r%2==0 ? C_PANEL : (light ? #F2F6FB : #182535)) : bg==#111821 ? C_PANEL : bg, text_size = panelSizeEff, text_halign = align, tooltip = showTooltips ? tip : "")
f_show_context(int startRow) =>
    int row=startRow
    int signalRows = row
    if independent
        row := 0
    if not presentation and (beginnerMode and compactMode)
        string simpleContext = isCrypto and enableCrypto ? cryptoNarrative : isForex and enableForex ? fxNarrative : enableGlobal and balancedContext ? globalNarrative : "Technical context only"
        f_ctxPanel(0, row, "CONTEXT", C_CRYPTO, C_PANEL, text.align_left, "Broader market context. It has a small score weight and is never a certain prediction."), f_ctxPanel(1, row, simpleContext, C_TEXT), f_ctxPanel(2, row, "MODE", C_MUTED), f_ctxPanel(3, row, "Manual only", C_MUTED, C_PANEL, text.align_left, "Quantara Vision never opens, closes, or verifies an exchange position. This is an availability note, not a signal block."), row += 1
    if not presentation and (isCrypto and enableCrypto and not (beginnerMode and compactMode))
        f_ctxPanel(0, row, "CRYPTO CONTEXT", C_CRYPTO, C_PANEL, text.align_left, "Limited-weight context from dominance, market-cap proxies, Bitcoin leadership, and current-symbol correlation. It is not a prediction."), f_ctxPanel(1, row, cryptoNarrative, C_TEXT), f_ctxPanel(2, row, "BTC corr", C_MUTED, C_PANEL, text.align_left, "Rolling correlation between the chart symbol and Bitcoin."), f_ctxPanel(3, row, na(btcCorrelation) ? "—" : str.tostring(btcCorrelation, "#.##"), C_TEXT), row += 1
    if not presentation and (isForex and enableForex and not (beginnerMode and compactMode))
        f_ctxPanel(0, row, "FOREX CONTEXT", C_CRYPTO, C_PANEL, text.align_left, "Relative base/quote currency-strength approximation from a limited major-pair basket. It is not centralized order flow."), f_ctxPanel(1, row, fxNarrative, C_TEXT), f_ctxPanel(2, row, "Strength Δ", C_MUTED, C_PANEL, text.align_left, "Base currency strength minus quote currency strength."), f_ctxPanel(3, row, str.tostring(baseStrength-quoteStrength, "#.##"), C_TEXT), row += 1
    if not presentation and (enableGlobal and (balancedContext or fullMacro) and not (beginnerMode and compactMode))
        f_ctxPanel(0, row, "GLOBAL", C_CRYPTO, C_PANEL, text.align_left, "Modest intermarket context from configured USD, volatility, yield, equity, gold, and oil proxies. Relationships can change by regime."), f_ctxPanel(1, row, globalNarrative, C_TEXT), f_ctxPanel(2, row, "Weight", C_MUTED), f_ctxPanel(3, row, str.tostring(globalContextScore, "#.##"), C_TEXT), row += 1
    if not presentation and (not (beginnerMode and compactMode) or eventBlackout)
        f_ctxPanel(0, row, "EVENT", eventBlackout ? C_WARN : C_MUTED, C_PANEL, text.align_left, "Manual scheduled-event risk slot. Pine cannot fetch CNBC, arbitrary live headlines, or a live calendar."), f_ctxPanel(1, row, eventStatus, eventBlackout ? C_WARN : C_MUTED), f_ctxPanel(2, row, eventName + (eventForecast != "" ? " F:" + eventForecast + " P:" + eventPrevious : ""), C_TEXT), f_ctxPanel(3, row, f_post_event(eventTime) ? eventReaction + " · " + reactionState : "", C_MUTED), row += 1
    if not presentation and (enableEconomic and fullMacro)
        f_ctxPanel(0, row, "MACRO · SLOW", C_CRYPTO, C_PANEL, text.align_left, "Latest Pine-supported economic values. Slow-moving context only; never an intraday trigger."), f_ctxPanel(1, row, econCountry1Eff + " " + econField1 + " " + f_fmt(econ1), C_TEXT), f_ctxPanel(2, row, econCountry2Eff + " " + econField2 + " " + f_fmt(econ2), C_TEXT), f_ctxPanel(3, row, "Context only", C_MUTED), row += 1
    if not presentation and (isStock and enableStockFinancials and fullMacro)
        f_ctxPanel(0, row, "STOCK · FQ", C_CRYPTO, C_PANEL, text.align_left, "Latest available quarterly financial context for stock symbols. Displayed but not forced into technical signal scoring."), f_ctxPanel(1, row, "Revenue " + f_fmt(stockRevenue), C_TEXT), f_ctxPanel(2, row, "Net income " + f_fmt(stockNetIncome), C_TEXT), f_ctxPanel(3, row, "Not scored", C_MUTED), row += 1
    if independent
        row := signalRows
    if closedPlanHistorySize > 0 and array.size(closedPlanHistory) > 0 and row < 29
        int historyRows = math.min(3, array.size(closedPlanHistory))
        for historyOffset = 0 to historyRows - 1
            int historyIndex = array.size(closedPlanHistory) - 1 - historyOffset
            string historyLabel = historyOffset == 0 ? "LAST PLAN" : "PLAN -" + str.tostring(historyOffset)
            f_cell(0, row, historyLabel, C_MUTED, C_PANEL, text.align_left, "Bounded indicator plan history. It records model state, not broker-confirmed fills."), f_cell(1, row, array.get(closedPlanHistory, historyIndex), C_TEXT), f_cell(2, row, historyOffset == 0 ? "GUARD" : "", C_MUTED), f_cell(3, row, historyOffset == 0 ? str.tostring(candidatesToday) + "/" + str.tostring(maxCandidatesPerDay) + " · S" + str.tostring(consecutiveStops) : "", guardrailReason != "" and historyOffset == 0 ? C_WARN : C_MUTED), row += 1
    row
f_show_learn(int startRow) =>
    int row=startRow
    if learn or fa
        f_cell(0,row,fa ? "راهنما" : "Guide",C_INFO), f_cell(1,row,fa ? (activeState ? "مدیریت برنامه" : earlyWatch ? "منتظر تأیید" : "بدون ورود") : "C context · L location"), f_cell(2,row,fa ? "شرط" : "T trigger"), f_cell(3,row,fa ? "ریسک و ایمنی" : "E cost · S safety"), row+=1
    if learn
        f_cell(0,row,"Nearest S"), f_cell(1,row,f_fmt(nearestSupport),C_BULL), f_cell(2,row,"Nearest R"), f_cell(3,row,f_fmt(nearestResistance),C_BEAR), row+=1
        f_cell(0,row,"Net R · L/S"), f_cell(1,row,str.tostring(tentativeLongNetRR,"#.##")+" / "+str.tostring(tentativeShortNetRR,"#.##")), f_cell(2,row,"Minimum"), f_cell(3,row,str.tostring(minRR)), row+=1
        f_cell(0,row,"Data / MTF",C_MUTED), f_cell(1,row,str.tostring(coverage,"#")+"% · "+str.tostring(mtfAvailable)+"/5"), f_cell(2,row,"ADR used"), f_cell(3,row,str.tostring(usedAdr,"#")+"%"), row+=1
        f_cell(0,row,"S L T E"), f_cell(1,row,str.tostring(structureDir==assessmentDirection ? trendWeight : 0)+" "+str.tostring(locationGate ? locWeight : 0)+" "+str.tostring(triggerGate ? 15 : 0)+" "+str.tostring(economicsGate ? 15 : 0)), f_cell(2,row,"VOL TIME −"), f_cell(3,row,str.tostring(participationScore)+" "+str.tostring(timingScore)+" −"+str.tostring(deduction)), row+=1
        f_cell(0,row,close>midpoint ? "Premium" : "Discount"), f_cell(1,row,divUp ? "Div ▲" : divDn ? "Div ▼" : killZone ? "Kill zone" : "—"), f_cell(2,row,"Δ score"), f_cell(3,row,str.tostring(rawScore-minScoreEff,"#.0")), row+=1
        f_cell(0,row,"Close · s"), f_cell(1,row,barstate.isrealtime ? str.tostring(math.max(0,math.round((time_close-timenow)/1000))) : "—"), f_cell(2,row,"Day / Week"), f_cell(3,row,str.tostring(dayNet,"#.##")+" / "+str.tostring(weekNet,"#.##")), row+=1
        f_cell(0,row,"MTF · Macro"), f_cell(1,row,str.tostring(useMtf ? 15.0*math.max(0,assessmentDirection*mtfSum)/math.max(1,mtfAvailable) : 7.5,"#.1")+" / "+str.tostring(assessmentDirection*directionalContext,"#.1")), f_cell(2,row,"Age loss"), f_cell(3,row,str.tostring(math.min(8.0,8.0*(assessmentDirection>0 ? locationAgeL : locationAgeS)/staleBars),"#.1")), row+=1
        f_cell(0,row,"Penalty"), f_cell(1,row,(lowVolume ? "Volume " : "")+(excessiveVol ? "ATR " : "")+(chop ? "Chop " : "")+(highEventRisk ? "Event " : "")+(rollover or weekend and quiet ? "Timing" : "")), f_cell(2,row,"Model FX"), f_cell(3,row,syminfo.currency+"→"+accountCurrency+" "+str.tostring(conversion,"#.######"),autoFx or syminfo.currency==accountCurrency ? C_MUTED : C_WARN), row+=1
        f_cell(0,row,"Score",C_MUTED), f_cell(1,row,str.repeat("▰",int(math.max(0,math.min(10,nz(rawScore)/10)))),C_INFO), f_cell(2,row,"Feeds"), f_cell(3,row,str.repeat("▰",int(coverage/10)),C_CRYPTO), row+=1
        if isCrypto
            f_cell(0,row,"vs BTC"), f_cell(1,row,str.tostring(btcRelative,"#.##")), f_cell(2,row,"ETH/BTC"), f_cell(3,row,f_fmt(ethBtc)), row+=1
            f_cell(0,row,flowState), f_cell(1,row,str.tostring(oiDelta,"#.##")), f_cell(2,row,"Funding"), f_cell(3,row,str.tostring(funding,"#.######")), row+=1
            f_cell(0,row,str.contains(syminfo.ticker,".P") ? "Perp" : "Other crypto"), f_cell(1,row,btcShock>2 ? "BTC SHOCK" : weekend ? "Weekend" : "—"), f_cell(2,row,"Stable Δ"), f_cell(3,row,str.tostring(stableMove,"#.##")), row+=1
        if isForex
            f_cell(0,row,"FX ROC",C_INFO,C_PANEL,text.align_left,basket), f_cell(1,row,rollover ? "ROLLOVER" : fxNarrative), row+=1
    f_cell(0, row, "RISKS", C_CRYPTO, C_PANEL, text.align_left, "Main reasons to wait, reduce confidence, or reject a setup."), f_cell(1, row, mtfConflict ? "MTF conflict" : excessiveVol ? "High volatility" : volCompression ? "Compression" : "—", mtfConflict or excessiveVol ? C_WARN : C_MUTED), f_cell(2, row, lowVolume ? "Low volume" : highEventRisk ? "Event risk" : volExpansion ? "Expansion" : "—", lowVolume or highEventRisk ? C_WARN : C_MUTED), f_cell(3, row, volumeQuality, C_MUTED), row += 1
    row
f_show_trade(int startRow,color stateColor) =>
    int row=startRow
    if activeState
        f_cell(0, row, "ENTRY", C_MUTED, C_PANEL, text.align_left, "Reference entry captured when the candidate was confirmed."), f_cell(1, row, f_fmt(entry), C_INFO), f_cell(2, row, "STOP", C_MUTED, C_PANEL, text.align_left, "Structural invalidation price. The stop is never widened after activation."), f_cell(3, row, f_fmt(stop), C_BEAR), row += 1
        f_cell(0, row, "TP1", C_MUTED, C_PANEL, text.align_left, "Nearest opposing band edge."), f_cell(1, row, f_fmt(tp1), C_BULL), f_cell(2, row, "TP2", C_MUTED, C_PANEL, text.align_left, "Second planned profit objective at 2.5 times the initial stop distance."), f_cell(3, row, (targets>=2 ? f_fmt(tp2) : "—"), C_BULL), row += 1
        f_cell(0, row, "TP3", C_MUTED, C_PANEL, text.align_left, "Third independent obstacle if available."), f_cell(1, row, (targets>=3 ? f_fmt(tp3) : "—"), C_BULL), f_cell(2, row, "NET PLAN R", C_MUTED, C_PANEL, text.align_left, "Estimated reward-to-risk after configured fees, spread, and slippage."), f_cell(3, row, na(weightedRR) ? "—" : "1:" + str.tostring(weightedRR, "#.##"), weakEconomics ? C_WARN : C_BULL), row += 1
        if not beginnerMode or displayMode == "Full"
            f_cell(0, row, isForex ? "Lots approx." : "Units", C_MUTED), f_cell(1, row, str.tostring(isForex ? forexLots : units, "#.####"), C_TEXT), f_cell(2, row, "Margin est.", C_MUTED), f_cell(3, row, str.tostring(estimatedMargin, "#.##") + " " + accountCurrency, C_TEXT), row += 1
        f_cell(0, row, "INVALIDATION", C_WARN, C_PANEL, text.align_left, "Price condition that makes the setup thesis invalid."), f_cell(1, row, signalDirection > 0 ? "Below stop" : "Above stop", C_WARN), f_cell(2, row, "RISK", C_MUTED, C_PANEL, text.align_left, "Planned account risk from your Risk Management settings."), f_cell(3, row, str.tostring(riskCapital, "#.##") + " " + accountCurrency, C_TEXT), row += 1
        string managementAction = not tp1Hit ? "At TP1: close " + str.tostring(tp1ClosePct) + "%" : not tp2Hit ? (breakEvenApplied ? "Stop at break-even" : "TP1 done · keep stop") : trailAfterTp2 ? "Trail remaining position" : "Hold to TP3"
        f_cell(0, row, "NEXT ACTION", C_INFO, C_PANEL, text.align_left, "Suggested manual plan management. It is not an exchange instruction or automated close."), f_cell(1, row, managementAction, C_INFO), f_cell(2, row, "PLAN", C_MUTED), f_cell(3, row, signalState, stateColor), row += 1
        f_cell(0, row, "WHY", C_INFO, C_PANEL, text.align_left, "Up to three independent evidence families supporting the candidate."), f_cell(1, row, setupName, C_TEXT, C_PANEL, text.align_left, "The named trigger that was captured when this plan activated."), f_cell(2, row, lockedWhy, C_TEXT), f_cell(3, row, isForex ? str.tostring(forexStopPips, "#.1") + " pips" : lockedWhere, C_TEXT), row += 1
        f_cell(0,row,"LEFT",C_MUTED), f_cell(1,row,str.tostring(remaining,"#.######")+"/"+str.tostring(initialUnits,"#.######")), f_cell(2,row,"Model P/L",C_MUTED), f_cell(3,row,str.tostring(modelPnl,"#.##")+" "+accountCurrency), row+=1
        f_cell(0,row,"Last entry",C_INFO), f_cell(1,row,tp1Hit ? "Scale-out" : late ? "LATE" : f_fmt(lastEntry),late ? C_WARN : C_TEXT), f_cell(2,row,"Mix R",C_MUTED), f_cell(3,row,str.tostring(weightedRR,"#.##")), row+=1
        if learn or displayMode=="Management"
            f_cell(0,row,"Margin",C_MUTED), f_cell(1,row,estimatedMargin>accountBalance ? "OVER BUDGET" : str.tostring(estimatedMargin,"#.##"),C_WARN), f_cell(2,row,"Zero equity*",C_MUTED), f_cell(3,row,isCrypto ? f_fmt(approxLiq) : "—",C_WARN,C_PANEL,text.align_left,"Isolated linear approximation without maintenance margin, fees or funding. Not an exchange liquidation price."), row+=1
            f_cell(0,row,"Net at T1/2/3",C_MUTED)
            for [i,t] in array.from(tp1,tp2,tp3)
                f_cell(i+1,row,i>=targets ? "—" : str.tostring(initialUnits*contractMultiplier*(signalDirection*(t-entry)-fixedCost),"#.##"),C_BULL)
            row+=1
    row
f_show_scan(int offsetRow) =>
    int row=offsetRow
    int mainRows = row
    if independent
        row := 0
    if showRadarEff
        f_radarPanel(0, row, "QUANTARA RADAR", C_CRYPTO, C_PANEL, text.align_left, "Configured-symbol scanner only. It is not an unlimited market screener and its headers are not clickable."), f_radarPanel(1, row, radarState, C_MUTED), f_radarPanel(2, row, "Breadth "+str.tostring(breadth)+"/"+str.tostring(validSymbols), C_MUTED), f_radarPanel(3, row, radarTf, C_INFO), row += 1
        if radarState == "Collapsed"
            int longs = 0
            int shorts = 0
            for i = 0 to radarLimit - 1
                longs += array.get(radarDirs, i) > 0 ? 1 : 0
                shorts += array.get(radarDirs, i) < 0 ? 1 : 0
            f_radarPanel(0, row, str.tostring(longs) + " LONG", C_BULL), f_radarPanel(1, row, str.tostring(shorts) + " SHORT", C_BEAR), f_radarPanel(2, row, str.tostring(validSymbols - longs - shorts) + " WAIT", C_WARN), f_radarPanel(3, row, str.tostring(radarLimit-validSymbols)+" N/A", C_MUTED), row += 1
        else
            f_radarPanel(0, row, "SYMBOL", C_MUTED, C_SURFACE), f_radarPanel(1, row, "BIAS", C_MUTED, C_SURFACE), f_radarPanel(2, row, "SCORE", C_MUTED, C_SURFACE), f_radarPanel(3, row, "WARN", C_MUTED, C_SURFACE), row += 1
            int requestedRows = radarState == "Expanded" ? radarLimit : math.min(6, radarLimit)
            int rowsToShow = math.min(requestedRows, math.min(45-row,radarOrder.size()))
            if rowsToShow>0
                for i = 0 to rowsToShow - 1
                    int radarIndex = array.get(radarOrder, i)
                    float rs = array.get(radarScores, radarIndex)
                    int rd = array.get(radarDirs, radarIndex)
                    float rv = array.get(radarVols, radarIndex)
                    string symbolText = array.get(radarSymbols, radarIndex)
                    string shortSymbol = str.contains(symbolText, ":") ? array.get(str.split(symbolText, ":"), 1) : symbolText
                    bool changed = array.get(radarChanged, radarIndex)
                    string radarAction = na(rs) ? "N/A" : duplicate.get(radarIndex) ? "PEER" : eventBlackout ? "CHECK EVENT" : rs>=minScoreEff and rd!=0 ? "SCAN" : changed ? "NEW" : "WATCH"
                    string aux = radarState=="Expanded" and not na(rs) ? " "+kinds.get(radarIndex)+" R "+str.tostring(ratios.get(radarIndex),"#.1")+" V "+str.tostring(rv,"#.1")+" Δ"+str.tostring(changes.get(radarIndex),"#.1")+" · "+str.tostring(bar_index-sinceFlip.get(radarIndex))+"b" : ""
                    f_radarPanel(0, row, shortSymbol, C_TEXT), f_radarPanel(1, row, f_tf_mark(rd) + (rd > 0 ? " LONG" : rd < 0 ? " SHORT" : " WAIT"), f_dir_color(rd)), f_radarPanel(2, row, na(rs) ? "—" : str.tostring(math.round(rs)), C_TEXT), f_radarPanel(3, row, radarAction+aux, radarAction == "SCAN" ? C_BULL : radarAction == "WATCH" ? C_MUTED : C_WARN), row += 1
    if independent
        row := mainRows
    if debug and row < 29
        int contextReq = resourceProfile == "Chart Focus" ? 0 : isForex ? 7 : isCrypto ? (fullMacro ? 8 : 4) : 0
        int globalReq = balancedContext ? 3 : fullMacro ? 8 : 0
        int econReq = enableEconomic and fullMacro ? 2 : 0
        int stockReq = isStock and enableStockFinancials and fullMacro ? 2 : 0
        int radarReq = showRadarEff ? radarLimit : 0
        int estimatedReq = (autoFx ? 7 : 6) + contextReq + globalReq + econReq + stockReq + radarReq + (showRadarEff and timeframe.in_seconds(radarHigher)>timeframe.in_seconds(radarTf) ? radarLimit : 0) + (isCrypto and fullMacro ? 1 : 0) + (isCrypto and hasDerivatives ? 2 : 0)
        f_cell(0, row, "DEBUG", C_CRYPTO), f_cell(1, row, "Requests " + str.tostring(estimatedReq) + "/40", estimatedReq <= 36 ? C_BULL : C_WARN), f_cell(2, row, marketType + " · " + styleEff, C_TEXT), f_cell(3, row, resourceProfile, C_MUTED)

    true

f_mobile() =>
    f_cell(0,0,"QV 1.0",C_CRYPTO), f_cell(1,0,activeState ? (signalDirection>0 ? "LONG" : "SHORT") : clash ? "NO TRADE" : invalidatedNow ? "INVALIDATED" : guardrailReason!="" ? "BLOCKED" : str.contains(waitingFor,"ARMED") ? "ARMED" : str.contains(waitingFor,"WATCH") ? "WATCH" : "WAIT",activeState ? f_dir_color(signalDirection) : C_WARN)
    f_cell(0,1,activeState ? "SL" : "Score",C_MUTED), f_cell(1,1,activeState ? f_fmt(stop) : str.tostring(math.round(rawScore))+" / 100")
    f_cell(0,2,activeState ? "Next" : "Action",C_INFO), f_cell(1,2,activeState ? f_fmt(not tp1Hit ? tp1 : not tp2Hit ? tp2 : tp3) : waitingFor)
    if mobile
        f_cell(0,3,"Market",C_MUTED), f_cell(1,3,regime)
        f_cell(0,4,late or guardrailReason!="" ? "Risk" : "Checks",C_WARN), f_cell(1,4,late ? "Late" : guardrailReason!="" ? guardrailReason : str.tostring(readinessCount)+" / 5 · MTF "+str.tostring(mtfAvailable))
        f_cell(0,5,"Support",C_BULL), f_cell(1,5,na(nearestSupport) ? "—" : f_fmt(f_edge(nearestSupport,-1))+" – "+f_fmt(f_edge(nearestSupport,1)))
        f_cell(0,6,"Resistance",C_BEAR), f_cell(1,6,na(nearestResistance) ? "—" : f_fmt(f_edge(nearestResistance,-1))+" – "+f_fmt(f_edge(nearestResistance,1)))
        if activeState
            f_cell(0,7,"Confirmed",C_INFO), f_cell(1,7,setupName)
            f_cell(0,8,"Entry / last valid"), f_cell(1,8,f_fmt(entry)+" / "+f_fmt(lastEntry))
            f_cell(0,9,"Net R · qty"), f_cell(1,9,str.tostring(weightedRR,"#.##")+" · "+str.tostring(initialUnits,"#.########"))
            f_cell(0,10,"Targets",C_BULL), f_cell(1,10,f_fmt(tp1)+(targets>=2 ? " / "+f_fmt(tp2) : "")+(targets>=3 ? " / "+f_fmt(tp3) : ""))
    true
if barstate.islast
    table.clear(panel, 0, 0, 3, 44)
    int row = 0
    if independent
        table.clear(radarPanel,0,0,3,15)
        table.clear(ctxPanel,0,0,3,11)
    if mobile or displayMode=="Minimal"
        f_mobile()
    else if showSignalPanel
        color stateColor = signalState == "Closed Stop" or signalState == "Ambiguous Bar" ? C_BEAR : signalState == "Closed TP3" ? C_BULL : not activeState ? C_MUTED : signalDirection > 0 ? C_BULL : signalDirection < 0 ? C_BEAR : signalState == "High Risk" or eventBlackout ? C_WARN : C_NEUTRAL
        string panelQuality = activeState ? activeQuality : qualityText
        string stateText = signalState == "Candidate" or signalState == "Active Plan" ? (signalDirection > 0 ? "▲ LONG ACTIVE" : "▼ SHORT ACTIVE") : signalState == "Protected" ? "◈ TP1 · PROTECTED" : signalState == "Runner" ? "◈ TP2 · RUNNER" : signalState == "TP1 Hit" ? "◈ TP1 HIT" : signalState == "TP2 Hit" ? "◈ TP2 HIT" : signalState == "Early Watch" ? "◆ EARLY WATCH" : signalState == "Closed Stop" ? "× CLOSED · STOP" : signalState == "Closed TP3" ? "✓ CLOSED · TP3" : signalState == "Ambiguous Bar" ? "⚠ AMBIGUOUS BAR" : signalState == "Expired Event" ? "⛔ EXPIRED · EVENT" : signalState=="Closed Parts" ? "CLOSED · PARTS" : signalState=="Expired" ? "EXPIRED" : signalState == "High Risk" or eventBlackout ? "⛔ NO NEW TRADES" : "— NO TRADE"
        string guideTip = "Color guide: teal ▲ = bullish/support/target; coral ▼ = bearish/resistance/stop; amber ◆ = wait or warning; blue = entry or information; purple = broader context. Signals are decision support, not certainty."
        f_cell(0, row, "QUANTARA VISION", C_CRYPTO), f_cell(1, row, "v1.0.0" + (showGuide ? " ⓘ" : ""), C_MUTED, C_PANEL, text.align_left, showGuide ? guideTip : ""), f_cell(2, row, syminfo.ticker, C_TEXT), f_cell(3, row, timeframe.period, C_MUTED), row += 1
        f_cell(0, row, stateText, stateColor, C_PANEL, text.align_left, "Current setup lifecycle. Candidate means conditions passed the score threshold; it does not imply certainty."), f_cell(1, row, activeState ? setupName : rawSetupName, C_TEXT, C_PANEL, text.align_left, "Detected setup family. Candle patterns contribute only when aligned with structure, level, trend, session, sweep, or retest context."), f_cell(2, row, "SCORE", C_MUTED, C_PANEL, text.align_left, "Explainable confidence score from 0 to 100 after penalties. Higher is stronger, not certain."), f_cell(3, row, str.tostring(math.round(activeState ? activeScore : rawScore)) + " · " + panelQuality, panelQuality == "QUALITY A" ? C_BULL : panelQuality == "QUALITY B" ? C_INFO : C_WARN, C_PANEL, text.align_right, "Quality A requires all five independent readiness checks and score 80+. Quality B requires all checks and the configured minimum score. Neither is a win-rate claim."), row += 1
        f_cell(0, row, "REGIME", C_MUTED, C_PANEL, text.align_left, "Confirmed structure and EMA context: BULL, BEAR, or RANGE."), f_cell(1, row, regime, f_dir_color(structureDir)), f_cell(2, row, "SESSION", C_MUTED, C_PANEL, text.align_left, marketStatusTip), f_cell(3, row, showMarketStatus ? marketStatus : activeSession, C_INFO, C_PANEL, text.align_left, marketStatusTip), row += 1
        if not activeState and displayMode != "Minimal"
            f_cell(0, row, "NEXT ACTION", C_INFO, C_PANEL, text.align_left, "Decision ladder: Context → Location → Trigger → Economics. This states the first missing gate or a hard safety block."), f_cell(1, row, guardrailReason != "" ? guardrailReason : waitingFor, guardrailReason != "" ? C_WARN : waitingFor == "Ready" ? C_BULL : C_WARN), f_cell(2, row, "LOCATION", C_MUTED, C_PANEL, text.align_left, "Nearest clustered support/resistance or confirmed selected higher-timeframe channel edge."), f_cell(3, row, nearSupport ? "SUPPORT" : nearResistance ? "RESISTANCE" : nearChannelSupport ? decisionChannelName + " CH SUP" : nearChannelResistance ? decisionChannelName + " CH RES" : "NONE", C_TEXT), row += 1
        if displayMode != "Minimal"
            f_cell(0, row, activeState ? "LIVE CHECK" : "READINESS", C_INFO, C_PANEL, text.align_left, "C = Context, L = Location, T = Trigger, E = Economics, S = Safety. A check mark means that independent gate is currently passing; ! means a guardrail is blocking new plans."), f_cell(1, row, readinessText, readinessCount == 5 ? C_BULL : C_WARN), f_cell(2, row, "GATES", C_MUTED, C_PANEL, text.align_left, "Five independent gates must pass for Quality A or B. A live active plan keeps its captured quality while this row shows current conditions."), f_cell(3, row, str.tostring(readinessCount) + "/5", readinessCount == 5 ? C_BULL : C_WARN), row += 1
        if enableMtf
            f_cell(0, row, "MTF", C_MUTED, C_PANEL, text.align_left, "Confirmed multi-timeframe trend states. ▲ bullish, ▼ bearish, ◆ range/conflicted, … unavailable because the selected timeframe is lower than the chart. HTF values use closed bars."), f_cell(1, row, f_tf_name(tf1) + " " + f_tf_mark(mtf1), f_tf_color(mtf1)), f_cell(2, row, f_tf_name(tf2) + " " + f_tf_mark(mtf2) + "  " + f_tf_name(tf3) + " " + f_tf_mark(mtf3), f_dir_color(mtfSum)), f_cell(3, row, f_tf_name(tf4) + " " + f_tf_mark(mtf4)+"  "+f_tf_name(tf5)+" "+f_tf_mark(mtf5), f_tf_color(mtf4)), row += 1
        row := f_show_trade(row,stateColor)
        row := f_show_learn(row)
        row := f_show_context(row)
    f_show_scan(row)
