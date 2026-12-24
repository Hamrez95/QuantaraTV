# Quantara Vision 0.7.0-rc1

Pine v6 decision support. Release candidate for chart validation. The scripts do not route broker orders. Strategy orders belong to the emulator. No verified market performance.

## Install

Paste the entire [indicator](src/quantara_vision.pine) into a new TradingView Pine Editor document. Add the [strategy](src/quantara_validation_strategy.pine) separately on the same standard candle chart with the same settings. Start in Education or Mobile. Inspect conversion, minimum size and cost assumptions first. The [Persian quick start](START-FA.md) and [coverage ledger](docs/rc1.md) supersede legacy 0.6 documentation for this candidate.

## Reproduce

Use Python 3.11+ and Node 22. Edit modules, then run `python build.py`. The two single-file artifacts share the entire decision and lifecycle implementation. Run `npm ci --ignore-scripts` followed by `npm test` in Bash. The offline provider emits synthetic bars. Test code injects three controlled entries in the fixture variant only. PineTS and the syntax checker are independent runtimes. TradingView compiler and chart verification remain open.

## Optional journal

From the repository root run `python companion/journal.py import --file events.jsonl` for one Quantara JSON alert per line or `python companion/journal.py report` to refresh journal.html and summary.json. Use a separate database per settings profile with --db. The loopback server requires QV_TOKEN (24+ ASCII characters) and `python companion/journal.py serve`. POST JSON to 127.0.0.1:8765/events with Authorization Bearer supplied by a trusted local relay. No public ingress or hosted endpoint is provisioned. Do not expose this service directly or embed credentials in Pine. Run only one instance per database. Enable JSON and All alerts on **one** chart instance per symbol/timeframe/settings. Recreate alerts after changing settings. Data is stored locally in plain SQLite. Only model events delivered after alert creation appear here.

Optional `python companion/review.py BINANCE:BTCUSDT --feed feed.json --model LOCAL_MODEL` reads an installed Ollama model on loopback. Omit --model for evidence only. Feed input can be a trusted HTTPS JSON endpoint or file containing objects like [{"title":"Scheduled event","timestamp":1700000000000,"tags":["BTC"],"source":"demo"}] with UTC milliseconds. Asterisk matches all. The feed is external context only. Telegram delivery requires explicit --send-telegram and user-provided QV_BOT_TOKEN and QV_CHAT_ID. No execution bridge is included.
