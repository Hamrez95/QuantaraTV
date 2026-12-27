# Quantara Vision V2 development

The optional manual preview accepts linear instrument quantities and prices in quote currency. It displays hypothetical weighted entry, estimated break-even and stop loss. Enter total estimated costs for both entry and exit. It does not read exchange balances or place orders. The notional limit is a user supplied cap. Liquidation and funding are not modeled in this Pine preview.

The companion research functions provide independent reaction counting, conservative candle outcomes, position arithmetic and bounded add checks. The walk-forward helper purges records that overlap the cutoff and groups parent trades. It expects externally prepared records with net R and confirmed timestamps. Results require independently sourced market data.

Remaining work includes integrating confirmed zone revisions and setup state machines, protected add zone discovery, adverse averaging simulation, calibrated probability lookup, alert schema and panel integration. The current preview has no empirical probability estimate and has no automated liquidation check. Complete real data walk-forward evaluation and TradingView compilation before release.

## TradingView beta check

The full panel exceeded the Pine compiler token limit. The beta uses the compact decision panel to leave room for the research features. TradingView compiled the compact indicator and added it to the BTCUSDT 1h chart. The unrelated Scalping Strategy chart instance was removed.

The TP1 frequency panel reports pooled historical outcomes by direction using next-open hypothetical fills. The range reflects ambiguous candles. It is not a calibrated forecast. Unfilled gaps are skipped. The manual preview shows a possible retest zone and blocks scenarios that fail the estimated stop and notional limits. It does not establish an actual fill or verify exchange liquidation levels.

Independent walk-forward market validation, setup-specific calibration, full add alerts, and TradingView strategy compilation remain outstanding. The Basic account reported a limit of one saved script. The beta was added as an unsaved script; persistence across reload has not been verified.

## Local market research

Run `python -m companion.validate_market bars.json --output docs/research-report.json`.
The local input is a 2025 BTCUSDT 15 minute archive. Its original provider and market type remain unverified. The report records the input SHA256. The raw archive is excluded from Git.

The research baseline uses EMA pullbacks, ATR stops and targets, next open entry and a 20 bar horizon. Each opportunity is independent, so overlapping results cannot be interpreted as a tradable portfolio. Costs are assumed at 6 basis points per side. Ambiguous candles use the stop for P&L. Each test quarter uses only earlier completed outcomes with a 20 bar embargo. Brier scores are exploratory and do not establish calibration.

All three test folds had negative expectancy. Do not enable this research setup as a validated trading recommendation. These results do not measure the full Quantara Pine logic or the incremental benefit of adding exposure.

TradingView validation strategy compiled and ran on BTCUSDT 1h. The displayed November 26 to December 27 sample showed 10 closed trades, 30% profitable, net P&L -62.29 USDT, maximum drawdown 118.97 USDT and profit factor 0.292. Margin call markers and one script execution warning were visible. These figures require investigation before release. The temporary strategy instance was removed after inspection. The indicator remains on the chart.

Latest TradingView check: both scripts compiled. The capped-size strategy on BTCUSDT 1h showed 11 trades, +476.82 USDT net, 36.36% profitable, 118.97 USDT max drawdown and profit factor 6.42. The displayed execution count of 1 represents the selected on-bar-close mode. It is not a warning. The earlier warning interpretation was incorrect. The sample is small and cannot establish profitability. The indicator and strategy share signal logic but emulator fills can differ from the internal plan.
