// Manual position preview. Linear instruments only, quote currency costs.
manualEnabled = input.bool(false, "Enable manual position preview", group="Position preview")
manualSide = input.string("Long", "Side", options=["Long","Short"], group="Position preview")
manualQty = input.float(1, "Current quantity", minval=0, group="Position preview")
manualEntry = input.float(0, "Average entry", minval=0, group="Position preview")
manualAddQty = input.float(0, "Proposed quantity", minval=0, group="Position preview")
manualAddPrice = input.float(0, "Proposed fill price", minval=0, group="Position preview")
manualStop = input.float(0, "Proposed stop", minval=0, group="Position preview")
manualCosts = input.float(0, "Total estimated costs in quote currency", minval=0, group="Position preview")
manualRisk = input.float(0, "Maximum loss in quote currency", minval=0, group="Position preview")
manualNotional = input.float(0, "Maximum notional in quote currency", minval=0, group="Position preview")
int manualDir = manualSide=="Long" ? 1 : -1
float manualTotal = manualQty+manualAddQty
float manualAvg = manualTotal>0 ? (manualQty*manualEntry+manualAddQty*manualAddPrice)/manualTotal : na
float manualBE = manualTotal>0 ? manualAvg+manualDir*manualCosts/manualTotal : na
float manualLoss = math.max(0,manualDir*(manualAvg-manualStop)*manualTotal+manualCosts)
string manualReason = manualQty<=0 or manualEntry<=0 or manualAddQty<=0 or manualAddPrice<=0 or manualStop<=0 or manualRisk<=0 or manualNotional<=0 ? "Missing inputs" : manualDir*(close-manualStop)<=0 or manualDir*(manualStop-manualBE)<0 ? "Stop unprotected" : manualLoss>manualRisk ? "Risk limit" : manualTotal*close>manualNotional ? "Notional limit" : "Preview only"
float candidateLevel = manualDir>0 ? nearestSupport : nearestResistance
float candidateLow = na(candidateLevel) ? na : f_edge(candidateLevel,-1)
float candidateHigh = na(candidateLevel) ? na : f_edge(candidateLevel,1)
float candidateStop = manualDir>0 ? candidateLow-atr*0.25 : candidateHigh+atr*0.25
float candidatePrice = manualDir>0 ? candidateHigh : candidateLow
float candidateAvg = manualQty+manualAddQty>0 ? (manualQty*manualEntry+manualAddQty*candidatePrice)/(manualQty+manualAddQty) : na
float candidateBE = manualQty+manualAddQty>0 ? candidateAvg+manualDir*manualCosts/(manualQty+manualAddQty) : na
bool candidateProtected = not na(candidateBE) and manualQty>0 and manualEntry>0 and manualAddQty>0 and manualRisk>0 and manualNotional>0 and manualDir*(candidateStop-candidateBE)>=0 and manualDir*(close-candidateStop)>0 and math.max(0,manualDir*(candidateAvg-candidateStop)*(manualQty+manualAddQty)+manualCosts)<=manualRisk and (manualQty+manualAddQty)*close<=manualNotional
var table manualPanel = table.new(position.bottom_left,2,6)
if barstate.islast
    table.clear(manualPanel,0,0,1,5)
    if manualEnabled
        table.cell(manualPanel,0,0,"Manual preview",text_color=color.white,bgcolor=color.new(color.black,15))
        table.cell(manualPanel,1,0,manualReason,text_color=color.orange,bgcolor=color.new(color.black,15))
        table.cell(manualPanel,0,1,"Average",text_color=color.white,bgcolor=color.black)
        table.cell(manualPanel,1,1,str.tostring(manualAvg,format.mintick),text_color=color.white,bgcolor=color.black)
        table.cell(manualPanel,0,2,"Break-even",text_color=color.white,bgcolor=color.black)
        table.cell(manualPanel,1,2,str.tostring(manualBE,format.mintick),text_color=color.white,bgcolor=color.black)
        table.cell(manualPanel,0,3,"Stop loss est.",text_color=color.white,bgcolor=color.black)
        table.cell(manualPanel,1,3,str.tostring(manualLoss,"#.##"),text_color=color.white,bgcolor=color.black)
        table.cell(manualPanel,0,4,"Retest zone",text_color=color.white,bgcolor=color.black)
        table.cell(manualPanel,1,4,na(candidateLevel) ? "Unavailable" : f_fmt(candidateLow)+" – "+f_fmt(candidateHigh),text_color=color.white,bgcolor=color.black)
        table.cell(manualPanel,0,5,"Add scenario",text_color=color.white,bgcolor=color.black)
        table.cell(manualPanel,1,5,candidateProtected ? "Watch · confirm retest" : "Blocked",text_color=color.orange,bgcolor=color.black)

bool addRetestConfirmed = manualEnabled and candidateProtected and barstate.isconfirmed and (manualDir>0 ? low<=candidateHigh and close>candidateHigh and close>open and structureDir>0 : high>=candidateLow and close<candidateLow and close<open and structureDir<0)
