// Observed TP1 before initial stop, using next open as hypothetical fill.
probH = input.int(20,"Outcome horizon (bars)",minval=2,maxval=200,group="Research")
probMin = input.int(30,"Minimum resolved samples",minval=10,maxval=200,group="Research")
var array<int> obsSide = array.new_int()
var array<int> obsStart = array.new_int()
var array<float> obsStop = array.new_float()
var array<float> obsTarget = array.new_float()
var array<int> resultsL = array.new_int()
var array<int> resultsS = array.new_int()
var array<string> familiesL = array.new_string()
var array<string> familiesS = array.new_string()
var array<string> obsFamily = array.new_string()
var string queuedFamily = ""
var int queuedSide = 0
var float queuedStop = na
var float queuedTarget = na
if barstate.isconfirmed
    if queuedSide!=0
        if queuedSide*(open-queuedStop)>0 and queuedSide*(queuedTarget-open)>0
            obsSide.push(queuedSide)
            obsStart.push(bar_index)
            obsStop.push(queuedStop)
            obsTarget.push(queuedTarget)
            obsFamily.push(queuedFamily)
        queuedSide := 0
    int j = obsSide.size()-1
    while j>=0
        int d = obsSide.get(j)
        bool st = d>0 ? low<=obsStop.get(j) : high>=obsStop.get(j)
        bool tg = d>0 ? high>=obsTarget.get(j) : low<=obsTarget.get(j)
        bool expired = bar_index-obsStart.get(j)>=probH-1
        if st or tg or expired
            // -1 ambiguous, 1 target, 0 stop or timeout
            int result = st and tg ? -1 : tg ? 1 : 0
            array<int> dest = d>0 ? resultsL : resultsS
            dest.push(result)
            array<string> familyDest = d>0 ? familiesL : familiesS
            familyDest.push(obsFamily.get(j))
            if dest.size()>300
                dest.shift()
                familyDest.shift()
            obsSide.remove(j)
            obsStart.remove(j)
            obsStop.remove(j)
            obsTarget.remove(j)
            obsFamily.remove(j)
        j -= 1
    if newCandidate
        queuedSide := signalDirection
        queuedStop := initialStop
        queuedTarget := tp1
        queuedFamily := setupName
f_observed(array<int> results,array<string> families,string family) =>
    int n = 0
    int wins = 0
    int unclear = 0
    if results.size()>0
        for k=0 to results.size()-1
            if families.get(k)==family
                n += 1
                wins += results.get(k)==1 ? 1 : 0
                unclear += results.get(k)==-1 ? 1 : 0
    n>=probMin ? str.tostring(100.0*wins/n,"#.0")+"–"+str.tostring(100.0*(wins+unclear)/n,"#.0")+"% n="+str.tostring(n) : "Insufficient n="+str.tostring(n)
var table evidencePanel = table.new(position.bottom_right,2,4)
if barstate.islast
    table.cell(evidencePanel,0,0,"TP1 before stop",text_color=color.white,bgcolor=color.black)
    table.cell(evidencePanel,1,0,str.tostring(probH)+" bars",text_color=color.white,bgcolor=color.black)
    table.cell(evidencePanel,0,1,"Long",text_color=color.aqua,bgcolor=color.black)
    table.cell(evidencePanel,1,1,f_observed(resultsL,familiesL,longPlaybookName),text_color=color.white,bgcolor=color.black)
    table.cell(evidencePanel,0,2,"Short",text_color=color.orange,bgcolor=color.black)
    table.cell(evidencePanel,1,2,f_observed(resultsS,familiesS,shortPlaybookName),text_color=color.white,bgcolor=color.black)
    table.cell(evidencePanel,0,3,"Observed range",text_color=color.white,bgcolor=color.black)
    table.cell(evidencePanel,1,3,"Not calibrated",text_color=color.orange,bgcolor=color.black)
