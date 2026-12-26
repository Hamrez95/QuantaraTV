# Quantara Vision 1.0.0

Chart build for Basic. Default Mobile panel, bottom right, Chart Focus, 750 chart bars, 400 requested bars per main timeframe. Require MTF alignment is on. Radar and archived plans are off. Switch to Education or Full for diagnostics. Zone scores are heuristic, not probabilities. Only chart and higher frames feed structural pivots. A pending break waits for a retest. Entries are modelled at the confirmation close. Last valid is the theoretical net reward/risk boundary. No live orders.

## Validation

BTCUSDT Binance, 1h. TradingView Strategy Report, 24 Nov to 25 Dec 2026. Starting equity 10000 USDT, +5.65 USDT, max drawdown 32.98 USDT. Two profitable trades reported. Partial fills may belong to one setup. Too few observations to estimate reliability. The last display revision changes presentation only.

PineTS replay uses the 2025 Binance spot 15m archive aggregated into 8760 hourly candles. It removes the chart history cap and disables MTF alignment in both builds because the replay engine returned zero usable MTF votes. This is a separate model run, not TradingView broker fills. The model includes 0.1% round-trip costs plus two ticks, uses a fixed balance for sizing and does not enforce exchange margin. Groups use exit bar timestamps. One open plan excluded. No tuning on the final 30% of timestamps.

| Version | Closed | Winners | Net USDT | Profit factor | Closed equity drawdown USDT | Mean R |
|---|---:|---:|---:|---:|---:|---:|
| RC1 |89|31|-1708.00|0.57|1971.21|-0.235|
| 1.0 |69|30|874.93|1.34|806.77|0.148|

First 70% lost 452.30 USDT. Last 30% gained 1327.24 USDT in 24 closed plans. Long results dominate. These samples do not establish an edge. Counts of plans touching T1, T2, T3 were 30, 10, 5 respectively. Targets are conditional on available zones. Four initial stops saw the price return to T1 in the following six hourly candles. See plans.csv and replay.csv. Side 1 is long, -1 is short.

## Reproduce from the source directory

Use Node 24, Python 3 with UTF-8 mode and npm ci --ignore-scripts. Run python -X utf8 build.py --check and python -X utf8 -m unittest discover tests. The bars.json fixture contains the aggregated input source series at 15m. Run node bench.cjs baseline.pine base.json, node bench.cjs src/quantara_vision.pine final.json and node detail.cjs src/quantara_vision.pine detail.json. CSV generators expect ../../outputs to exist. Monthly input archives can be obtained from https://data.binance.vision/?prefix=data/spot/monthly/klines/BTCUSDT/15m/ and placed one directory above source as 2025-MM.zip for data.py.

The docs folder describes preceding releases. VALIDATION.md takes precedence for version 1.0. The installed chart uses a bottom-right panel and short labels positioned left of the latest candles. Setup names describe model conditions only. An absent context gate suppresses directional watch text. No external publication, broker connection, or automated orders are required.
