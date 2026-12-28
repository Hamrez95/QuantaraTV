// Manual position preview. Linear instruments only, quote currency costs.
manualEnabled = input.bool(false, "Enable manual position preview", group="Position preview")
manualSide = input.string("Long", "Side", options=["Long","Short"], group="Position preview")
manualQty = input.float(1, "Current quantity", minval=0, group="Position preview")
manualEntry = input.float(0, "Average entry", minval=0, group="Position preview")
manualAddQty = input.float(0, "Proposed quantity", minval=0, group="Position preview")
manualSymbol = input.string("", "Symbol including exchange",group="Position preview")
manualTime = input.time(0,"Snapshot time",group="Position preview")
manualMode = input.string("Off","Linear exposure",options=["Off","Spot","Isolated"],group="Position preview")
manualStop = input.float(0,"Existing protective stop",minval=0,group="Position preview")
manualCosts = input.float(0,"Total fees + funding (quote)",minval=0,group="Position preview")
manualRisk = input.float(0,"Max giveback (quote)",minval=0,group="Position preview")
manualEquity = input.float(0,"Current equity (quote)",minval=0,group="Position preview")
manualCap = input.float(1,"Max effective leverage",minval=0,group="Position preview")
manualGap = input.float(0,"Stress distance in price units",minval=0,group="Position preview")
manualLiq = input.float(0,"Projected liquidation after add",minval=0,group="Position preview")
manualLot = input.float(0,"Quantity step",minval=0,group="Position preview")
int md = manualSide=="Long" ? 1 : -1
bool spotMode = manualMode=="Spot"
float currentLevel = md>0 ? nearestSupport : nearestResistance
int zoneIndex = srPrices.indexof(currentLevel)
int zoneStamp = zoneIndex<0 ? 0 : srRevision.get(zoneIndex)
int zoneBirth = zoneIndex<0 ? 0 : srBorn.get(zoneIndex)
float innerEdge = f_edge(currentLevel,md)
float outerEdge = f_edge(currentLevel,-md)
float obstacle = f_edge(md>0 ? nearestResistance : nearestSupport,-md)
var int watchBar = na
var int usedZone = 0
var int usedBirth = 0
var float frozenStop = na
var float frozenEdge = na
bool snapshotOK = manualEnabled and manualSymbol==syminfo.tickerid and manualTime>0 and time>=manualTime and time_close-manualTime<=86400000 and manualQty>0 and manualEntry>0 and manualStop>0 and manualAddQty>0 and manualRisk>0 and manualEquity>0 and manualGap>0 and manualLot>0 and syminfo.pointvalue==1 and (spotMode ? md>0 : manualMode=="Isolated" and manualLiq>0)
bool touchedBand = not na(currentLevel) and low<=math.max(innerEdge,outerEdge) and high>=math.min(innerEdge,outerEdge)
float worstBar = md>0 ? low : high
var bool invalidSnapshot = false
if snapshotOK and md*(worstBar-manualStop)<=0
    invalidSnapshot:=true
bool sameZone = zoneStamp==usedZone and zoneBirth==usedBirth
if barstate.isconfirmed
    if not snapshotOK or invalidSnapshot or not sameZone or eventBlackout or bar_index-watchBar>8 or md*(worstBar-frozenStop)<=0
        watchBar:=na
    if snapshotOK and not invalidSnapshot and not sameZone and not eventBlackout and md*structureDir>0 and not na(noise) and md*(innerEdge-manualEntry)>0 and md*(worstBar-innerEdge)>atr*0.5
        watchBar:=bar_index
        usedZone:=zoneStamp
        usedBirth:=zoneBirth
        frozenStop:=md*math.floor(md*(outerEdge-md*noise)/syminfo.mintick)*syminfo.mintick
        frozenEdge:=innerEdge
float manualTotal = manualQty+manualAddQty
float manualAvg = manualTotal>0 ? (manualQty*manualEntry+manualAddQty*close)/manualTotal : na
float manualBE = manualTotal>0 ? md*math.ceil((md*manualAvg+manualCosts/manualTotal)/syminfo.mintick)*syminfo.mintick : na
float stressed = frozenStop-md*manualGap
float giveback = md*(close-stressed)*manualTotal+manualCosts
float capQty = close>0 ? manualEquity*(spotMode ? math.min(1,manualCap) : manualCap)/close : 0
bool lotOK = manualLot>0 and math.abs(math.round(manualAddQty/manualLot)*manualLot-manualAddQty)<manualLot*0.000001 and math.abs(math.round(manualQty/manualLot)*manualLot-manualQty)<manualLot*0.000001
string blockAdd = not snapshotOK ? "Check snapshot" : not chart.is_standard ? "Use OHLC" : invalidSnapshot ? "Stop breached" : eventBlackout ? "Event" : na(watchBar) ? "No fresh zone" : not lotOK ? "Lot step" : manualTotal>capQty ? "Exposure" : not spotMode and md*(stressed-manualLiq)<=manualGap ? "Liquidation" : stressed<=0 or md*(frozenStop-manualStop)<0 or md*(stressed-manualBE)<0 or md*(close-frozenStop)<=0 ? "Stop conflict" : giveback>manualRisk ? "Giveback" : na(obstacle) or na(tentativeCost) or na(stressed) or md*(obstacle-close)-tentativeCost<minRR*(md*(close-stressed)+tentativeCost) ? "Target room" : md*structureDir<=0 or md*(close-frozenEdge)>atr*0.5 ? "Trend / distance" : ""
bool firstVisit = barstate.isconfirmed and not na(watchBar) and bar_index>watchBar and touchedBand
bool addRetestConfirmed = firstVisit and blockAdd=="" and md*(close-frozenEdge)>0 and md*(close-open)>0
if firstVisit
    watchBar:=na
