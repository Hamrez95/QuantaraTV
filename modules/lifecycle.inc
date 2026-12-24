var string signalState = "None"
var int signalDirection = 0
var float entry = na
var float stop = na
var float tp1 = na
var float tp2 = na
var float tp3 = na
var float activeScore = na
var string setupName = "No Setup"
var int activatedBar = na
var int lastPlanEndBar = na
var int lastPlanDirection = 0
var bool tp1Hit = false
var bool tp2Hit = false
var bool tp3Hit = false
var bool breakEvenApplied = false
var string activeQuality = "WATCH"
var array<string> closedPlanHistory = array.new_string()
bool newCandidate = false
bool invalidatedNow = false
bool stoppedNow = false
bool target1Now = false
bool target2Now = false
bool target3Now = false
bool ambiguousBar = false

var float initialStop = na
var float initialUnits = na
var float remaining = na
var float modelPnl = 0
var float fixedCost = na
var string lockedWhy = ""
var string lockedWhere = ""
var string planId = ""
var int started = na
var float excursionHi = na
var float excursionLo = na
var string entryRegime = ""
var string entrySession = ""
float exitDelta = 0
float stopBefore = stop

bool activeState = signalState == "Candidate" or signalState == "Confirmed" or signalState == "Active Plan" or signalState == "TP1 Hit" or signalState == "Protected" or signalState == "TP2 Hit" or signalState == "Runner"
bool cooldownPassed = na(lastPlanEndBar) or bar_index - lastPlanEndBar >= reentryCooldownBars
bool fresh = rawDirection>0 ? not longTrigger[1] : not shortTrigger[1]
bool reentryAllowed = cooldownPassed and (not requireFreshTrigger or fresh or rawDirection!=lastPlanDirection)
waitingFor := not signalsAllowed ? "ANALYSIS" : guardrailReason!="" ? guardrailReason : rawDirection!=0 and not barConfirmed ? (confirmClose ? "WAIT CLOSE" : "PREVIEW ONLY") : rawDirection!=0 and rawScore<minScoreEff ? "SCORE < "+str.tostring(minScoreEff) : not reentryAllowed and rawDirection!=0 ? "COOLDOWN / NEW TRIGGER" : rawDirection==0 and (longSetupReady or shortSetupReady) ? "CHECK R:R / CONFLICT" : waitingFor
if activeState and barConfirmed
    excursionHi := math.max(excursionHi,high)
    excursionLo := math.min(excursionLo,low)
    invalidatedNow := signalDirection > 0 ? low <= stop : high >= stop
    stoppedNow := invalidatedNow
    target1Now := not tp1Hit and (signalDirection > 0 ? high >= tp1 : low <= tp1)
    target2Now := not tp2Hit and (signalDirection > 0 ? high >= tp2 : low <= tp2)
    target3Now := not tp3Hit and (signalDirection > 0 ? high >= tp3 : low <= tp3)
    ambiguousBar := invalidatedNow and (target1Now or target2Now or target3Now)
    if ambiguousBar
        target1Now := false
        target2Now := false
        target3Now := false
    tp1Hit := tp1Hit or target1Now
    tp2Hit := tp2Hit or target2Now
    tp3Hit := tp3Hit or target3Now
    float fill1 = initialUnits*(target1Now ? tp1ClosePct/100 : 0)
    float fill2 = initialUnits*(target2Now ? tp2ClosePct/100 : 0)
    float afterParts = math.max(0,remaining-fill1-fill2)
    bool byEvent = expirePlanAtHighEvent and highEventRisk
    bool byAge = bar_index-activatedBar>=structureExpiry or not tp1Hit and bar_index-activatedBar>=staleBars
    bool finishedParts = afterParts<=initialUnits*0.0000001
    bool endTrade = invalidatedNow or target3Now or byEvent or byAge or finishedParts
    float exitPrice = invalidatedNow ? (signalDirection>0 ? math.min(open,stop) : math.max(open,stop)) : target3Now ? tp3 : close
    exitDelta := contractMultiplier*((signalDirection*(tp1-entry)-fixedCost)*fill1+(signalDirection*(tp2-entry)-fixedCost)*fill2+(endTrade ? afterParts*(signalDirection*(exitPrice-entry)-fixedCost) : 0))
    remaining := endTrade ? 0 : afterParts
    modelPnl += exitDelta
    dayNet += exitDelta
    weekNet += exitDelta
    if endTrade
        signalState := ambiguousBar ? "Ambiguous Bar" : invalidatedNow ? "Closed Stop" : target3Now ? "Closed TP3" : finishedParts ? "Closed Parts" : byEvent ? "Expired Event" : "Expired"
    else
        if target1Now and afterTp1Action=="Move Stop To Break-even"
            stop := math.round_to_mintick(entry+signalDirection*math.ceil(fixedCost/syminfo.mintick)*syminfo.mintick)
            breakEvenApplied := true
        if tp2Hit and trailAfterTp2
            float nextStop = trailType=="Swing" ? (signalDirection>0 ? lastLow : lastHigh) : close-signalDirection*atr*trailFactor
            if not na(nextStop) and (close-nextStop)*signalDirection>0
                stop := math.round_to_mintick(signalDirection>0 ? math.max(stop,nextStop) : math.min(stop,nextStop))
        signalState := tp2Hit ? (trailAfterTp2 ? "Runner" : "TP2 Hit") : breakEvenApplied ? "Protected" : tp1Hit ? "TP1 Hit" : "Active Plan"
else if not activeState and candidate and reentryAllowed
    signalState := "Candidate"
    signalDirection := rawDirection
    entry := close
    float structuralStop = rawDirection > 0 ? tentativeLongStop : tentativeShortStop
    float structuralDistance = math.abs(entry - structuralStop)
    stop := structuralStop
    tp1 := math.round_to_mintick(rawDirection > 0 ? entry + structuralDistance * 1.5 : entry - structuralDistance * 1.5)
    tp2 := rawDirection > 0 ? tentativeLongTarget : tentativeShortTarget
    tp3 := math.round_to_mintick(rawDirection > 0 ? math.max(tp2+math.max(syminfo.mintick,structuralDistance), entry + structuralDistance * 3.5) : math.min(tp2-math.max(syminfo.mintick,structuralDistance), entry - structuralDistance * 3.5))
    initialStop := stop
    initialUnits := proposedQty
    remaining := initialUnits
    fixedCost := tentativeCost
    modelPnl := 0
    started := time_close
    excursionHi := entry
    excursionLo := entry
    entryRegime := regime
    entrySession := activeSession
    planId := syminfo.tickerid+"-"+timeframe.period+"-"+str.tostring(time)
    lockedWhy := abnormalVol ? "Volume spike" : "MTF "+str.tostring(mtfSum)
    lockedWhere := nearSupport ? "Support" : nearResistance ? "Resistance" : activeSession
    activeScore := rawScore
    setupName := rawSetupName
    activeQuality := qualityText
    activatedBar := bar_index
    tp1Hit := false
    tp2Hit := false
    tp3Hit := false
    breakEvenApplied := false
    candidatesToday += 1
    plannedRiskToday += configuredRiskCapital
    newCandidate := true
else if earlyWatch and not activeState
    signalState := "Early Watch"
else if not activeState and not earlyWatch
    signalState := highEventRisk and eventBehavior == "High-Risk Warning" ? "High Risk" : "None"
if not activeState and not newCandidate and (signalState=="None" or signalState=="Early Watch")
    signalDirection := 0
bool planEndedNow = activeState and remaining==0
activeState := not na(remaining) and remaining>0
float stopDistance = math.abs(entry-initialStop)
float costPerUnit = fixedCost
float netRiskPerUnit = (stopDistance+fixedCost)*contractMultiplier
float riskCapital = initialUnits*netRiskPerUnit
float units = remaining
float notional = remaining*entry*contractMultiplier
float suggestedLeverage = isCrypto ? math.min(leverageCap,100/liquidationBufferPct) : 1
float estimatedMargin = notional/suggestedLeverage
float netRR = stopDistance>0 ? (math.abs(tp2-entry)-fixedCost)/(stopDistance+fixedCost) : na
float blended = (tp1*tp1ClosePct+tp2*tp2ClosePct+tp3*(100-tp1ClosePct-tp2ClosePct))/100
float weightedRR = (signalDirection*(blended-entry)-fixedCost)/(stopDistance+fixedCost)
float lastEntry = (tp2+minRR*initialStop)/(1+minRR)-signalDirection*fixedCost
bool late = activeState and (close-lastEntry)*signalDirection>0
float forexLots = units/forexLotUnits
float forexStopPips = stopDistance/pipSizeInput
float modelR = modelPnl/(initialUnits*netRiskPerUnit)
float approxLiq = entry*(1-signalDirection/suggestedLeverage)
float maxFav = signalDirection>0 ? excursionHi-entry : entry-excursionLo
float maxAdv = signalDirection>0 ? entry-excursionLo : excursionHi-entry
bool weakEconomics = not na(netRR) and netRR < minRR
