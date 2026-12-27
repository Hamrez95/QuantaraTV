# Quantara Vision V2 development

The optional manual preview accepts linear instrument quantities and prices in quote currency. It displays hypothetical weighted entry, estimated break-even and stop loss. Enter total estimated costs for both entry and exit. It does not read exchange balances or place orders. The notional limit is a user supplied cap. Liquidation and funding are not modeled in this Pine preview.

The companion research functions provide independent reaction counting, conservative candle outcomes, position arithmetic and bounded add checks. The walk-forward helper purges records that overlap the cutoff and groups parent trades. It expects externally prepared records with net R and confirmed timestamps. Results require independently sourced market data.

Remaining work includes integrating confirmed zone revisions and setup state machines, protected add zone discovery, adverse averaging simulation, calibrated probability lookup, alert schema and panel integration. The current preview has no empirical probability estimate and has no automated liquidation check. Complete real data walk-forward evaluation and TradingView compilation before release.
