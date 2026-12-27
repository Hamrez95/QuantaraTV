f_radar_score(string symbol) =>
    [rc, rf, rs, rr, rv, rva, ra,rl,rh,rt] = request.security(symbol, radarTf, f_radar_tuple(), lookahead=closedRadar ? barmerge.lookahead_on : barmerge.lookahead_off, ignore_invalid_symbol = true, calc_bars_count = requestBars)
    float second = na
    if timeframe.in_seconds(radarHigher)>timeframe.in_seconds(radarTf) and timeframe.in_seconds(radarTf)>=chartSeconds
        second := request.security(symbol,radarHigher,ta.ema(close,20)[1]-ta.ema(close,50)[1],lookahead=barmerge.lookahead_on,ignore_invalid_symbol=true,calc_bars_count=requestBars)
    int rd = na(rc) ? 0 : rf > rs and rr > 52 ? 1 : rf < rs and rr < 48 ? -1 : 0
    float rvol = not na(rv) and rva > 0 ? rv / rva : na
    bool stale = na(rt) or timeframe.in_seconds(radarTf)<chartSeconds or time_close-rt>timeframe.in_seconds(radarTf)*3000
    float riskR = rd>0 ? rc-rl+ra*0.2 : rh-rc+ra*0.2
    float retR = rd>0 ? rh-rc : rc-rl
    float radarRR = riskR>0 and retR>0 ? retR/riskR : na
    string kind = rd==0 ? "Range" : retR<=0 ? "Break" : riskR<=ra ? "Pullback" : "Trend"
    float score = stale or na(rs) or na(rr) or na(ra) ? na : f_clamp(25+math.abs(rr-50)*0.8+(not na(rvol) and rvol>1.2 ? 10 : 0)+(rd!=0 ? 15 : 0)+(radarRR>=minRR ? 20 : 0)+(riskR<=ra*maxStopAtr ? 10 : 0),0,100)
    kind += na(second) ? " HTF?" : second*rd>0 ? " HTF+" : " HTF−"
    if second*rd<0
        score := math.max(0,score-10)
    [score,na(score) ? 0 : rd,rvol,radarRR,kind,rc,rt]
string universe = input.string("Custom","Basket",options=["Custom","Crypto","FX + Metals"],group=G18)
var array<string> kinds = array.new_string(10,"")
var array<float> ratios = array.new_float(10,na)
var array<float> changes = array.new_float(10,na)
var array<int> sinceFlip = array.new_int(10,0)
string radarNotice = ""
int breadth = 0
int validSymbols = 0
var array<string> radarSymbols = universe=="FX + Metals" ? array.from("OANDA:EURUSD","OANDA:GBPUSD","OANDA:USDJPY","OANDA:AUDUSD","OANDA:XAUUSD","OANDA:XAGUSD","OANDA:USDCHF","OANDA:USDCAD","OANDA:NZDUSD","OANDA:EURJPY") : universe=="Crypto" ? array.from("BINANCE:BTCUSDT","BINANCE:ETHUSDT","BINANCE:SOLUSDT","BINANCE:BNBUSDT","BINANCE:XRPUSDT","BINANCE:ADAUSDT","BINANCE:DOGEUSDT","BINANCE:LINKUSDT","BINANCE:AVAXUSDT","BINANCE:DOTUSDT") : array.from(r1, r2, r3, r4, r5, r6, r7, r8, r9, r10)
var array<float> radarScores = array.new_float(10, na)
var array<int> radarDirs = array.new_int(10, 0)
var array<float> radarVols = array.new_float(10, na)
var array<int> radarPrevDirs = array.new_int(10, 0)
var array<bool> radarChanged = array.new_bool(10, false)
var array<int> radarOrder = array.new_int()
var bool radarReadyForChanges = false
var array<float> buffers = array.new_float(240,na)
var array<int> stamps = array.new_int(10,0)
var array<float> quotes = array.new_float(10,na)
var array<bool> duplicate = array.new_bool(10,false)
f_peer(int u,int v) =>
    float x = 0.0
    float y = 0.0
    float xx = 0.0
    float yy = 0.0
    float xy = 0.0
    for j=0 to 23
        float ax = buffers.get(u*24+j)
        float peerY = buffers.get(v*24+j)
        x += ax
        y += peerY
        xx += ax*ax
        yy += peerY*peerY
        xy += ax*peerY
    float den = math.sqrt(math.max(0,(24*xx-x*x)*(24*yy-y*y)))
    den>0 ? (24*xy-x*y)/den : na
if showRadarEff
    for i = 0 to radarLimit - 1
        [rs_, rd_, rv_, rc_, ra_,lastPx,lastStamp] = f_radar_score(array.get(radarSymbols, i))
        duplicate.set(i,false)
        if groupPeers and not na(rs_) and lastStamp!=stamps.get(i)
            for k=23 to 1
                buffers.set(i*24+k,buffers.get(i*24+k-1))
            buffers.set(i*24,lastPx/quotes.get(i)-1)
            quotes.set(i,lastPx)
            stamps.set(i,lastStamp)
        int priorDirection = array.get(radarPrevDirs, i)
        float prevScore = radarScores.get(i)
        changes.set(i,rs_-prevScore)
        ratios.set(i,rc_)
        kinds.set(i,ra_)
        if not na(rs_)
            validSymbols += 1
            breadth += rd_
            if rd_!=priorDirection or na(prevScore)
                sinceFlip.set(i,bar_index)

        array.set(radarScores, i, rs_)
        array.set(radarDirs, i, rd_)
        array.set(radarVols, i, rv_)
        array.set(radarChanged, i, radarReadyForChanges and not na(rs_) and rd_ != priorDirection)
        if not na(rs_)
            array.set(radarPrevDirs, i, rd_)
    array.clear(radarOrder)
    for i = 0 to radarLimit - 1
        if (radarSide=="Both" or radarDirs.get(i)==(radarSide=="Long" ? 1 : -1)) and (radarFloor==0 or radarScores.get(i)>=radarFloor)
            radarOrder.push(i)
    if barstate.islast and radarOrder.size()>1
        for i = 0 to radarOrder.size() - 2
            for j = i + 1 to radarOrder.size() - 1
                int leftIndex = array.get(radarOrder, i)
                int rightIndex = array.get(radarOrder, j)
                float leftScore = nz(array.get(radarScores, leftIndex), -1)
                float rightScore = nz(array.get(radarScores, rightIndex), -1)
                if rightScore > leftScore
                    array.set(radarOrder, i, rightIndex)
                    array.set(radarOrder, j, leftIndex)
    if barstate.islast and radarOrder.size()>0
        for [pos,id] in radarOrder
            int side = radarDirs.get(id)
            float strength = radarScores.get(id)
            if groupPeers and pos>0 and side!=0 and strength>=minScoreEff
                for earlier=0 to pos-1
                    int best = radarOrder.get(earlier)
                    if stamps.get(id)==stamps.get(best) and not duplicate.get(best) and f_peer(id,best)*side*radarDirs.get(best)>=corrLimit
                        duplicate.set(id,true)
                        break
            if radarReadyForChanges and side!=0 and not duplicate.get(id) and strength>=minScoreEff and (radarChanged.get(id) or strength-changes.get(id)<minScoreEff)
                radarNotice += radarSymbols.get(id)+" "
if barstate.islastconfirmedhistory
    radarReadyForChanges := true
