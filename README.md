# Network Log Analyzer

## Author Name: Naveera Farhan

## Description

A high-performance command-line application written in C++17 that parses network activity logs, detects security threats, produces statistics, and exports monitoring reports.

---

## Features

- **Log parsing** — loads structured CSV log files with full validation; tracks and reports malformed records without crashing
- **Activity statistics** — total requests, unique IPs, top-N active IPs, requests per hour, status code breakdown, error frequency
- **Threat detection** — automatically flags excessive requests from a single IP, repeated failed logins (brute-force), traffic spikes, and access from blocked IPs
- **Interactive CLI dashboard** — menu-driven interface for loading, querying, and exporting data
- **Search & filter** — search logs by IP address, event type, or timestamp
- **Report export** — generates reports in plain text, CSV, and HTML formats
- **Configuration-based rules** — thresholds and blocked IPs are loaded from `data/config.txt` at runtime, no recompile needed
- **Scheduled analysis** — optional background thread that re-analyzes logs at a configurable interval
- **Multithreaded parser** — `Parser::loadFileMT()` provides a producer-consumer path for large datasets

---

## Project structure

```
Log_Parser_Analyzer/
├── include/
│   ├── Alert.h             # Alert data structure
│   ├── Analyzer.h          # Activity analysis and threat detection
│   ├── Config.h            # Compile-time threshold defaults
│   ├── Dashboard.h         # CLI menu controller
│   ├── Exporter.h          # TXT / CSV / HTML export
│   ├── Log.h               # LogEntry data structure
│   ├── Parser.h            # CSV log parser (single + multithreaded)
│   ├── Report.h            # Report data structure
│   ├── RuntimeConfig.h     # Runtime config loader (data/config.txt)
│   └── Search.h            # Search and filter utilities
├── src/
│   ├── main.cpp            # Entry point — runs Dashboard::run()
│   ├── Analyzer.cpp        # Statistics engine and threat rules
│   ├── Dashboard.cpp       # Interactive menu implementation
│   ├── Exporter.cpp        # File export logic
│   ├── Parser.cpp          # CSV parsing and validation
│   ├── RuntimeConfig.cpp   # Config file loader
│   └── Search.cpp          # Search/filter implementation
├── tests/
│   └── test_basic.cpp      # Unit tests (parser + analyzer)
├── data/
│   ├── sample_logs.csv     # Sample input log file
│   ├── blocked_ips.txt     # Optional blocked IP list (one per line)
│   └── config.txt          # Runtime configuration overrides
├── docs/
│   └── sample_logs.txt     # Human-readable log format reference
├── reports/                # Generated report output directory
├── .github/
├── LICENSE
└── README.md
```

---

## Quick start

### Prerequisites

- C++17 compiler (GCC 9+, Clang 10+, or MSVC 2019+)
- CMake 3.10+ (or use g++ directly — see below)

### Build with CMake

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release -- -j$(nproc)
```

On Windows (PowerShell):

```powershell
cmake -S . -B build
cmake --build build --config Release
```

### Build with g++ directly

```bash
g++ -std=c++17 src/Analyzer.cpp src/Dashboard.cpp src/Exporter.cpp \
    src/Parser.cpp src/Search.cpp src/RuntimeConfig.cpp src/main.cpp \
    -Iinclude -o NetworkLogAnalyzer
```

### Run

Always run from the repository root so `data/` and `reports/` paths resolve correctly:

```bash
./NetworkLogAnalyzer          # Linux / macOS
.\NetworkLogAnalyzer.exe      # Windows
```

At the prompt, enter `1` to load a log file, then use the menu to explore statistics, alerts, and reports. Use `data/sample_logs.csv` to get started immediately.

For full build options, test instructions, and troubleshooting, see [`BUILD_AND_EXECUTION.md`](BUILD_AND_EXECUTION.md).

---

## Log file format

CSV files must follow this structure:

```
timestamp,sourceIP,destinationIP,eventType,status,message
2026-06-29T10:00:01Z,192.168.1.10,10.0.0.5,REQUEST,200,OK
2026-06-29T10:00:04Z,192.168.1.12,10.0.0.5,LOGIN_FAILED,401,Invalid credentials
```

Lines that do not conform are counted as invalid records and skipped gracefully.

---

## Configuration

Edit `data/config.txt` to change detection thresholds without recompiling:

```ini
EXCESSIVE_REQUESTS_THRESHOLD=100
FAILED_LOGIN_THRESHOLD=5
TRAFFIC_SPIKE_HOURLY_THRESHOLD=500
BLOCKED_IPS=10.10.10.10,172.16.50.5
```

If the file is absent the compile-time defaults in `include/Config.h` apply.

---

## Threat detection rules

| Alert type | Trigger condition | Default threshold |
|---|---|---|
| Excessive requests | Single IP exceeds N total requests | 100 |
| Brute force | Single IP has N+ failed login events | 5 |
| Blocked IP access | Any request from a known blocked IP | — (list-based) |
| Traffic spike | Requests in a one-hour window exceed N | 500 |

---

## Report exports

Running option 5 (Generate Report) or 6 (Export CSV) from the dashboard writes files to `reports/`:

| File | Format | Contents |
|---|---|---|
| `report.txt` | Plain text | Activity summary, top IPs, security alerts, recommendations |
| `report.csv` | CSV | Alert rows and statistical data for spreadsheet analysis |
| `report.html` | HTML | Browser-viewable formatted monitoring report |

---

## Running tests

```bash
# Via CMake
ctest --test-dir build --output-on-failure

# Direct
./build/NetworkLogAnalyzerTests        # Linux / macOS
.\build\Release\NetworkLogAnalyzerTests.exe   # Windows
```

---

## CI/CD

GitHub Actions builds and tests the project automatically on every push to `main` or `master`, on both Ubuntu and Windows runners. See `.github/workflows/ci.yml`.

---

## Architecture

```
CSV log file
     │
     ▼
  Parser ──────────────────────────────────────────┐
     │  LogEntry[]                                  │
     ▼                                              │
  Analyzer ── Statistics ──► Dashboard (CLI)        │
     │                            │                 │
     │  Alert[]                   │ orchestrates    │
     ▼                            ▼                 │
  Exporter ◄─── Reporter ◄── Report struct          │
     │                                              │
     ▼                                              │
reports/ (TXT, CSV, HTML)                           │
                                                    │
RuntimeConfig ◄── data/config.txt ──────────────────┘
```

---

## Technology

- **Language:** C++17
- **Standard library:** STL (`unordered_map`, `vector`, `thread`, `atomic`, `chrono`)
- **Build system:** CMake 3.10+
- **Testing:** custom test runner in `tests/test_basic.cpp`
- **CI:** GitHub Actions

---

## License

MIT — see [`LICENSE`](LICENSE).
