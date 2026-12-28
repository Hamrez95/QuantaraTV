f_pos(string p) => p == "Top Left" ? position.top_left : p == "Bottom Right" ? position.bottom_right : p == "Bottom Left" ? position.bottom_left : position.top_right
f_clamp(float value, float lo, float hi) => math.max(lo, math.min(hi, value))
f_fmt(float value) => na(value) ? "—" : str.tostring(value, format.mintick)
f_json_num(float value) => na(value) ? "null" : str.tostring(value, "0.##########")
f_dir_text(int direction) => direction > 0 ? "▲ BULL" : direction < 0 ? "▼ BEAR" : "◆ RANGE"
f_dir_color(int direction) => direction > 0 ? C_BULL : direction < 0 ? C_BEAR : C_WARN
f_tf_state(float fast, float slow, float rsi) => na(fast) or na(slow) or na(rsi) ? 2 : fast > slow and rsi > 52 ? 1 : fast < slow and rsi < 48 ? -1 : 0
f_tf_mark(int state) => state == 2 ? "…" : state > 0 ? "▲" : state < 0 ? "▼" : "◆"
f_tf_color(int state) => state == 2 ? C_MUTED : f_dir_color(state)
f_tf_name(string tf) => tf == "5" ? "5m" : tf == "15" ? "15m" : tf == "60" ? "1H" : tf == "240" ? "4H" : tf == "1D" or tf == "D" ? "1D" : tf
f_currency_strength(string c, float usd, float eur, float gbp, float jpy, float aud, float cad, float chf) => c == "USD" ? usd : c == "EUR" ? eur : c == "GBP" ? gbp : c == "JPY" ? jpy : c == "AUD" ? aud : c == "CAD" ? cad : c == "CHF" ? chf : na
f_econ_country(string currency) => currency == "USD" ? "US" : currency == "EUR" ? "EU" : currency == "GBP" ? "GB" : currency == "JPY" ? "JP" : currency == "AUD" ? "AU" : currency == "CAD" ? "CA" : currency == "CHF" ? "CH" : currency == "NZD" ? "NZ" : "US"
f_market_matches(string affected) => affected == "" or str.contains(str.upper(affected), str.upper(syminfo.basecurrency)) or str.contains(str.upper(affected), str.upper(syminfo.currency)) or str.contains(str.upper(affected), str.upper(syminfo.ticker))
f_in_event(int eventTime) => eventTime > 0 and time_close >= eventTime - eventWarnMinutes * 60000 and time <= eventTime + eventCooldownMinutes * 60000
f_pre_event(int eventTime) => eventTime > 0 and time_close < eventTime and time_close >= eventTime - eventWarnMinutes * 60000
f_post_event(int eventTime) => eventTime > 0 and time_close >= eventTime and time_close <= eventTime + eventCooldownMinutes * 60000
f_context_tuple() => [close, close[contextRocLen] == 0 ? 0.0 : 100 * (close / close[contextRocLen] - 1), ta.ema(close, 20), ta.atr(14)]
f_fx() => ta.roc(close,fxStrengthLen)
f_radar_tuple() =>
    int n = closedRadar ? 1 : 0
    [close[n],ta.ema(close,20)[n],ta.ema(close,50)[n],ta.rsi(close,14)[n],volume[n],ta.sma(volume,20)[n],ta.atr(14)[n],ta.lowest(low,20)[n+1],ta.highest(high,20)[n+1],time_close[n]]
type MtfData
    float fast
    float slow
    float rsi
    float oldLow
    int oldLowTime
    float newLow
    int newLowTime
    float oldHigh
    int oldHighTime
    float newHigh
    int newHighTime
f_mtf_data(int strength) =>
    float pivotHigh = ta.pivothigh(high, strength, strength)
    float pivotLow = ta.pivotlow(low, strength, strength)
    MtfData.new(ta.ema(close, 20)[1], ta.ema(close, 50)[1], ta.rsi(close, 14)[1], ta.valuewhen(not na(pivotLow), pivotLow, 1)[1], ta.valuewhen(not na(pivotLow), time[strength], 1)[1], ta.valuewhen(not na(pivotLow), pivotLow, 0)[1], ta.valuewhen(not na(pivotLow), time[strength], 0)[1], ta.valuewhen(not na(pivotHigh), pivotHigh, 1)[1], ta.valuewhen(not na(pivotHigh), time[strength], 1)[1], ta.valuewhen(not na(pivotHigh), pivotHigh, 0)[1], ta.valuewhen(not na(pivotHigh), time[strength], 0)[1])
f_clear_mtf(array<line> lines, array<label> labels) =>
    if array.size(lines) > 0
        for i = 0 to array.size(lines) - 1
            line.delete(array.get(lines, i))
        array.clear(lines)
    if array.size(labels) > 0
        for i = 0 to array.size(labels) - 1
            label.delete(array.get(labels, i))
        array.clear(labels)
f_draw_mtf_channel(array<line> lines, array<label> labels, bool enabled, string tfName, int tfMillis, float oldLow, int oldLowTime, float newLow, int newLowTime, float oldHigh, int oldHighTime, float newHigh, int newHighTime) =>
    if enabled and tfMillis > 0
        bool ascending = not na(oldLow) and not na(newLow) and not na(oldLowTime) and not na(newLowTime) and newLowTime > oldLowTime and newLow > oldLow and (na(oldHigh) or na(newHigh) or newHigh > oldHigh)
        bool descending = not na(oldHigh) and not na(newHigh) and not na(oldHighTime) and not na(newHighTime) and newHighTime > oldHighTime and newHigh < oldHigh and (na(oldLow) or na(newLow) or newLow < oldLow)
        if ascending
            int projectedTime = newLowTime + tfMillis * trendProjectionBars
            float slope = (newLow - oldLow) / math.max(1, newLowTime - oldLowTime)
            float projectedLow = newLow + slope * (projectedTime - newLowTime)
            line mainLine = line.new(x1 = oldLowTime, y1 = oldLow, x2 = projectedTime, y2 = projectedLow, xloc = xloc.bar_time, extend = extend.none, color = color.new(C_BULL, 8), width = 2)
            array.push(lines, mainLine)
            if showHtfChannel and not na(oldHigh) and not na(newHigh) and newHigh > oldHigh and not na(newHighTime)
                float lowerAtHigh = oldLow + slope * (newHighTime - oldLowTime)
                float channelOffset = newHigh - lowerAtHigh
                line parallelLine = line.new(x1 = oldLowTime, y1 = oldLow + channelOffset, x2 = projectedTime, y2 = projectedLow + channelOffset, xloc = xloc.bar_time, extend = extend.none, color = color.new(C_BULL, 45), width = 1, style = line.style_dashed)
                array.push(lines, parallelLine)
            if showHtfLabels
                label tag = label.new(x = projectedTime, y = projectedLow, text = tfName + " ASC CHANNEL", xloc = xloc.bar_time, style = label.style_label_left, color = color.new(C_PANEL, 15), textcolor = C_BULL, size = size.tiny, tooltip = "Confirmed " + tfName + " rising support trendline. Dashed boundary is a parallel channel approximation.")
                array.push(labels, tag)
        else if descending
            int projectedTime = newHighTime + tfMillis * trendProjectionBars
            float slope = (newHigh - oldHigh) / math.max(1, newHighTime - oldHighTime)
            float projectedHigh = newHigh + slope * (projectedTime - newHighTime)
            line mainLine = line.new(x1 = oldHighTime, y1 = oldHigh, x2 = projectedTime, y2 = projectedHigh, xloc = xloc.bar_time, extend = extend.none, color = color.new(C_BEAR, 8), width = 2)
            array.push(lines, mainLine)
            if showHtfChannel and not na(oldLow) and not na(newLow) and newLow < oldLow and not na(newLowTime)
                float upperAtLow = oldHigh + slope * (newLowTime - oldHighTime)
                float channelOffset = newLow - upperAtLow
                line parallelLine = line.new(x1 = oldHighTime, y1 = oldHigh + channelOffset, x2 = projectedTime, y2 = projectedHigh + channelOffset, xloc = xloc.bar_time, extend = extend.none, color = color.new(C_BEAR, 45), width = 1, style = line.style_dashed)
                array.push(lines, parallelLine)
            if showHtfLabels
                label tag = label.new(x = projectedTime, y = projectedHigh, text = tfName + " DESC CHANNEL", xloc = xloc.bar_time, style = label.style_label_left, color = color.new(C_PANEL, 15), textcolor = C_BEAR, size = size.tiny, tooltip = "Confirmed " + tfName + " falling resistance trendline. Dashed boundary is a parallel channel approximation.")
                array.push(labels, tag)
int pivotEff = preset == "Scalping" ? 3 : preset == "Swing" ? 8 : preset == "Aggressive" ? 3 : preset == "Conservative" ? 8 : preset == "Custom" ? customPivot : 5
float minScoreEff = preset == "Aggressive" ? 55 : preset == "Conservative" ? 75 : preset == "Scalping" ? 60 : preset == "Swing" ? 70 : preset == "Custom" ? customMinScore : 65
string styleEff = preset == "Scalping" ? "Scalping" : preset == "Swing" ? "Swing" : styleInput
string detectedMarket = syminfo.type == "crypto" ? "Crypto" : syminfo.type == "forex" ? "Forex" : syminfo.type == "stock" ? "Stock" : syminfo.type == "index" ? "Index" : syminfo.type == "futures" ? "Futures" : "Generic"
string marketType = marketOverride == "Auto" ? detectedMarket : marketOverride
bool isCrypto = marketType == "Crypto"
bool isForex = marketType == "Forex"
bool isStock = marketType == "Stock"
// Session strings are interpreted in their own IANA zones. This prevents a New York
// time such as 08:00 from being accidentally treated as 08:00 London time.
bool useForexTemplate = sessionTemplate == "Forex Liquidity" or sessionTemplate == "Market Aware" and isForex
bool useCashTemplate = sessionTemplate == "US Cash" or sessionTemplate == "Market Aware" and isStock
bool useCryptoTemplate = sessionTemplate == "Crypto Liquidity" or sessionTemplate == "Market Aware" and not isForex and not isStock
string asiaSessionEff = sessionTemplate == "Custom" ? asiaSession : "0000-0800:1234567"
string londonSessionEff = sessionTemplate == "Custom" ? londonSession : "0800-1700:1234567"
string nySessionEff = sessionTemplate == "Custom" ? nySession : useCashTemplate ? "0930-1600:1234567" : useForexTemplate ? "0800-1700:1234567" : useCryptoTemplate ? "0800-1700:1234567" : nySession
bool signalsAllowed = displayMode != "Analysis Only"
bool compactMode = displayMode == "Compact" or displayMode == "Minimal"
bool showSignalPanel = displayMode != "Minimal" and displayMode != "Radar Focus" and displayMode != "Analysis Only"
bool showRadarEff = not presentation and not mobile and displayMode!="Management" and enableRadar and not (beginnerMode and displayMode == "Compact") and displayMode != "Minimal" and displayMode != "Signal Focus" and displayMode != "Analysis Only" and resourceProfile != "Chart Focus" and resourceProfile != "Macro Focus"
int radarLimit = resourceProfile == "Radar Focus" ? 10 : 6
bool fullMacro = resourceProfile == "Macro Focus"
bool balancedContext = resourceProfile == "Balanced"
string panelSizeEff = panelTextSize == "Large" ? size.large : panelTextSize == "Small" ? size.small : size.normal
float chartSeconds = timeframe.in_seconds()
bool trendTfEnabled = chartSeconds == timeframe.in_seconds("5") ? trendOn5m : chartSeconds == timeframe.in_seconds("15") ? trendOn15m : chartSeconds == timeframe.in_seconds("60") ? trendOn1h : chartSeconds == timeframe.in_seconds("240") ? trendOn4h : chartSeconds == timeframe.in_seconds("1D") ? trendOn1d : trendOnOther
bool showTrendlinesEff = showTrendlines and trendTfEnabled and displayMode != "Radar Focus"
float atr = ta.atr(atrLen)
float atrPct = close != 0 ? atr / close * 100 : na
float atrPctBase = ta.sma(atrPct, 100)
bool volExpansion = atrPct > atrPctBase * 1.25
bool volCompression = atrPct < atrPctBase * 0.72
bool excessiveVol = atrPct > atrPctBase * 2.0
float emaFast = ta.ema(close, emaFastLen)
float emaSlow = ta.ema(close, emaSlowLen)
float vwapValue = ta.vwap(hlc3)
bool volumeAvailable = not na(volume) and ta.sma(volume, volumeLen) > 0
float relativeVolume = volumeAvailable ? volume / ta.sma(volume, volumeLen) : na
bool abnormalVol = volumeAvailable and relativeVolume >= abnormalVolume
bool lowVolume = volumeAvailable and relativeVolume < 0.65
string volumeQuality = not volumeAvailable ? "Unavailable" : isForex ? "Tick volume · proxy" : "Exchange/feed volume"
float ph = ta.pivothigh(high, pivotEff, pivotEff)
float pl = ta.pivotlow(low, pivotEff, pivotEff)
var float lastHigh = na
var float prevHigh = na
var float lastLow = na
var float prevLow = na
var int lastHighBar = na
var int prevHighBar = na
var int lastLowBar = na
var int prevLowBar = na
var array<label> structureLabels = array.new<label>()
var array<float> srPrices = array.new<float>()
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
[weekLo,weekHi] = request.security(syminfo.tickerid,"1W",[ta.pivotlow(2,2)[1],ta.pivothigh(2,2)[1]],calc_bars_count=100,lookahead=barmerge.lookahead_on)
var array<box> bands = array.new<box>()
var array<float> widths = array.new_float()
var array<int> pending = array.new_int()
var array<float> strength = array.new_float()
var array<float> vz = array.new_float()
var array<string> origins = array.new_string()
var array<int> srFresh = array.new_int()
var array<int> srTouches = array.new<int>()
var array<int> srPivots = array.new_int()
var array<int> srRevision = array.new_int()
var array<int> srBorn = array.new_int()
var array<bool> srArmed = array.new_bool()
var array<bool> srIsSupport = array.new<bool>()
var array<line> srLines = array.new<line>()
var array<int> srBrokenBar = array.new<int>()
var array<label> srLabels = array.new<label>()
f_structure_label_size() =>
    structureLabelSize == "Compact" ? size.small : structureLabelSize == "Large" ? size.large : size.normal
f_add_structure(int x, float y, string txt, color clr, bool above) =>
    if showStructure and displayMode != "Radar Focus"
        label lb = label.new(x, y, txt, xloc = xloc.bar_index, style = above ? label.style_label_down : label.style_label_up, color = color.new(C_CANVAS, 100), textcolor = clr, size = f_structure_label_size())
        array.push(structureLabels, lb)
        if array.size(structureLabels) > maxStructureLabels
            label.delete(array.shift(structureLabels))
f_add_level(float price, bool support, int originBar, string src) =>
    float hw = math.max(syminfo.mintick*2,nz(atr,high-low)*0.18)
    bool merged = false
    if array.size(srPrices) > 0
        for i = 0 to array.size(srPrices) - 1
            if srIsSupport.get(i)==support and math.abs(srPrices.get(i)-price)<=atr*clusterAtr
                if not str.contains(origins.get(i),"|"+src+"|")
                    origins.set(i,origins.get(i)+src+"|")
                if bar_index-srFresh.get(i)<3
                    merged := true
                    break
                widths.set(i,math.max(hw,widths.get(i)))
                float combined = (array.get(srPrices, i) * srPivots.get(i) + price) / (srPivots.get(i) + 1)
                array.set(srPrices, i, combined)
                // A merged pivot does not count as an independent visit.
                srPivots.set(i,srPivots.get(i)+1)
                srRevision.set(i,time)
                srArmed.set(i,false)
                merged := true
                break
    if not merged
        srFresh.push(bar_index)
        widths.push(hw)
        bands.push(box.new(bar_index,price+hw,bar_index+1,price-hw,border_color=na,bgcolor=na))
        pending.push(0)
        strength.push(0)
        vz.push(nz(relativeVolume,0))
        origins.push("|"+src+"|")
        array.push(srPrices, price)
        array.push(srTouches, 1)
        srPivots.push(1)
        srRevision.push(time)
        srBorn.push(time)
        srArmed.push(false)
        array.push(srIsSupport, support)
        line ln = line.new(math.max(originBar, bar_index - levelLookback), price, bar_index + 1, price, extend = extend.right, color = color.new(support ? C_BULL : C_BEAR, 38), width = 1)
        array.push(srLines, ln)
        array.push(srBrokenBar, na)
        label tag = label.new(bar_index + 1, price, "", style = label.style_label_left, color = color.new(C_PANEL, 100), textcolor = color.new(C_TEXT, 100), size = size.small)
        array.push(srLabels, tag)
        if array.size(srPrices) > maxLevels
            srFresh.shift()
            widths.shift()
            strength.shift()
            vz.shift()
            pending.shift()
            origins.shift()
            box.delete(bands.shift())
            array.shift(srPrices)
            array.shift(srTouches)
            srPivots.shift()
            srRevision.shift()
            srBorn.shift()
            srArmed.shift()
            array.shift(srIsSupport)
            array.shift(srBrokenBar)
            line.delete(array.shift(srLines))
            label.delete(array.shift(srLabels))
f_nearest_level(bool wantSupport) =>
    float best = na
    if array.size(srPrices) > 0
        for i = 0 to array.size(srPrices) - 1
            float candidate = array.get(srPrices, i)
            bool roleMatches = pending.get(i)==0 and array.get(srIsSupport, i) == wantSupport
            bool priceSideMatches = wantSupport ? candidate <= close : candidate >= close
            if roleMatches and priceSideMatches and (na(best) or math.abs(close - candidate) < math.abs(close - best))
                best := candidate
    best
f_level_touch_count(float level) =>
    int count = 0
    if not na(level) and array.size(srPrices) > 0
        for i = 0 to array.size(srPrices) - 1
            if array.get(srPrices, i) == level
                count := array.get(srTouches, i)
    count
if srFresh.size()>0
    for j=srFresh.size()-1 to 0
        if bar_index-srFresh.get(j)>levelLookback
            srFresh.remove(j)
            widths.remove(j)
            strength.remove(j)
            vz.remove(j)
            pending.remove(j)
            origins.remove(j)
            box.delete(bands.remove(j))
            srPrices.remove(j)
            srTouches.remove(j)
            srPivots.remove(j)
            srRevision.remove(j)
            srBorn.remove(j)
            srArmed.remove(j)
            srIsSupport.remove(j)
            srBrokenBar.remove(j)
            line.delete(srLines.remove(j))
            label.delete(srLabels.remove(j))
if not na(ph) and barstate.isconfirmed
    prevHigh := lastHigh
    prevHighBar := lastHighBar
    lastHigh := ph
    lastHighBar := bar_index - pivotEff
    f_add_structure(lastHighBar, ph, na(prevHigh) ? "SH" : ph > prevHigh ? "HH" : "LH", ph > nz(prevHigh, ph) ? C_BULL : C_BEAR, true)
    f_add_level(ph, false, lastHighBar,timeframe.period)
if not na(pl) and barstate.isconfirmed
    prevLow := lastLow
    prevLowBar := lastLowBar
    lastLow := pl
    lastLowBar := bar_index - pivotEff
    f_add_structure(lastLowBar, pl, na(prevLow) ? "SL" : pl > prevLow ? "HL" : "LL", pl > nz(prevLow, pl) ? C_BULL : C_BEAR, false)
    f_add_level(pl, true, lastLowBar,timeframe.period)
f_seed(MtfData m,string tf) =>
    float zl=m.newLow
    float zh=m.newHigh
    if barstate.isconfirmed and timeframe.in_seconds(tf)>chartSeconds
        if not na(zl) and (na(zl[1]) or zl!=zl[1])
            f_add_level(zl,true,bar_index,tf)
        if not na(zh) and (na(zh[1]) or zh!=zh[1])
            f_add_level(zh,false,bar_index,tf)
f_seed(m1,tf1)
f_seed(m2,tf2)
f_seed(m3,tf3)
f_seed(m4,tf4)
f_seed(m5,tf5)
if timeframe.change("1W") and chartSeconds<604800
    if not na(weekLo)
        f_add_level(weekLo,true,bar_index,"1W")
    if not na(weekHi)
        f_add_level(weekHi,false,bar_index,"1W")
if array.size(srPrices) > 0
    for i = 0 to array.size(srPrices) - 1
        float lp = array.get(srPrices, i)
        int touches = array.get(srTouches, i)
        bool wasSupport = array.get(srIsSupport, i)
        float w=widths.get(i)
        int side=wasSupport ? 1 : -1
        float delta=side*(close-lp)
        int age=bar_index-srFresh.get(i)
        if barstate.isconfirmed
            if pending.get(i)==0 and not na(atr) and atr>0
                bool visited = low<=lp+w and high>=lp-w
                if srArmed.get(i) and visited
                    srTouches.set(i,srTouches.get(i)+1)
                    srArmed.set(i,false)
                else if side*((wasSupport ? low : high)-lp)>w+atr*0.5
                    srArmed.set(i,true)
            if pending.get(i)==0 and delta < -w-atr*breakoutAtr
                pending.set(i,bar_index+1)
            else if pending.get(i)>0
                if delta>w
                    pending.set(i,0)
                else if high>=lp-w and low<=lp+w and delta < -w
                    srIsSupport.set(i,not wasSupport)
                    srBrokenBar.set(i,bar_index)
                    strength.set(i,0)
                    srPivots.set(i,1)
                    srRevision.set(i,time)
                    age:=0
                    pending.set(i,0)
                    srTouches.set(i,1)
                    srArmed.set(i,false)
                    srFresh.set(i,bar_index)
                    vz.set(i,nz(relativeVolume,0))
            if wasSupport==srIsSupport.get(i) and age<6 and not na(atr) and atr>0
                strength.set(i,math.max(strength.get(i),math.min(20,delta/atr*10)))
        if barstate.islast
            string os=origins.get(i)
            float tfWeight=str.contains(os,"|1W|") ? 25 : str.contains(os,"|1D|") ? 22 : str.contains(os,"|240|") ? 18 : str.contains(os,"|60|") ? 12 : 6
            float rankZ=tfWeight+strength.get(i)+math.max(0,math.min(15,srTouches.get(i)*5)-math.max(0,srTouches.get(i)-3)*3)+math.min(15,vz.get(i)*7.5)+math.min(15,(str.length(os)-str.length(str.replace_all(os,"|",""))-2)*7.5)+math.max(0,10.0-10.0*age/levelLookback)
            int brokenAt = array.get(srBrokenBar, i)
            bool recentlyBroken = not na(brokenAt) and bar_index - brokenAt <= 15
            line ln = array.get(srLines, i)
            line.set_y1(ln, lp)
            line.set_y2(ln, lp)
            line.set_x2(ln, bar_index + 1)
            line.set_style(ln, recentlyBroken ? line.style_dotted : touches >= 2 ? line.style_dashed : line.style_solid)
            line.set_width(ln, touches >= 3 ? 2 : 1)
            bool isSupport = array.get(srIsSupport, i)
            color levelColor = pending.get(i)>0 ? C_WARN : isSupport ? C_BULL : C_BEAR
            bool visible = showLevels and displayMode!="Radar Focus" and (learn or math.abs(close-lp)<atr*(mobile ? 6 : 8))
            line.set_color(ln, color.new(levelColor, not visible ? 100 : recentlyBroken ? 65 : touches >= 2 ? 45 : 25))
            box band=bands.get(i)
            box.set_right(band,bar_index+5)
            box.set_top(band,lp+w)
            box.set_bottom(band,lp-w)
            box.set_bgcolor(band,visible ? color.new(levelColor,rankZ>=60 ? 72 : 86) : na)
            label tag = array.get(srLabels, i)
            bool showTag = visible and levelLabelMode != "Off"
            string levelState = recentlyBroken ? "Broken" : touches >= 2 ? "Tested" : "Fresh"
            string levelTagText = (pending.get(i)>0 ? "RETEST" : isSupport ? "S" : "R")+" "+str.tostring(rankZ,"#")+"/100"+(levelLabelMode=="Detailed" ? " "+os+" "+levelState : "")
            int offsetX = 1
            if i>0 and showTag
                for j=0 to i-1
                    if math.abs(srPrices.get(j)-lp)<atr*0.4
                        offsetX += 14
            label.set_style(tag,label.style_label_right)
            label.set_size(tag,size.small)
            label.set_x(tag,math.max(0,math.max(bar_index-52,math.min(bar_index-15,box.get_left(band)))-offsetX))
            label.set_y(tag, lp)
            label.set_text(tag, showTag ? levelTagText+" · "+f_fmt(lp) : "")
            label.set_color(tag, color.new(C_PANEL, showTag ? 1 : 100))
            label.set_textcolor(tag, color.new(levelColor, showTag ? 0 : 100))
bool bullStructure = not na(lastHigh) and not na(prevHigh) and not na(lastLow) and not na(prevLow) and lastHigh > prevHigh and lastLow > prevLow
bool bearStructure = not na(lastHigh) and not na(prevHigh) and not na(lastLow) and not na(prevLow) and lastHigh < prevHigh and lastLow < prevLow
bool bosUp = not na(lastHigh) and close > lastHigh + atr * breakoutAtr and close[1] <= lastHigh + atr * breakoutAtr
bool bosDown = not na(lastLow) and close < lastLow - atr * breakoutAtr and close[1] >= lastLow - atr * breakoutAtr
bool chochUp = bearStructure[1] and bosUp
bool chochDown = bullStructure[1] and bosDown
bool sweepHigh = not na(lastHigh) and high > lastHigh and close < lastHigh
bool sweepLow = not na(lastLow) and low < lastLow and close > lastLow
bool failedBreakUp = high > nz(lastHigh, high) and close < nz(lastHigh, close)
bool failedBreakDown = low < nz(lastLow, low) and close > nz(lastLow, close)
int sinceUp = ta.barssince(bosUp)
int sinceDown = ta.barssince(bosDown)
float breakHi=ta.valuewhen(bosUp,lastHigh,0)
float breakLo=ta.valuewhen(bosDown,lastLow,0)
bool retestUp = sinceUp > 0 and sinceUp <= 12 and low <= breakHi+atr*0.2 and close>breakHi and close>open
bool retestDown = sinceDown > 0 and sinceDown <= 12 and high >= breakLo-atr*0.2 and close<breakLo and close<open
int structureDir = bullStructure ? 1 : bearStructure ? -1 : emaFast > emaSlow and math.abs(emaFast - emaSlow) > atr * 0.25 ? 1 : emaFast < emaSlow and math.abs(emaFast - emaSlow) > atr * 0.25 ? -1 : 0
if (bosUp or bosDown or chochUp or chochDown) and showStructure
    f_add_structure(bar_index, bosUp or chochUp ? low : high, chochUp or chochDown ? "CHoCH" : "BOS", chochUp or chochDown ? C_CRYPTO : C_INFO, not (bosUp or chochUp))
var int lastSweepLabelBar = na
bool sweepLabelAllowed = na(lastSweepLabelBar) or bar_index - lastSweepLabelBar >= math.max(pivotEff, 5)
if (sweepHigh or sweepLow) and showStructure and sweepLabelAllowed
    f_add_structure(bar_index, sweepHigh ? high : low, "LIQ SWEEP", C_WARN, sweepHigh)
    lastSweepLabelBar := bar_index
var line upTrend = na
var line downTrend = na
var line channelLine = na
if showTrendlinesEff and not na(pl) and not na(prevLowBar) and lastLowBar > prevLowBar
    line.delete(upTrend)
    upTrend := na
    if lastLow > prevLow
        float upSlope = (lastLow - prevLow) / (lastLowBar - prevLowBar)
        upTrend := line.new(prevLowBar, prevLow, lastLowBar + trendProjectionBars, lastLow + upSlope * trendProjectionBars, extend = extend.none, color = color.new(C_BULL, 20), width = 2)
    if showChannel and not na(prevHigh)
        line.delete(channelLine)
        channelLine := na
        if lastLow > prevLow
            float channelSlope = (lastLow - prevLow) / (lastLowBar - prevLowBar)
            channelLine := line.new(prevLowBar, prevHigh, lastLowBar + trendProjectionBars, prevHigh + channelSlope * (lastLowBar + trendProjectionBars - prevLowBar), extend = extend.none, color = color.new(C_BULL, 60), style = line.style_dashed)
if showTrendlinesEff and not na(ph) and not na(prevHighBar) and lastHighBar > prevHighBar
    line.delete(downTrend)
    downTrend := na
    if lastHigh < prevHigh
        float downSlope = (lastHigh - prevHigh) / (lastHighBar - prevHighBar)
        downTrend := line.new(prevHighBar, prevHigh, lastHighBar + trendProjectionBars, lastHigh + downSlope * trendProjectionBars, extend = extend.none, color = color.new(C_BEAR, 20), width = 2)
    if showChannel and not na(prevLow)
        line.delete(channelLine)
        channelLine := na
        if lastHigh < prevHigh
            float channelSlope = (lastHigh - prevHigh) / (lastHighBar - prevHighBar)
            channelLine := line.new(prevHighBar, prevLow, lastHighBar + trendProjectionBars, prevLow + channelSlope * (lastHighBar + trendProjectionBars - prevHighBar), extend = extend.none, color = color.new(C_BEAR, 60), style = line.style_dashed)
float upTrendNow = not na(upTrend) and bar_index <= line.get_x2(upTrend) ? line.get_price(upTrend, bar_index) : na
float downTrendNow = not na(downTrend) and bar_index <= line.get_x2(downTrend) ? line.get_price(downTrend, bar_index) : na
upTrendNow := lastLow>prevLow and bar_index-lastLowBar<=trendProjectionBars ? lastLow+(lastLow-prevLow)*(bar_index-lastLowBar)/(lastLowBar-prevLowBar) : na
downTrendNow := lastHigh<prevHigh and bar_index-lastHighBar<=trendProjectionBars ? lastHigh+(lastHigh-prevHigh)*(bar_index-lastHighBar)/(lastHighBar-prevHighBar) : na
bool trendBreakDown = not na(upTrendNow) and close < upTrendNow and close[1] >= nz(upTrendNow[1], upTrendNow)
bool trendBreakUp = not na(downTrendNow) and close > downTrendNow and close[1] <= nz(downTrendNow[1], downTrendNow)
bool asiaActive = not na(time(timeframe.period, asiaSessionEff, asiaZone))
bool londonActive = not na(time(timeframe.period, londonSessionEff, londonZone))
bool nyActive = not na(time(timeframe.period, nySessionEff, nyZone))
bool overlapActive = londonActive and nyActive
string activeSession = overlapActive ? "LON/NY" : nyActive ? "New York" : londonActive ? "London" : asiaActive ? "Asia" : "Transition"
var float asiaHigh = na
var float asiaLow = na
var float prevAsiaHigh = na
var float prevAsiaLow = na
bool asiaStart = asiaActive and not asiaActive[1]
bool asiaEnd = not asiaActive and asiaActive[1]
if asiaStart
    asiaHigh := high
    asiaLow := low
if asiaActive
    asiaHigh := math.max(nz(asiaHigh, high), high)
    asiaLow := math.min(nz(asiaLow, low), low)
if asiaEnd
    prevAsiaHigh := asiaHigh
    prevAsiaLow := asiaLow
var float londonHigh = na
var float londonLow = na
var float prevLondonHigh = na
var float prevLondonLow = na
bool londonStart = londonActive and not londonActive[1]
bool londonEnd = not londonActive and londonActive[1]
if londonStart
    londonHigh := high
    londonLow := low
if londonActive
    londonHigh := math.max(nz(londonHigh, high), high)
    londonLow := math.min(nz(londonLow, low), low)
if londonEnd
    prevLondonHigh := londonHigh
    prevLondonLow := londonLow
var float nyHigh = na
var float nyLow = na
var float prevNyHigh = na
var float prevNyLow = na
bool nyStart = nyActive and not nyActive[1]
bool nyEnd = not nyActive and nyActive[1]
if nyStart
    nyHigh := high
    nyLow := low
if nyActive
    nyHigh := math.max(nz(nyHigh, high), high)
    nyLow := math.min(nz(nyLow, low), low)
if nyEnd
    prevNyHigh := nyHigh
    prevNyLow := nyLow
bool londonAsiaBreakUp = londonActive and not na(prevAsiaHigh) and close > prevAsiaHigh and close[1] <= prevAsiaHigh
bool londonAsiaBreakDown = londonActive and not na(prevAsiaLow) and close < prevAsiaLow and close[1] >= prevAsiaLow
bool nyLondonBreakUp = nyActive and not na(prevLondonHigh) and close > prevLondonHigh and close[1] <= prevLondonHigh
bool nyLondonBreakDown = nyActive and not na(prevLondonLow) and close < prevLondonLow and close[1] >= prevLondonLow
bool lowLiquidity = not asiaActive and not londonActive and not nyActive
string marketStatus = isCrypto ? "24/7 · " + activeSession : isForex ? (lowLiquidity ? "24x5 · LOW LIQUIDITY" : "24x5 · " + activeSession) : session.ismarket ? "REGULAR OPEN" : "OUTSIDE REGULAR"
string marketStatusTip = "London/Europe and New York use IANA time zones, so daylight-saving changes are handled by TradingView. For exchange-traded symbols, REGULAR OPEN follows the chart symbol's exchange session. Pine has no general future holiday-calendar feed; on a holiday no new chart bars exist. Use Manual Event Slots for known closures or exceptional events."
color sessionShade = overlapActive and showOverlapBg ? color.new(C_CRYPTO, 94) : londonActive and showLondonBg ? color.new(C_INFO, 96) : nyActive and showNyBg ? color.new(C_WARN, 97) : asiaActive and showAsiaBg ? color.new(C_CRYPTO, 97) : na
bgcolor(showSessions and showSessionBg ? sessionShade : na, title = "Session shading")
plot(showPrevSession ? prevAsiaHigh : na, "Previous Asia High", color.new(C_CRYPTO, 55), 1, plot.style_linebr, display = display.pane)
plot(showPrevSession ? prevAsiaLow : na, "Previous Asia Low", color.new(C_CRYPTO, 55), 1, plot.style_linebr, display = display.pane)
plot(showPrevSession ? prevLondonHigh : na, "Previous London High", color.new(C_INFO, 62), 1, plot.style_linebr, display = display.pane)
plot(showPrevSession ? prevLondonLow : na, "Previous London Low", color.new(C_INFO, 62), 1, plot.style_linebr, display = display.pane)
plot(showPrevSession ? prevNyHigh : na, "Previous New York High", color.new(C_WARN, 62), 1, plot.style_linebr, display = display.pane)
plot(showPrevSession ? prevNyLow : na, "Previous New York Low", color.new(C_WARN, 62), 1, plot.style_linebr, display = display.pane)
float body = math.max(math.abs(close - open), syminfo.mintick)
float upperWick = high - math.max(open, close)
float lowerWick = math.min(open, close) - low
float candleRange = math.max(high - low, syminfo.mintick)
bool bullEngulf = close > open and close >= open[1] and open <= close[1] and close[1] < open[1] and close[1] < emaFast[1]
bool bearEngulf = close < open and close <= open[1] and open >= close[1] and close[1] > open[1] and close[1] > emaFast[1]
bool bullReject = lowerWick >= body * rejectionWick and close > open
bool bearReject = upperWick >= body * rejectionWick and close < open
bool insideBar = high < high[1] and low > low[1]
bool expansionCandle = high - low > atr * 1.4
float nearestSupport = f_nearest_level(true)
float nearestResistance = f_nearest_level(false)
int nearestSupportTouches = f_level_touch_count(nearestSupport)
int nearestResistanceTouches = f_level_touch_count(nearestResistance)
bool nearSupport = not na(nearestSupport) and math.abs(close - nearestSupport) <= atr * 0.65
bool nearResistance = not na(nearestResistance) and math.abs(close - nearestResistance) <= atr * 0.65
bool smallMiddleCandle = body[1] <= math.max(high[1] - low[1], syminfo.mintick) * 0.35
bool morningStar = enableMultiCandlePatterns and close[2] < open[2] and body[2] >= atr[2] * 0.35 and smallMiddleCandle and close > open and close >= (open[2] + close[2]) * 0.5
bool eveningStar = enableMultiCandlePatterns and close[2] > open[2] and body[2] >= atr[2] * 0.35 and smallMiddleCandle and close < open and close <= (open[2] + close[2]) * 0.5
bool threeSoldiers = enableMultiCandlePatterns and close > open and close[1] > open[1] and close[2] > open[2] and close > close[1] and close[1] > close[2] and body >= atr * 0.25 and body[1] >= atr[1] * 0.25 and body[2] >= atr[2] * 0.25
bool threeCrows = enableMultiCandlePatterns and close < open and close[1] < open[1] and close[2] < open[2] and close < close[1] and close[1] < close[2] and body >= atr * 0.25 and body[1] >= atr[1] * 0.25 and body[2] >= atr[2] * 0.25
bool insideBreakUp = insideBar[1] and expansionCandle and close > high[1]
bool insideBreakDown = insideBar[1] and expansionCandle and close < low[1]
bool indecisionPattern = body <= candleRange * 0.1 and (nearSupport or nearResistance or sweepHigh or sweepLow)
bool bullCandleRaw = bullEngulf or bullReject or morningStar or threeSoldiers or insideBreakUp
bool bearCandleRaw = bearEngulf or bearReject or eveningStar or threeCrows or insideBreakDown
// Reversal patterns require location. A live London/New York session alone is not location.
bool bullCandleAligned = bullCandleRaw and (nearSupport or sweepLow or retestUp)
bool bearCandleAligned = bearCandleRaw and (nearResistance or sweepHigh or retestDown)
string bullPatternName = morningStar ? "Morning Star" : threeSoldiers ? "Three Soldiers" : bullEngulf ? "Bullish Engulfing" : bullReject ? "Hammer / Rejection" : insideBreakUp ? "Inside-Bar Breakout" : "Bullish Candle"
string bearPatternName = eveningStar ? "Evening Star" : threeCrows ? "Three Crows" : bearEngulf ? "Bearish Engulfing" : bearReject ? "Shooting Star / Rejection" : insideBreakDown ? "Inside-Bar Breakdown" : "Bearish Candle"
bool bullTrigger = enablePatterns and (retestUp or londonAsiaBreakUp or nyLondonBreakUp or trendBreakUp or bullCandleAligned)
bool bearTrigger = enablePatterns and (retestDown or londonAsiaBreakDown or nyLondonBreakDown or trendBreakDown or bearCandleAligned)
var array<label> patternLabels = array.new<label>()
if showPatternLabels and barstate.isconfirmed and (bullCandleAligned or bearCandleAligned)
    bool bullishPattern = bullCandleAligned and not bearCandleAligned
    string patternText = bullishPattern ? "▲ " + bullPatternName : "▼ " + bearPatternName
    label patternLabel = label.new(bar_index, bullishPattern ? low : high, patternText, xloc = xloc.bar_index, style = bullishPattern ? label.style_label_up : label.style_label_down, color = color.new(C_PANEL, 18), textcolor = bullishPattern ? C_BULL : C_BEAR, size = size.tiny, tooltip = "Confirmed, context-aligned candle pattern. It contributes to the Price Action score family but does not predict the next move with certainty.")
    array.push(patternLabels, patternLabel)
    if array.size(patternLabels) > 12
        label.delete(array.shift(patternLabels))
