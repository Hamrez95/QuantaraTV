// Confirmed higher-timeframe bundle: all fields use a one-bar offset with lookahead_on.
// The same five request contexts now carry EMA/RSI plus confirmed pivots in UDT objects.
// UDT transport also avoids Pine's combined tuple-element ceiling.
MtfData rawM1 = request.security(syminfo.tickerid, tf1, f_mtf_data(pivotEff), lookahead = barmerge.lookahead_on, calc_bars_count = requestBars)
MtfData rawM2 = request.security(syminfo.tickerid, tf2, f_mtf_data(pivotEff), lookahead = barmerge.lookahead_on, calc_bars_count = requestBars)
MtfData rawM3 = request.security(syminfo.tickerid, tf3, f_mtf_data(pivotEff), lookahead = barmerge.lookahead_on, calc_bars_count = requestBars)
MtfData rawM4 = request.security(syminfo.tickerid, tf4, f_mtf_data(pivotEff), lookahead = barmerge.lookahead_on, calc_bars_count = requestBars)
MtfData rawM5 = request.security(syminfo.tickerid, tf5, f_mtf_data(pivotEff), lookahead = barmerge.lookahead_on, calc_bars_count = requestBars)
MtfData m1 = na(rawM1) ? MtfData.new() : rawM1
MtfData m2 = na(rawM2) ? MtfData.new() : rawM2
MtfData m3 = na(rawM3) ? MtfData.new() : rawM3
MtfData m4 = na(rawM4) ? MtfData.new() : rawM4
MtfData m5 = na(rawM5) ? MtfData.new() : rawM5
bool tf1Usable = timeframe.in_seconds(tf1) >= chartSeconds
bool tf2Usable = timeframe.in_seconds(tf2) >= chartSeconds
bool tf3Usable = timeframe.in_seconds(tf3) >= chartSeconds
bool tf4Usable = timeframe.in_seconds(tf4) >= chartSeconds
bool tf5Usable = timeframe.in_seconds(tf5) >= chartSeconds
int mtf1 = tf1Usable ? f_tf_state(m1.fast, m1.slow, m1.rsi) : 2
int mtf2 = tf2Usable ? f_tf_state(m2.fast, m2.slow, m2.rsi) : 2
int mtf3 = tf3Usable ? f_tf_state(m3.fast, m3.slow, m3.rsi) : 2
int mtf4 = tf4Usable ? f_tf_state(m4.fast, m4.slow, m4.rsi) : 2
int mtf5 = tf5Usable ? f_tf_state(m5.fast, m5.slow, m5.rsi) : 2
int mtfSum = (mtf1 == 2 ? 0 : mtf1) + (mtf2 == 2 ? 0 : mtf2) + (mtf3 == 2 ? 0 : mtf3) + (mtf4 == 2 ? 0 : mtf4) + (mtf5 == 2 ? 0 : mtf5)
int mtfAvailable = (mtf1 == 2 ? 0 : 1) + (mtf2 == 2 ? 0 : 1) + (mtf3 == 2 ? 0 : 1) + (mtf4 == 2 ? 0 : 1) + (mtf5 == 2 ? 0 : 1)
bool mtfConflict = useMtf and (mtfAvailable == 0 or math.abs(mtfSum) <= 1)
float dcOldLow = channelDecisionTf == "TF 1" ? m1.oldLow : channelDecisionTf == "TF 2" ? m2.oldLow : channelDecisionTf == "TF 3" ? m3.oldLow : channelDecisionTf == "TF 5" ? m5.oldLow : m4.oldLow
float dcNewLow = channelDecisionTf == "TF 1" ? m1.newLow : channelDecisionTf == "TF 2" ? m2.newLow : channelDecisionTf == "TF 3" ? m3.newLow : channelDecisionTf == "TF 5" ? m5.newLow : m4.newLow
int dcOldLowTime = channelDecisionTf == "TF 1" ? m1.oldLowTime : channelDecisionTf == "TF 2" ? m2.oldLowTime : channelDecisionTf == "TF 3" ? m3.oldLowTime : channelDecisionTf == "TF 5" ? m5.oldLowTime : m4.oldLowTime
int dcNewLowTime = channelDecisionTf == "TF 1" ? m1.newLowTime : channelDecisionTf == "TF 2" ? m2.newLowTime : channelDecisionTf == "TF 3" ? m3.newLowTime : channelDecisionTf == "TF 5" ? m5.newLowTime : m4.newLowTime
float dcOldHigh = channelDecisionTf == "TF 1" ? m1.oldHigh : channelDecisionTf == "TF 2" ? m2.oldHigh : channelDecisionTf == "TF 3" ? m3.oldHigh : channelDecisionTf == "TF 5" ? m5.oldHigh : m4.oldHigh
float dcNewHigh = channelDecisionTf == "TF 1" ? m1.newHigh : channelDecisionTf == "TF 2" ? m2.newHigh : channelDecisionTf == "TF 3" ? m3.newHigh : channelDecisionTf == "TF 5" ? m5.newHigh : m4.newHigh
int dcOldHighTime = channelDecisionTf == "TF 1" ? m1.oldHighTime : channelDecisionTf == "TF 2" ? m2.oldHighTime : channelDecisionTf == "TF 3" ? m3.oldHighTime : channelDecisionTf == "TF 5" ? m5.oldHighTime : m4.oldHighTime
int dcNewHighTime = channelDecisionTf == "TF 1" ? m1.newHighTime : channelDecisionTf == "TF 2" ? m2.newHighTime : channelDecisionTf == "TF 3" ? m3.newHighTime : channelDecisionTf == "TF 5" ? m5.newHighTime : m4.newHighTime
string decisionChannelName = channelDecisionTf == "TF 1" ? f_tf_name(tf1) : channelDecisionTf == "TF 2" ? f_tf_name(tf2) : channelDecisionTf == "TF 3" ? f_tf_name(tf3) : channelDecisionTf == "TF 5" ? f_tf_name(tf5) : f_tf_name(tf4)
float decisionChannelSeconds = channelDecisionTf == "TF 1" ? timeframe.in_seconds(tf1) : channelDecisionTf == "TF 2" ? timeframe.in_seconds(tf2) : channelDecisionTf == "TF 3" ? timeframe.in_seconds(tf3) : channelDecisionTf == "TF 5" ? timeframe.in_seconds(tf5) : timeframe.in_seconds(tf4)
bool channelTfUsable = channelDecisionTf != "Off" and decisionChannelSeconds > chartSeconds
bool decisionChannelAsc = channelTfUsable and not na(dcOldLow) and not na(dcNewLow) and dcNewLowTime > dcOldLowTime and dcNewLow > dcOldLow
bool decisionChannelDesc = channelTfUsable and not na(dcOldHigh) and not na(dcNewHigh) and dcNewHighTime > dcOldHighTime and dcNewHigh < dcOldHigh
float decisionChannelSlope = decisionChannelAsc ? (dcNewLow - dcOldLow) / math.max(1, dcNewLowTime - dcOldLowTime) : decisionChannelDesc ? (dcNewHigh - dcOldHigh) / math.max(1, dcNewHighTime - dcOldHighTime) : na
float decisionChannelEdge = decisionChannelAsc ? dcOldLow + decisionChannelSlope * (time - dcOldLowTime) : decisionChannelDesc ? dcOldHigh + decisionChannelSlope * (time - dcOldHighTime) : na
bool nearChannelSupport = decisionChannelAsc and math.abs(close - decisionChannelEdge) <= atr * 0.65
bool nearChannelResistance = decisionChannelDesc and math.abs(close - decisionChannelEdge) <= atr * 0.65
bool channelBreakDown = decisionChannelAsc and close < decisionChannelEdge - atr * breakoutAtr and close[1] >= decisionChannelEdge[1] - atr * breakoutAtr
bool channelBreakUp = decisionChannelDesc and close > decisionChannelEdge + atr * breakoutAtr and close[1] <= decisionChannelEdge[1] + atr * breakoutAtr
bool channelRetestUp = decisionChannelDesc and ta.barssince(channelBreakUp) > 0 and ta.barssince(channelBreakUp) <= 12 and low <= decisionChannelEdge + atr * 0.25 and close > decisionChannelEdge
bool channelRetestDown = decisionChannelAsc and ta.barssince(channelBreakDown) > 0 and ta.barssince(channelBreakDown) <= 12 and high >= decisionChannelEdge - atr * 0.25 and close < decisionChannelEdge
var array<line> htfChannelLines = array.new<line>()
var array<label> htfChannelLabels = array.new<label>()
if barstate.islast
    f_clear_mtf(htfChannelLines, htfChannelLabels)
    bool htfOverlayEnabled = showHtfTrendlines and displayMode != "Radar Focus"
    f_draw_mtf_channel(htfChannelLines, htfChannelLabels, htfOverlayEnabled and showHtf1 and timeframe.in_seconds(tf1) > chartSeconds, f_tf_name(tf1), int(timeframe.in_seconds(tf1) * 1000), m1.oldLow, m1.oldLowTime, m1.newLow, m1.newLowTime, m1.oldHigh, m1.oldHighTime, m1.newHigh, m1.newHighTime)
    f_draw_mtf_channel(htfChannelLines, htfChannelLabels, htfOverlayEnabled and showHtf2 and timeframe.in_seconds(tf2) > chartSeconds, f_tf_name(tf2), int(timeframe.in_seconds(tf2) * 1000), m2.oldLow, m2.oldLowTime, m2.newLow, m2.newLowTime, m2.oldHigh, m2.oldHighTime, m2.newHigh, m2.newHighTime)
    f_draw_mtf_channel(htfChannelLines, htfChannelLabels, htfOverlayEnabled and showHtf3 and timeframe.in_seconds(tf3) > chartSeconds, f_tf_name(tf3), int(timeframe.in_seconds(tf3) * 1000), m3.oldLow, m3.oldLowTime, m3.newLow, m3.newLowTime, m3.oldHigh, m3.oldHighTime, m3.newHigh, m3.newHighTime)
    f_draw_mtf_channel(htfChannelLines, htfChannelLabels, htfOverlayEnabled and showHtf4 and timeframe.in_seconds(tf4) > chartSeconds, f_tf_name(tf4), int(timeframe.in_seconds(tf4) * 1000), m4.oldLow, m4.oldLowTime, m4.newLow, m4.newLowTime, m4.oldHigh, m4.oldHighTime, m4.newHigh, m4.newHighTime)
    f_draw_mtf_channel(htfChannelLines, htfChannelLabels, htfOverlayEnabled and showHtf5 and timeframe.in_seconds(tf5) > chartSeconds, f_tf_name(tf5), int(timeframe.in_seconds(tf5) * 1000), m5.oldLow, m5.oldLowTime, m5.newLow, m5.newLowTime, m5.oldHigh, m5.oldHighTime, m5.newHigh, m5.newHighTime)
float cryptoContextScore = 0
string cryptoNarrative = "Unavailable"
float btcCorrelation = na
float coverage = 0
float btcRelative = na
float ethBtc = na
float fxNzd = na
string basket = ""
float stableMove = na
float marketBreadth = na
float btcShock = na
float chartRoc = ta.roc(close,contextRocLen)
if isCrypto and enableCrypto and resourceProfile != "Chart Focus"
    [btcDc, btcDr, btcDe, btcDa] = request.security(btcDomSymbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
    [usdtDc, usdtDr, usdtDe, usdtDa] = request.security(usdtDomSymbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
    [total2c, total2r, total2e, total2a] = request.security(total2Symbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
    [btcc, btcr, btce, btca] = request.security(btcSymbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
    float total3r = na
    if fullMacro
        [total3c_, total3r_, total3e_, total3a_] = request.security(total3Symbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
        [totalc_, totalr_, totale_, totala_] = request.security(totalSymbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
        [ethdc_, ethdr_, ethde_, ethda_] = request.security(ethDomSymbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
        [ethc_, ethr_, ethe_, etha_] = request.security(ethSymbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
        total3r := total3r_
        ethBtc := ethc_/btcc
    bool chartIsBtc = syminfo.basecurrency=="BTC"
    bool chartIsAlt = not chartIsBtc and syminfo.basecurrency!="ETH"
    coverage := 25*(f_pct(not na(total2r))+f_pct(not na(usdtDr))+f_pct(not na(btcr))+f_pct(not na(btcDr)))
    btcShock := btca>0 ? math.abs(btcc-btcc[1])/btca : na
    if fullMacro
        float secondMove = request.security(stableFeed,timeframe.period,ta.roc(close,contextRocLen),ignore_invalid_symbol=true,calc_bars_count=requestBars)
        stableMove := usdtDr+secondMove
        marketBreadth := total3r-total2r
    btcRelative := chartRoc-btcr
    float broadCrypto = f_signed(total2r,1.5)-f_signed(usdtDr,1.5)+f_signed(btcr,1)
    float leadershipAdjustment = f_signed(btcDr,chartIsBtc ? 1.5 : chartIsAlt ? -1.5 : 0)
    cryptoContextScore := f_clamp(broadCrypto+leadershipAdjustment-f_signed(stableMove,0.5)+f_signed(marketBreadth,chartIsAlt ? 0.5 : 0),-contextWeight,contextWeight)
    cryptoNarrative := coverage<100 ? "Partial feed" : usdtDr>0 and total2r<0 ? "Altcoin pressure" : chartIsAlt and total2r>btcr and btcDr<0 ? "Alt rotation" : btcr==0 ? "Flat BTC" : btcr>0 ? "BTC rising" : "BTC falling"
    btcCorrelation := ta.correlation(close, btcc, 50)
float fxContextScore = 0
string fxNarrative = "Unavailable"
float baseStrength = na
float quoteStrength = na
if isForex and enableForex and resourceProfile != "Chart Focus"
    string b = syminfo.basecurrency
    string q = syminfo.currency
    eurusdR = request.security(fxPrefix + "EURUSD", timeframe.period, f_fx(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
    gbpusdR = request.security(fxPrefix + "GBPUSD", timeframe.period, f_fx(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
    usdjpyR = request.security(fxPrefix + "USDJPY", timeframe.period, f_fx(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
    audusdR = request.security(fxPrefix + "AUDUSD", timeframe.period, f_fx(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
    usdcadR = request.security(fxPrefix + "USDCAD", timeframe.period, f_fx(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
    usdchfR = request.security(fxPrefix + "USDCHF", timeframe.period, f_fx(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
    fxNzd := request.security(fxPrefix+"NZDUSD",timeframe.period,f_fx(),ignore_invalid_symbol=true,calc_bars_count=requestBars)
    int cnt = f_pct(not na(eurusdR))+f_pct(not na(gbpusdR))+f_pct(not na(usdjpyR))+f_pct(not na(audusdR))+f_pct(not na(usdcadR))+f_pct(not na(usdchfR))+f_pct(not na(fxNzd))
    coverage := cnt*100.0/7
    float usd = cnt>0 ? (-nz(eurusdR)-nz(gbpusdR)+nz(usdjpyR)-nz(audusdR)+nz(usdcadR)+nz(usdchfR)-nz(fxNzd))/cnt : na
    baseStrength := b=="NZD" ? fxNzd : f_currency_strength(b,usd,eurusdR,gbpusdR,-usdjpyR,audusdR,-usdcadR,-usdchfR)
    quoteStrength := q=="NZD" ? fxNzd : f_currency_strength(q,usd,eurusdR,gbpusdR,-usdjpyR,audusdR,-usdcadR,-usdchfR)
    fxContextScore := f_clamp(nz(baseStrength-quoteStrength)/2,-contextWeight,contextWeight)
    fxNarrative := na(baseStrength-quoteStrength) ? "Unavailable" : b+(baseStrength>quoteStrength ? " > " : baseStrength<quoteStrength ? " < " : " = ")+q
    basket := "EU "+f_fmt(eurusdR)+" GB "+f_fmt(gbpusdR)+" JP "+f_fmt(-usdjpyR)+" AU "+f_fmt(audusdR)+" US "+f_fmt(usd)+" CA "+f_fmt(-usdcadR)+" CH "+f_fmt(-usdchfR)+" NZ "+f_fmt(fxNzd)
float globalContextScore = 0
string globalNarrative = "Reduced by profile"
if enableGlobal and (balancedContext or fullMacro)
    [vixc, vixr, vixe, vixa] = request.security(vixSymbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
    [dxyc, dxyr, dxye, dxya] = request.security(dxySymbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
    [spxc, spxr, spxe, spxa] = request.security(spxSymbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
    float y10r = na
    float y2r = na
    float goldr = na
    if fullMacro
        [y10c_, y10r_, y10e_, y10a_] = request.security(us10ySymbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
        [y2c_, y2r_, y2e_, y2a_] = request.security(us2ySymbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
        [goldc_, goldr_, golde_, golda_] = request.security(goldSymbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
        [ndxc_, ndxr_, ndxe_, ndxa_] = request.security(ndxSymbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
        [oilc_, oilr_, oile_, oila_] = request.security(oilSymbol, timeframe.period, f_context_tuple(), ignore_invalid_symbol = true, calc_bars_count = requestBars)
        y10r := y10r_
        y2r := y2r_
        goldr := goldr_
    float equityRisk = f_signed(spxr,2)-f_signed(vixr,1.5)
    bool goldLike = str.contains(str.upper(syminfo.ticker), "GOLD") or str.contains(str.upper(syminfo.ticker), "XAU")
    bool usdLike = str.contains(str.upper(syminfo.ticker), "DXY")
    bool equityLike = isStock or marketType == "Index"
    globalContextScore := f_clamp(goldLike ? -f_signed(dxyr,2)+f_signed(vixr,1)-f_signed(y10r,1) : usdLike ? f_signed(dxyr,3) : equityLike ? equityRisk : 0,-contextWeight,contextWeight)
    if isForex
        fxContextScore := f_clamp(fxContextScore+f_signed(dxyr,syminfo.basecurrency=="USD" ? 1 : syminfo.currency=="USD" ? -1 : 0),-contextWeight,contextWeight)
    if not isForex and not isCrypto
        coverage := (f_pct(not na(dxyr))+f_pct(not na(spxr))+f_pct(not na(vixr)))*100.0/3
    globalNarrative := na(dxyr) or dxyr==0 ? "USD unavailable / flat" : goldLike ? (nz(dxyr) < 0 ? "Gold tailwind · USD softer" : "Gold headwind · USD firmer") : usdLike ? (nz(dxyr) > 0 ? "USD strength" : "USD weakness") : equityLike and nz(vixr) > 0 and nz(spxr) < 0 ? "Risk-off · equity pressure" : equityLike and nz(vixr) < 0 and nz(spxr) > 0 ? "Risk-on · volatility easing" : "Intermarket context not mapped to this asset"
float econ1 = na
float econ2 = na
float stockRevenue = na
float stockNetIncome = na
string econCountry1Eff = autoMapEconomic and isForex ? f_econ_country(syminfo.basecurrency) : econCountry1
string econCountry2Eff = autoMapEconomic and isForex ? f_econ_country(syminfo.currency) : econCountry2
if enableEconomic and fullMacro
    econ1 := request.economic(econCountry1Eff, econField1, gaps = barmerge.gaps_off, ignore_invalid_symbol = true)
    econ2 := request.economic(econCountry2Eff, econField2, gaps = barmerge.gaps_off, ignore_invalid_symbol = true)
if isStock and enableStockFinancials and fullMacro
    stockRevenue := request.financial(syminfo.tickerid, "TOTAL_REVENUE", "FQ", gaps = barmerge.gaps_off, ignore_invalid_symbol = true)
    stockNetIncome := request.financial(syminfo.tickerid, "NET_INCOME", "FQ", gaps = barmerge.gaps_off, ignore_invalid_symbol = true)
bool event1Active = f_in_event(event1Time) and f_market_matches(event1Market)
bool event2Active = f_in_event(event2Time) and f_market_matches(event2Market)
bool event3Active = f_in_event(event3Time) and f_market_matches(event3Market)
bool highEventRisk = event1Active and event1Impact == "High" or event2Active and event2Impact == "High" or event3Active and event3Impact == "High"
int highTime1 = event1Impact == "High" and event1Time > 0 and event1Time <= time_close and f_market_matches(event1Market) ? event1Time : 0
int highTime2 = event2Impact == "High" and event2Time > 0 and event2Time <= time_close and f_market_matches(event2Market) ? event2Time : 0
int highTime3 = event3Impact == "High" and event3Time > 0 and event3Time <= time_close and f_market_matches(event3Market) ? event3Time : 0
int latestHighEventTime = math.max(highTime1, math.max(highTime2, highTime3))
int barsAfterHighEvent = ta.barssince(latestHighEventTime>0 and nz(latestHighEventTime[1])!=latestHighEventTime)
bool postEventSafetyHold = eventBehavior == "Hard Blackout" and not na(barsAfterHighEvent) and barsAfterHighEvent >= 0 and barsAfterHighEvent < postEventClosedBars
bool eventBlackout = highEventRisk and (eventBehavior == "Hard Blackout" or eventBehavior == "Block Candidate") or postEventSafetyHold
bool anyEventConfigured = event1Time > 0 or event2Time > 0 or event3Time > 0
string eventName = event1Active and event1Impact=="High" ? event1Name : event2Active and event2Impact=="High" ? event2Name : event3Active and event3Impact=="High" ? event3Name : event1Active ? event1Name : event2Active ? event2Name : event3Active ? event3Name : ""
int eventTime = event1Active and event1Impact=="High" ? event1Time : event2Active and event2Impact=="High" ? event2Time : event3Active and event3Impact=="High" ? event3Time : event1Active ? event1Time : event2Active ? event2Time : event3Active ? event3Time : 0
string eventForecast = event1Active and event1Impact=="High" ? event1Forecast : event2Active and event2Impact=="High" ? event2Forecast : event3Active and event3Impact=="High" ? event3Forecast : event1Active ? event1Forecast : event2Active ? event2Forecast : event3Active ? event3Forecast : ""
string eventPrevious = event1Active and event1Impact=="High" ? event1Previous : event2Active and event2Impact=="High" ? event2Previous : event3Active and event3Impact=="High" ? event3Previous : event1Active ? event1Previous : event2Active ? event2Previous : event3Active ? event3Previous : ""
string eventStatus = not anyEventConfigured ? "NO MANUAL EVENT CONFIGURED" : postEventSafetyHold ? "POST-EVENT HOLD · " + str.tostring(math.max(0, postEventClosedBars - barsAfterHighEvent)) + " BARS" : highEventRisk and timenow < eventTime ? "HIGH IMPACT IN " + str.tostring(math.max(0, math.round((eventTime - timenow) / 60000))) + "m" : highEventRisk and timenow >= eventTime ? "EVENT BLACKOUT ACTIVE" : event1Active or event2Active or event3Active ? "EVENT RISK ACTIVE" : "NO ACTIVE EVENT WINDOW"
float eventMoveAtr = eventTime > 0 and time >= eventTime ? (close - ta.valuewhen(time[1] < eventTime and time >= eventTime, open, 0)) / atr : na
string eventReaction = na(eventMoveAtr) ? "Observed reaction pending" : math.abs(eventMoveAtr) < 0.5 ? "Muted observed reaction" : eventMoveAtr > 0 ? "Observed move up · " + str.tostring(eventMoveAtr, "#.##") + " ATR" : "Observed move down · " + str.tostring(math.abs(eventMoveAtr), "#.##") + " ATR"
int eventBarsSince = eventTime > 0 ? ta.barssince(time[1] < eventTime and time >= eventTime) : na
string reactionState = not na(eventBarsSince) and eventBarsSince >= reactionBars ? math.sign(close - nz(ta.valuewhen(time[1] < eventTime and time >= eventTime, close, 0), close)) == math.sign(nz(eventMoveAtr)) ? "continued" : "faded" : "developing"
float oiDelta = na
float funding = na
if isCrypto and enableCrypto and resourceProfile!="Chart Focus"
    if hasDerivatives and oiFeed!=""
        oiDelta := request.security(oiFeed,timeframe.period,ta.roc(close,contextRocLen),ignore_invalid_symbol=true,calc_bars_count=requestBars)
    if hasDerivatives and fundingFeed!=""
        funding := request.security(fundingFeed,timeframe.period,close,ignore_invalid_symbol=true,calc_bars_count=requestBars)
string flowState = na(oiDelta) ? "OI unavailable" : chartRoc*oiDelta<0 ? "OI divergence" : "OI aligned"
