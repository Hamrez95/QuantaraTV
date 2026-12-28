# Quantara Vision V2 review at d776eb6

Decision — keep PR #50 in draft. Preserve 1.0.1 as the rollback. This review uses the locally tracked branch and the saved issue descriptions for #36–48. Check for remote changes before applying the edits below.

The build matches both generated scripts and all 23 Python tests passed. These checks cover arithmetic and selected fixtures. They do not prove equivalence across the Python replay, Pine indicator and TradingView fill emulator.

## Corrections to the existing backlog

| Issue | Review and required acceptance evidence |
|---|---|
| #37 | Main was merged through #49. Recover the exact 1.0.1 scripts from 515c5ec, record normalized hashes and exercise the real ladder and flip code with mirrored fixtures. Current V2 compilation cannot establish the baseline strategy result. |
| #38 | Block comparisons until every record labels its fill clock, costs, setup ID, frozen zone revision and horizon. Keep separate close-fill and next-open runs. Reconcile signal, unfilled, censored, timeout, ambiguous and resolved counts. For a long with stop 95 and TP 105, a later open at 94 followed by a high of 107 is a gap stop. Pine evidence currently marks it ambiguous. |
| #39 | Separate pivot aggregation weights from visits in structure.inc. A pivot currently uses srTouches to weight the center and refreshes age. Require a fully departed candle before rearming. A candle spanning the zone and closing far away must not rearm while still touching it. Test pending breaks, flips and same-price revisions. |
| #40 | Replay each actual confirmed Pine family with its filters, conflict handling and expiry. The isolated EMA crossover context and pullback in validate_market.py is a separate benchmark. Publish cases where its decisions differ. |
| #41 | Freeze tick-rounded targets, original stop, costs and size at the same clock. Compare the internal initialUnits to capped submittedQty and reconcile each partial fill, gap, commission and remaining lot. Identify exits belonging to the same parent. |
| #42 | Bind manual inputs to symbol, side, fill time and a position revision. Validate partial reductions, cash flows, funding, exit costs, lot precision and stale snapshots. Show manual and candidate calculations in clearly labeled rows. |
| #43 | Block protected-add indications until instrument type, projected margin state and stress assumptions are known. Allow an explicit unleveraged spot mode. Show current-equity giveback and loss relative to entry separately. Test both sides and lot rounding. |
| #44 | Require #41 directly. Freeze a zone before its retest. Check original stop, available target room, event blackout, expiry, adverse excursion and repeated visits. Never assume a fill at the zone edge after price has already reclaimed it. Derive a feasible price interval and recheck at an executable price. |
| #45 | Keep simulation only. Require the entire reserved zone inside invalidation and a timestamp preceding initial entry. Reject gaps through invalidation, missing confirmation, increasing size and a second attempt. Compare against identical parent trades at equal initial risk. |
| #46 | Separate empirical ranges, sampling uncertainty and forecasts. Fit on past data, calibrate on a later slice, freeze and evaluate against base rates on an untouched slice. Group parent trades and use time blocks for uncertainty. Record sample coverage, reliability, model ID and cutoff. No calibrated label for a simple frequency table. |
| #47 | Immediately fix version identity, panel collisions and advisory gating. events.inc still emits 1.0.1, which journal.py uses for grouping. evidence.inc and the main panel default to bottom right. Verify unique placement in all supported positions. Test menu controls, radar visibility, alert deduplication and reload. Document which legacy views are unavailable. |
| #48 | Split into design now and release decision last. Freeze cohorts, markets, thresholds, spread, slippage and size rules before collecting new results. Validate source and hashes. Use BTC and ETH 5m, 15m and 1h where available. Compare no add, protected add and adverse simulation on matching parents. Reconcile chart events against replay and inspect the largest contributor. Retain weak results and keep failed features disabled. |

## Reproduced gaps

- companion.research.add_preview accepted a long of two at 100 plus one at 106 with stop 103, market 106, equity 10000, risk fraction 0.01, leverage cap 2, lot 1 and no liquidation input. It reported zero stop loss. The gross difference from market to stop for three units is 9. The function lacks a spot versus leveraged mode.
- companion.averaging.adverse_add accepted a long at 100 plus one at 94 with original stop 90, zone 89–95 and budget 15. The band crosses invalidation.
- In modules/manual.inc the protected test requires the stop to cover blended break-even. Its nominal loss expression is then zero by construction. The risk limit cannot detect giveback or a worse fill. The alert uses neither the manual stop nor event blackout. Hold this alert disabled pending #43–44.

## Delivery sequence

1. Start #48 design immediately. Verify #37, fix the #47 display and identity defects and establish #38.
2. Run #39–41 alongside #42. Complete #43 before #44 and keep #45 offline.
3. Evaluate #46 on frozen data, finish #47 and perform the release portion of #48. Require a single combined TradingView run, persisted reload, price-scale check and a rollback drill.

The previous 11 reported trades and the standalone 2025 EMA experiment answer different questions. Neither establishes incremental benefit from increasing size. Do not select thresholds from those results and then reuse them as independent release evidence.
