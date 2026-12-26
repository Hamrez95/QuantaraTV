
var float dayTop = na
var float dayBot = na
var float dOpen = na
var float dHigh = na
var float dLow = na
var float wOpen = na
var float weekTop = na
var float weekBot = na
var float wHigh = na
var float wLow = na
var array<float> ranges = array.new_float()
if timeframe.change("D") or na(dayTop)
    dHigh := dayTop
    dLow := dayBot
    if not na(dHigh)
        ranges.push(dHigh-dLow)
        if ranges.size()>14
            ranges.shift()
    dOpen := open
    dayTop := high
    dayBot := low
if timeframe.change("W") or na(weekTop)
    wHigh := weekTop
    wLow := weekBot
    wOpen := open
    weekTop := high
    weekBot := low
dayTop := math.max(dayTop,high)
dayBot := math.min(dayBot,low)
weekTop := math.max(weekTop,high)
weekBot := math.min(weekBot,low)
float adr = ranges.avg()
float usedAdr = adr>0 ? 100*(dayTop-dayBot)/adr : na
bool rollover = isForex and timeframe.isintraday and hour(time,"America/New_York")==17
bool weekend = isCrypto and (dayofweek==dayofweek.saturday or dayofweek==dayofweek.sunday)
bool killZone = timeframe.isintraday and (hour(time,"Europe/London")==8 or hour(time,"America/New_York")==9)
var float rangeTop = na
var float rangeBot = na
if timeframe.change("D") or na(rangeTop) or (nyActive and not nyActive[1])
    rangeTop := high
    rangeBot := low
float innerHigh = ta.highest(high,5)[1]
float innerLow = ta.lowest(low,5)[1]
bool eqHigh = math.abs(lastHigh-prevHigh)<atr*0.15
bool eqLow = math.abs(lastLow-prevLow)<atr*0.15
float midpoint = (lastHigh+lastLow)/2
float osc = ta.rsi(close,14)
[mac,macSignal,hist] = ta.macd(close,12,26,9)
float lowOsc = ta.valuewhen(not na(pl),osc[pivotEff],1)
float highOsc = ta.valuewhen(not na(ph),osc[pivotEff],1)
float lowMac = ta.valuewhen(not na(pl),mac[pivotEff],1)
float highMac = ta.valuewhen(not na(ph),mac[pivotEff],1)
bool divUp = not na(pl) and (pl<prevLow and (osc[pivotEff]>lowOsc or mac[pivotEff]>lowMac) or pl>prevLow and osc[pivotEff]<lowOsc)
bool divDn = not na(ph) and (ph>prevHigh and (osc[pivotEff]<highOsc or mac[pivotEff]<highMac) or ph<prevHigh and osc[pivotEff]>highOsc)
bool impulsive = math.abs(close-open)>atr*1.25
bool squeeze = ta.stdev(close,20)*4<atr*3
[plusDI,minusDI,adx] = ta.dmi(14,14)
bool chop = adx<17 and not squeeze
bool quiet = lowVolume or lowLiquidity
bool rev = chochUp or chochDown or divUp or divDn
string regime = postEventSafetyHold ? "Post news" : highEventRisk or atrPct>atrPctBase*3 ? "Abnormal" : excessiveVol ? "Expansion" : squeeze ? "Compression" : quiet ? "Thin" : rev ? "Reversal?" : chop ? "Choppy" : structureDir==0 ? "Range" : (adx>=25 ? "Strong " : "Weak ")+(structureDir>0 ? "up" : "down")
type Band
    float hi
    float lo
    int side
    int born
    bool flipped
    box art
method updateBand(Band z,bool createZone,float hi,float lo,int dir) =>
    if createZone
        box.delete(z.art)
        z.hi := hi
        z.lo := lo
        z.side := dir
        z.born := bar_index
        z.flipped := false
        if mapZones
            z.art := box.new(bar_index,hi,bar_index+1,lo,border_color=na,bgcolor=color.new(dir>0 ? C_BULL : C_BEAR,91))
    else if z.side!=0
        if bar_index-z.born>staleBars
            z.side := 0
            box.delete(z.art)
        else if z.side>0 ? close<z.lo : close>z.hi
            z.side := z.flipped ? 0 : -z.side
            z.flipped := true
            if z.side==0
                box.delete(z.art)
            else if mapZones
                z.art.set_bgcolor(color.new(C_WARN,90))
        if z.side!=0 and mapZones
            z.art.set_right(bar_index+1)
    z.side!=0 and bar_index>z.born and high>=z.lo and low<=z.hi ? z.side : 0
var Band gapZone = Band.new(na,na,0,0,false,na)
var Band orderZone = Band.new(na,na,0,0,false,na)
int gapTest = gapZone.updateBand(low>high[2] or high<low[2],low>high[2] ? low : low[2],low>high[2] ? high[2] : high,low>high[2] ? 1 : -1)
int orderTest = orderZone.updateBand(impulsive and (bosUp and close[1]<open[1] or bosDown and close[1]>open[1]),high[1],low[1],bosUp ? 1 : -1)
bool crossVwapUp = ta.crossover(close,vwapValue)
bool crossVwapDn = ta.crossunder(close,vwapValue)
f_play(int dir) =>
    bool up = dir>0
    bool reject = up ? close>open : close<open
    bool impulseBreak = up ? close>innerHigh : close<innerLow
    bool raid = up ? sweepLow : sweepHigh
    bool asiaRaid = up ? low<prevAsiaLow and close>prevAsiaLow : high>prevAsiaHigh and close<prevAsiaHigh
    bool htfTouch = up ? nearChannelSupport : nearChannelResistance
    bool londonBreak = up ? londonAsiaBreakUp : londonAsiaBreakDown
    bool vwapTurn = up ? crossVwapUp : crossVwapDn
    bool tlBreak = up ? trendBreakUp[1] and low<=downTrendNow and close>downTrendNow : trendBreakDown[1] and high>=upTrendNow and close<upTrendNow
    not extraSetups or not reject ? "" : nyActive and raid ? "NY Reversal" : londonActive and asiaRaid ? "Asia Sweep" : londonBreak ? "London Breakout" : raid ? "Failed Breakout" : gapTest==dir ? (gapZone.flipped ? "Inverse FVG" : "FVG Retest") : orderTest==dir ? (orderZone.flipped ? "Breaker" : "Order Block") : tlBreak ? "Trendline Retest" : htfTouch ? "HTF Reversal" : vwapTurn ? "VWAP Reclaim" : squeeze[1] and impulseBreak ? "Squeeze Breakout" : impulsive and impulseBreak ? "Momentum" : (chop or structureDir==0) and (up ? nearSupport : nearResistance) ? "Range Reversal" : ""
f_family(bool up) =>
    bool edge=up ? nearSupport : nearResistance
    bool rejectZ=up ? bullCandleAligned and close>open : bearCandleAligned and close<open
    bool failure=up ? bosDown[1] and close>breakLo : bosUp[1] and close<breakHi
    failure and rejectZ ? "Failed Breakout" : edge and rejectZ and chop ? "Range Reversal" : edge and rejectZ and rev ? "HTF Reversal" : ""
string playL = f_family(true)
if playL==""
    playL := f_play(1)
string playS = f_family(false)
if playS==""
    playS := f_play(-1)

// Decision engine: a candidate must pass independent Context → Location → Trigger → Economics gates.
// EMA is supporting context only; it cannot produce a candidate by itself.
f_edge(float price,int d) =>
    int ix=array.indexof(srPrices,price)
    ix<0 ? price : price+d*widths.get(ix)
float noise=math.max((spreadTicks+slippageTicks+2)*syminfo.mintick,0.12*atr+0.15*ta.sma(high-low-math.abs(close-open),10))
float anchorL=sweepLow ? low : retestUp ? math.min(low,breakHi) : nz(f_edge(nearestSupport,-1),nz(lastLow,low))
float anchorS=sweepHigh ? high : retestDown ? math.max(high,breakLo) : nz(f_edge(nearestResistance,1),nz(lastHigh,high))
float tentativeLongStop=math.round_to_mintick(math.min(anchorL,low)-noise)
float tentativeShortStop=math.round_to_mintick(math.max(anchorS,high)+noise)
float tentativeLongRisk=close-tentativeLongStop
float tentativeShortRisk=tentativeShortStop-close
float tentativeCost = close * feePct / 100 + (spreadTicks + slippageTicks) * syminfo.mintick
f_ladder(int d,float risk) =>
    float first=na
    float second=na
    float third=na
    if srPrices.size()>0
        for k=0 to srPrices.size()-1
            float dist=math.round_to_mintick(d*(srPrices.get(k)-close)-widths.get(k))
            if pending.get(k)==0 and srIsSupport.get(k)==(d<0) and d*(srPrices.get(k)-close)>0
                dist:=math.max(0,dist)
                if na(first) or dist<first
                    third:=second
                    second:=first
                    first:=dist
                else if na(second) or dist<second
                    third:=second
                    second:=dist
                else if na(third) or dist<third
                    third:=dist
    float gap=math.max(2*syminfo.mintick,atr*0.25)
    if second-first<gap
        second:=third
        third:=na
    if third-second<gap
        third:=na
    int n=na(first) ? 0 : na(second) ? 1 : na(third) ? 2 : 3
    float a1=n==1 ? 100 : partOne
    float a2=n==2 ? 100-a1 : n==3 ? partTwo : 0
    float reward=(first*a1+nz(second)*a2+nz(third)*(100-a1-a2))/100
    float ratio=n>0 and first>tentativeCost and risk>0 ? (reward-tentativeCost)/(risk+tentativeCost) : na
    [close+d*first,close+d*nz(second,first),close+d*nz(third,nz(second,first)),n,ratio]
[l1,tentativeLongTarget,l3,nL,tentativeLongNetRR]=f_ladder(1,tentativeLongRisk)
[s1,tentativeShortTarget,s3,nS,tentativeShortNetRR]=f_ladder(-1,tentativeShortRisk)
bool longStopTooWide = tentativeLongRisk > atr * maxStopAtr
bool shortStopTooWide = tentativeShortRisk > atr * maxStopAtr
bool longEconomicsPass = not na(tentativeLongNetRR) and tentativeLongNetRR >= minRR and (not rejectWideStops or not longStopTooWide) and tentativeLongRisk>=syminfo.mintick
bool shortEconomicsPass = not na(tentativeShortNetRR) and tentativeShortNetRR >= minRR and (not rejectWideStops or not shortStopTooWide) and tentativeShortRisk>=syminfo.mintick
bool longContext = structureDir > 0 and (not useMtf or mtfSum >= 1)
bool shortContext = structureDir < 0 and (not useMtf or mtfSum <= -1)
bool longLocation = nearSupport or nearChannelSupport
bool shortLocation = nearResistance or nearChannelResistance
bool longTrigger = bullCandleAligned or retestUp or channelRetestUp or londonAsiaBreakUp or trendBreakUp or playL!=""
bool shortTrigger = bearCandleAligned or retestDown or channelRetestDown or londonAsiaBreakDown or trendBreakDown or playS!=""
bool longSweepPlaybook = sweepLow and bullCandleAligned and (structureDir >= 0 or useMtf and mtfSum >= 0)
bool shortSweepPlaybook = sweepHigh and bearCandleAligned and (structureDir <= 0 or useMtf and mtfSum <= 0)
bool longBreakRetestPlaybook = (retestUp or channelRetestUp) and longContext
bool shortBreakRetestPlaybook = (retestDown or channelRetestDown) and shortContext
bool longTrendPullbackPlaybook = longContext and longLocation and longTrigger
bool shortTrendPullbackPlaybook = shortContext and shortLocation and shortTrigger
bool longSetupReady = longTrendPullbackPlaybook or longBreakRetestPlaybook or longSweepPlaybook or playL!="" and (not useMtf or mtfSum>=0)
bool shortSetupReady = shortTrendPullbackPlaybook or shortBreakRetestPlaybook or shortSweepPlaybook or playS!="" and (not useMtf or mtfSum<=0)
string longPlaybookName = playL!="" ? playL : longSweepPlaybook ? "Liquidity Sweep Reversal" : longBreakRetestPlaybook ? "Breakout Retest" : "Trend Pullback"
string shortPlaybookName = playS!="" ? playS : shortSweepPlaybook ? "Liquidity Sweep Reversal" : shortBreakRetestPlaybook ? "Breakout Retest" : "Trend Pullback"
longSetupReady := longSetupReady and (playFilter=="All" or str.contains(str.lower(longPlaybookName),str.lower(playFilter))) and (not useMtf or mtfAvailable>0 and mtfSum>=0)
shortSetupReady := shortSetupReady and (playFilter=="All" or str.contains(str.lower(shortPlaybookName),str.lower(playFilter))) and (not useMtf or mtfAvailable>0 and mtfSum<=0)
float participationScore = abnormalVol ? 10 : volumeAvailable and relativeVolume >= 1 ? 7 : not volumeAvailable ? 3 : 0
float timingScore = not showSessions or not timeframe.isintraday ? 0 : overlapActive ? 5 : londonActive or nyActive ? 4 : asiaActive ? 2 : 0
float directionalContext = str.contains(syminfo.ticker,"XAU") ? globalContextScore : isCrypto ? cryptoContextScore : isForex ? fxContextScore : globalContextScore
int locationAgeL = nz(ta.barssince(not longLocation),0)
int locationAgeS = nz(ta.barssince(not shortLocation),0)
float deduction = (lowVolume ? 7 : 0)+(excessiveVol ? 8 : 0)+(highEventRisk and eventBehavior=="Reduce Score" ? eventPenaltyInput : 0)+(chop ? 3 : 0)+(rollover or weekend and quiet ? 4 : 0)
float locWeight = chop or isForex ? 20 : 15
float trendWeight = 35-locWeight
f_score(int dir,bool loc,bool trigger,bool eco) =>
    float alignment = not useMtf ? 7.5 : mtfAvailable>0 ? 15.0*math.max(0,dir*mtfSum)/mtfAvailable : 0
    float aging = math.min(8.0,8.0*(dir>0 ? locationAgeL : locationAgeS)/staleBars)
    (structureDir==dir ? trendWeight : 0)+(loc ? locWeight : 0)+(trigger ? 15 : 0)+(eco ? 15 : 0)+alignment+participationScore+timingScore+dir*directionalContext-deduction-aging
float longScore = f_score(1,longLocation,longTrigger,longEconomicsPass)
float shortScore = f_score(-1,shortLocation,shortTrigger,shortEconomicsPass)
longScore := f_clamp(longScore, 0, 100)
shortScore := f_clamp(shortScore, 0, 100)
bool goodL = longSetupReady and longEconomicsPass
bool goodS = shortSetupReady and shortEconomicsPass
bool clash=longSetupReady and shortSetupReady
int rawDirection = clash ? 0 : goodL ? 1 : goodS ? -1 : 0
float rawScore = rawDirection > 0 ? longScore : rawDirection < 0 ? shortScore : math.max(longScore, shortScore)
string rawSetupName = rawDirection > 0 ? longPlaybookName : rawDirection < 0 ? shortPlaybookName : "No Complete Setup"
string waitingFor = rawDirection != 0 ? "Ready" : longContext and longLocation ? "WAIT FOR BULLISH TRIGGER" : shortContext and shortLocation ? "WAIT FOR BEARISH TRIGGER" : longContext ? "WAIT FOR LONG LOCATION" : shortContext ? "WAIT FOR SHORT LOCATION" : "WAIT FOR CONTEXT"
bool barConfirmed = barstate.isconfirmed
bool blockedByEvent = eventBlackout
var int candidatesToday = 0
var int consecutiveStops = 0
var int lastStopBar = na
var float plannedRiskToday = 0
var float dayNet = 0
var float weekNet = 0
if timeframe.change("W")
    weekNet := 0
bool newTradingDay = ta.change(time("D")) != 0
if newTradingDay
    candidatesToday := 0
    plannedRiskToday := 0
    dayNet := 0
float configuredRiskCapital = (riskMode == "Percentage" ? accountBalance * riskPct / 100 : fixedRisk) * (consecutiveStops>0 ? 0.5 : 1)
bool dailyPlanLimit = candidatesToday >= maxCandidatesPerDay
bool dailyRiskLimit = plannedRiskToday + configuredRiskCapital > accountBalance * dailyRiskBudgetPct / 100
bool stopStreakCooldown = consecutiveStops >= maxConsecutiveStops and not na(lastStopBar) and bar_index - lastStopBar < stopCooldownBars
float proposedQty = f_qty(configuredRiskCapital,rawDirection>0 ? tentativeLongRisk : tentativeShortRisk,tentativeCost)
bool lossLock = dayNet<=-accountBalance*lossPct/100 or weekNet<=-accountBalance*weeklyPct/100
bool configLock = na(conversion) or conversion<=0 or accountBalance<=0 or rawDirection!=0 and proposedQty<=0 or partOne+partTwo>100 or not chart.is_standard
string guardrailReason = configLock ? "CHECK SIZE / SPLITS / CHART" : lossLock ? "MODEL LOSS LIMIT" : eventBlackout ? eventStatus : dailyPlanLimit ? "DAILY PLAN LIMIT" : dailyRiskLimit ? "DAILY RISK BUDGET" : stopStreakCooldown ? "STOP-STREAK COOLDOWN" : ""
bool candidate = signalsAllowed and (rawDirection>=0 or s3>0) and barConfirmed and rawDirection != 0 and rawScore >= minScoreEff and not blockedByEvent and not dailyPlanLimit and not dailyRiskLimit and not stopStreakCooldown and guardrailReason==""
bool earlyWatch = signalsAllowed and (longContext and longLocation or shortContext and shortLocation) and not candidate
// A WATCH has no finished candidate direction yet. Show the stronger provisional side so its gate count is useful instead of misleadingly reading 1/5.
int assessmentDirection = clash ? 0 : rawDirection != 0 ? rawDirection : longScore > shortScore ? 1 : shortScore > longScore ? -1 : structureDir
bool contextGate = assessmentDirection > 0 ? longContext : assessmentDirection < 0 ? shortContext : false
bool locationGate = assessmentDirection > 0 ? longLocation : assessmentDirection < 0 ? shortLocation : false
bool triggerGate = assessmentDirection > 0 ? longTrigger : assessmentDirection < 0 ? shortTrigger : false
bool economicsGate = assessmentDirection > 0 ? longEconomicsPass : assessmentDirection < 0 ? shortEconomicsPass : false
bool safetyGate = guardrailReason == ""
int readinessCount = (contextGate ? 1 : 0) + (locationGate ? 1 : 0) + (triggerGate ? 1 : 0) + (economicsGate ? 1 : 0) + (safetyGate ? 1 : 0)
string readinessText = "C" + (contextGate ? "✓" : "·") + " L" + (locationGate ? "✓" : "·") + " T" + (triggerGate ? "✓" : "·") + " E" + (economicsGate ? "✓" : "·") + " S" + (safetyGate ? "✓" : "!")
string qualityText = clash ? "NO TRADE" : not candidate ? (not contextGate or readinessCount<2 ? "WAIT" : assessmentDirection>0 ? "LONG WATCH" : assessmentDirection<0 ? "SHORT WATCH" : "WAIT") : rawScore>=90 and readinessCount==5 ? "QUALITY A+" : rawScore>=80 and readinessCount==5 ? "QUALITY A" : readinessCount==5 ? "QUALITY B" : "QUALITY C"

waitingFor := clash ? "NO TRADE / CONFLICT" : candidate ? "Ready" : assessmentDirection==0 or not contextGate or readinessCount<2 ? "WAIT FOR CONTEXT" : not locationGate ? (assessmentDirection>0 ? "WATCH LONG ZONE" : "WATCH SHORT ZONE") : not triggerGate ? (assessmentDirection>0 ? "ARMED LONG" : "ARMED SHORT") : not economicsGate ? "WAIT / NET R" : "WAIT CONFIRMATION"
