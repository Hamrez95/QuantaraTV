# Quantara Vision 2.0.0-beta.2

Keep #50 in draft. Preserve 1.0.1 at 515c5ec for rollback. The beta compiled on TradingView. The evidence does not establish improved expectancy, an actionable probability or an advantage from increasing size.

## TradingView check

BINANCE BTCUSDT 1h, November 27 through December 28, 2026. Starting balance 10,000 USDT. Strategy Tester reported +535.92 USDT (+5.36%), maximum drawdown 100.52 USDT (1%), profit factor 12.676 and five winning rows out of ten. Partial exits shared four entry timestamps. Removing the largest winning row (+542.15) leaves -6.23 USDT by simple subtraction. This sensitivity check does not simulate a different execution path.

Both scripts compiled. The temporary validation strategy was removed. Reloading the saved layout showed one Quantara Vision beta.2. The compact panel keeps the script within compiler limits. No live orders were submitted.

## Paired research

Run from the repository root with PineTS available. Use a checkout containing 515c5ec and a writable sibling market directory.

    python build.py --check
    python -m unittest discover tests
    python -m companion.spot
    python batch.py
    python -m companion.paired

The 24 verified Binance spot archives supply continuous 2025 BTCUSDT and ETHUSDT candles. See spot-hashes.json, baseline-hashes.json, evaluation-protocol.md and paired.json. Each run writes an opportunity ledger under ../market. The replay removes the 750-bar cap and disables MTF alignment because higher-timeframe data was unavailable to the runtime. Spot shorts are hypothetical. Opportunities can overlap. The replay scores TP1 against the initial stop over 20 bars, independently of Strategy Tester partial exits. Later manual preview, display and order sizing edits were outside the candidate comparison.

October through December held-out results use next-open entry and six basis points per side. Stress adds one bar of delay and doubles costs. R uses initial stop distance plus modeled costs.

| Market | Minutes | Beta scored | 1.0.1 mean R | Beta mean R | Beta stress R |
|---|---|---|---|---|---|
| BTC | 5 | 81 | -0.4451 | -0.4451 | -0.5243 |
| BTC | 15 | 55 | -0.4629 | -0.4629 | -0.5508 |
| BTC | 60 | 24 | 0.4992 | 0.4992 | 0.2635 |
| ETH | 5 | 121 | -0.3924 | -0.3925 | -0.4756 |
| ETH | 15 | 57 | 0.0381 | 0.0378 | -0.2318 |
| ETH | 60 | 20 | -0.0819 | -0.0820 | 0.0782 |

## Review follow-up for #36

- #43, #44 and #45. Manual preview defaults off. It checks snapshot age and symbol, lot step, exposure, spot or supplied isolated liquidation estimate, gap stress, giveback and available room. It freezes a zone revision for a first confirmed retest. Exchange state and actual fills remain unknown. Adverse averaging stays simulation only. The exploratory policy proxies produced zero protected additions and two reserve additions in beta holdout. They cannot validate Pine execution or establish a feasible fill interval.
- #37 and #39. Recovered both baseline scripts and checked mirrored ladder and flip fixtures. Separated pivot weights from visits and required full departure. Baseline TradingView reconciliation and exhaustive pending-break and revision cases remain open.
- #38, #40 and #41. Added gap handling, separate execution clocks, actual Pine candidate replay, directional rounding and lot limits. Remaining checks include frozen revision identity per ledger record, MTF and family parity, and reconciliation of each parent, partial fill, commission and remaining quantity.
- #42 and #47. Integrated manual and review views into the compact panel and updated alert identity. Synthetic default, radar, FX, macro and journal checks passed for both builds. Full placement, live alert deduplication, snapshot edits and pan and zoom regression still require interactive coverage.
- #46 and #48. No family and direction had 30 usable observations in each of fit, calibration and holdout. Keep empirical ranges descriptive. Block-based uncertainty, independent validation with default settings and broader samples remain release requirements. Preserve negative results.
