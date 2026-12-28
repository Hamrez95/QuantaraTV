string readableAlert = "Quantara Vision | " + syminfo.tickerid + " | " + timeframe.period + " | " + signalState + " | " + (not activeState and not planEndedNow ? "NONE" : signalDirection > 0 ? "LONG" : signalDirection < 0 ? "SHORT" : "NONE") + " | score=" + str.tostring(activeState or planEndedNow ? activeScore : rawScore, "#.0")
bool hasPlan = activeState or planEndedNow
bool sendEntry = alertWorkflow=="All" or alertWorkflow=="Candidate Only"
bool sendManage = alertWorkflow=="All" or alertWorkflow=="Plan Management"
bool sendRisk = sendManage or alertWorkflow=="Risk Only"
string events = ""
if sendEntry and newCandidate and alertCandidates
    events += "CANDIDATE "
if sendManage and addRetestConfirmed
    events += "RETEST_REVIEW "
if sendManage
    events += target1Now ? "TP1 " : ""
    events += target2Now ? "TP2 " : ""
    events += target3Now ? "TP3 " : ""
    events += activeState and not newCandidate and stop!=stopBefore ? "STOP_UPDATED " : ""
if sendRisk
    events += planEndedNow ? "CLOSED " : ""
    events += ambiguousBar ? "AMBIGUOUS " : invalidatedNow ? "STOP " : ""
    events += late and not late[1] ? "LATE " : ""
    events += eventBlackout and not eventBlackout[1] and alertEvents ? "BLACKOUT " : ""
    events += btcShock>2 and not (btcShock[1]>2) ? "BTC_SHOCK " : ""
    events += excessiveVol and not excessiveVol[1] ? "VOLATILITY " : ""
    events += activeState and rawScore<activeScore-15 and rawScore[1]>=activeScore-15 ? "QUALITY_DROP " : ""
if alertWorkflow=="All"
    events += alertStructure and (bosUp or bosDown) ? "BOS " : ""
    events += alertStructure and (retestUp or retestDown) ? "RETEST " : ""
    events += earlyWatch and not earlyWatch[1] ? "WATCH " : ""
    events += not earlyWatch and earlyWatch[1] and not newCandidate ? "WATCH_ENDED " : ""
    events += nearSupport and not nearSupport[1] or nearResistance and not nearResistance[1] ? "ZONE " : ""
    events += (nearSupport or nearResistance) and not (nearSupport[1] or nearResistance[1]) and (longContext or shortContext) ? "APPROACH " : ""
    events += mtfSum!=mtfSum[1] ? "MTF " : ""
    events += activeSession!=activeSession[1] ? "SESSION " : ""
    events += radarNotice!="" ? "RADAR " : ""
string meta = "{\"version\":\"2.0.0-beta.2\",\"symbol\":\""+syminfo.tickerid+"\",\"timeframe\":\""+timeframe.period+"\",\"timestamp\":"+str.tostring(time_close)+",\"events\":\""+events+"\",\"radar\":\""+radarNotice+"\",\"state\":\""+signalState+"\",\"score\":"+f_json_num(hasPlan ? activeScore : rawScore)
string terms = ",\"plan_id\":\""+planId+"\",\"direction\":"+str.tostring(signalDirection)+",\"setup\":\""+setupName+"\",\"entry\":"+f_json_num(entry)+",\"stop\":"+f_json_num(stop)+",\"initial_stop\":"+f_json_num(initialStop)+",\"tp1\":"+f_json_num(tp1)+",\"tp2\":"+f_json_num(targets>=2 ? tp2 : na)+",\"tp3\":"+f_json_num(targets>=3 ? tp3 : na)+",\"rr\":"+f_json_num(weightedRR)+",\"qty\":"+str.tostring(initialUnits,"0.########")+",\"remaining\":"+str.tostring(remaining,"0.########")
string audit = ",\"risk\":"+str.tostring(riskCapital,"0.########")+",\"currency\":\""+str.replace_all(str.replace_all(accountCurrency,"\\",""),"\"","")+"\""+",\"session\":\""+entrySession+"\",\"regime\":\""+entryRegime+"\",\"pnl\":"+str.tostring(modelPnl,"0.########")+",\"r\":"+str.tostring(modelR,"0.#####")+",\"bars\":"+str.tostring(bar_index-activatedBar)+",\"mae\":"+f_json_num(maxAdv/stopDistance)+",\"mfe\":"+f_json_num(maxFav/stopDistance)+",\"hits\":"+str.tostring(f_pct(tp1Hit)+f_pct(tp2Hit)+f_pct(tp3Hit))
string jsonAlert = meta+(sendManage and addRetestConfirmed ? ",\"zone_revision\":"+str.tostring(usedZone)+",\"zone_origin\":"+str.tostring(usedBirth)+",\"review_side\":"+str.tostring(md) : "")+(hasPlan ? terms+audit : "")+"}"
if alertsEnabled and barstate.isconfirmed and events!=""
    alert(jsonAlerts ? jsonAlert : readableAlert+" | "+events+radarNotice+(hasPlan ? " | SL "+f_fmt(stop)+" left "+str.tostring(remaining) : ""),alert.freq_once_per_bar_close)
