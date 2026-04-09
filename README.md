# ccxt_extractor — Crypto Candles & Whale Tracker

C++/Qt6 extractor that pulls live crypto market data through **CCXT** (default: Binance, `BTC/USDT`), aggregates OHLC candles, detects **whale trades** and **momentum events**, renders everything in a Qt window, and persists each event through a **Dapr** sidecar into SQL Server.

This module is one of the data extractors of the [Market Profiling & OSINT Sensemaking](../README.md) project.

---

## What it does

- Polls a CCXT-supported exchange (default `binance`) on a configurable interval and builds OHLC candles for one symbol (default `BTC/USDT`).
- Watches the trade stream and emits a `WhaleEvent` whenever a single trade exceeds a notional threshold.
- Computes a rolling **momentum snapshot** and emits it on each tick.
- Streams candles + whales + momentum into the embedded `ChartWindow` (Qt Charts) for live inspection.
- Persists every event through the `ccxtextractor` Dapr sidecar into two SQL Server tables:
  - `candles` — via the `candlestore` Dapr component
  - `whales` — via the `whalestore` Dapr component (whale events **and** momentum snapshots)

---

## Architecture

```
   ┌──────────────┐    REST polls    ┌──────────────────────┐
   │ Exchange     │ ───────────────► │  CcxtClient          │
   │ (Binance…)   │                  │  candles + trades    │
   └──────────────┘                  └──────────┬───────────┘
                                                │ Qt signals
                  ┌─────────────────────────────┼─────────────────────────────┐
                  ▼                             ▼                             ▼
        ┌──────────────────┐        ┌──────────────────────┐       ┌──────────────────────┐
        │ ChartWindow      │        │ DaprCandleStore      │       │ DaprWhaleStore       │
        │ (Qt Charts UI)   │        │ → candlestore        │       │ → whalestore         │
        └──────────────────┘        └──────────┬───────────┘       └──────────┬───────────┘
                                               │                              │
                                               └──────────────┬───────────────┘
                                                              ▼
                                                  ┌──────────────────────┐
                                                  │ Dapr `ccxtextractor` │
                                                  │  HTTP :3501          │
                                                  └──────────┬───────────┘
                                                             ▼
                                                  ┌──────────────────────┐
                                                  │ SQL Server tradingdb │
                                                  │   ├─ candles         │
                                                  │   └─ whales          │
                                                  └──────────────────────┘
```

The C++ binary only knows the Dapr HTTP endpoint. Database driver, credentials, and the table mapping live in the YAMLs under [components/](components/).

---

## Repository layout

| Path | Purpose |
| :--- | :--- |
| [Main.cpp](Main.cpp) | Wires `CcxtClient` → `ChartWindow` + Dapr stores; reads CLI args. |
| [CcxtClient.cpp](CcxtClient.cpp) | Exchange polling loop, candle aggregation, whale + momentum detection. |
| [ChartWindow.cpp](ChartWindow.cpp) | Qt Charts UI for candles, whale markers, momentum overlay. |
| [DaprCandleStore.cpp](DaprCandleStore.cpp) | HTTP client → `candlestore` Dapr component. |
| [DaprWhaleStore.cpp](DaprWhaleStore.cpp) | HTTP client → `whalestore` Dapr component. |
| [WhaleTypes.h](WhaleTypes.h) | `WhaleEvent` and `MomentumSnapshot` POD types (registered as Qt meta types). |
| [components/statestore.yaml](components/statestore.yaml) | Dapr component → SQL Server table `candles`. |
| [components/whalestore.yaml](components/whalestore.yaml) | Dapr component → SQL Server table `whales`. |
| [style.qss](style.qss) | Qt stylesheet loaded at startup. |
| [CMakeLists.txt](CMakeLists.txt) | Build target. |

---

## Requirements

| Requirement | Version / Notes |
| :--- | :--- |
| **C++** | C++17 (gcc 11.4+) |
| **CMake** | 3.16+ |
| **Qt** | Qt6 — `Core Gui Widgets Charts Network` |
| **CCXT** | C++ bindings or HTTP transport used by `CcxtClient` |
| **Dapr** | 1.15.1 (`ccxtextractor` sidecar on HTTP `:3501`) |
| **SQL Server** | 2022/2025 (provided by `sql1` in the parent compose) |
| **Env vars** | `PASSWORD_SQL` (consumed by the Dapr component, not the binary) |

---

## Build

```bash
# from ccxt_extractor/
cmake -S . -B build
cmake --build build -j
```

Output: `build/ccxt_extractor`.

---

## Run

1. **Bring up SQL Server + the `ccxtextractor` sidecar** from the project root:
   ```bash
   docker compose up -d sql1 ccxtextractor-dapr
   ```
2. **Launch the extractor** with optional CLI overrides:
   ```bash
   ./build/ccxt_extractor [exchange] [symbol] [poll_ms]
   # default: binance BTC/USDT 5000
   ```

CLI arguments:

| Position | Meaning | Default |
| :--- | :--- | :--- |
| `argv[1]` | Exchange id (CCXT) | `binance` |
| `argv[2]` | Symbol | `BTC/USDT` |
| `argv[3]` | Poll interval (ms) | `5000` |

A Qt window opens immediately, candles begin filling in, and whale markers appear as soon as a trade above the threshold lands. Runtime logs go to `logfile.txt` next to the binary.

---

## Troubleshooting

| Symptom | Likely cause |
| :--- | :--- |
| Window opens but no candles | Exchange/symbol mismatch, network egress blocked, or rate-limited. |
| Candles render but DB is empty | `ccxtextractor-dapr` sidecar not running, or `PASSWORD_SQL` wrong — check `docker compose logs ccxtextractor-dapr sql1`. |
| `Qt6 not found` at CMake time | Install `qt6-base-dev qt6-charts-dev` (Debian/Ubuntu). |
| No whale events ever | Threshold not reached for the chosen symbol — try a more liquid pair or lower the threshold in `CcxtClient`. |
