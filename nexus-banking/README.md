# NEXUS Banking Management System

> Next-gen digital banking — built for the future

---

## Project Structure

```
nexus-banking/
├── include/                  # Header files
│   ├── Utils.h               # Utilities, ANSI colors, helpers
│   ├── Currency.h            # Currency enum + exchange rates
│   ├── Transaction.h         # Transaction struct
│   ├── VirtualCard.h         # Virtual card struct
│   ├── Account.h             # Account class
│   ├── User.h                # User class
│   ├── Analytics.h           # Smart Analytics module
│   └── Bank.h                # Core bank engine
├── src/                      # Implementation files
│   ├── main.cpp              # Entry point
│   ├── Bank.cpp              # Bank engine (menus, auth, all ops)
│   ├── Account.cpp           # Account logic
│   ├── User.cpp              # User logic
│   ├── VirtualCard.cpp       # Virtual card logic
│   ├── Transaction.cpp       # Transaction display
│   └── Analytics.cpp         # Analytics & currency tools
├── tests/
│   └── test_runner.cpp       # Unit tests (no external framework)
├── data/                     # (Runtime) saved data (future use)
├── docs/                     # Documentation
│   └── DESIGN.md             # Architecture notes
├── assets/                   # Assets placeholder
├── build/                    # Compiled binaries (git-ignored)
├── .vscode/
│   ├── settings.json         # Disables noisy analyzers
│   ├── c_cpp_properties.json # IntelliSense config (fixes warnings)
│   ├── launch.json           # Debug config
│   └── tasks.json            # Build tasks (Ctrl+Shift+B)
├── CMakeLists.txt            # CMake build
├── Makefile                  # Direct make build
└── README.md                 # This file
```

---

## Quick Start

### Option A — Make (recommended)
```bash
make        # build
make run    # build + run
make clean  # remove build/
```

### Option B — CMake
```bash
mkdir build && cd build
cmake ..
cmake --build .
./nexus_banking
```

### Option C — Single command g++
```bash
g++ -std=c++17 -Iinclude src/*.cpp -o nexus_banking
./nexus_banking
```

---

## Demo Credentials

| Role     | Email               | PIN       |
|----------|---------------------|-----------|
| Customer | marcus@demo.com     | 1234      |
| Admin    | admin@nexus.io      | admin123  |

---

## Features

### Customer
| Feature            | Description                                      |
|--------------------|--------------------------------------------------|
| Accounts           | Savings, Checking, Joint — open multiple         |
| Deposits           | Fund any account with a description              |
| Withdrawals        | Secure withdrawal with balance validation        |
| Transfers          | Instant between accounts, auto currency convert  |
| Transaction History| Last 20 transactions, color-coded               |
| Virtual Cards      | Unlimited virtual cards with spending limits     |
| Smart Analytics    | Monthly spend breakdown + savings advice         |
| Currency Exchange  | 7 currencies, live rate table + converter        |
| Profile            | View linked accounts and personal info           |
| Change PIN         | Secure PIN update with old PIN verification      |

### Security
| Feature            | Description                                      |
|--------------------|--------------------------------------------------|
| PIN hashing        | Salted hash — never stored in plain text         |
| 3-strike lockout   | Auto-locks after 3 failed PIN attempts           |
| Account freeze     | Admin can freeze/unfreeze any account            |
| Session management | Login/logout with session state tracking         |

### Admin Panel
| Feature            | Description                                      |
|--------------------|--------------------------------------------------|
| List Users         | View all registered users + status               |
| User Details       | Full profile + all linked accounts               |
| Freeze Account     | Toggle freeze on any account                     |
| Lock User          | Lock/unlock a user's login access                |
| All Accounts       | Overview of every account in the system          |
| System Stats       | User count, account count, tx count, total assets|

---

## Running Tests
```bash
g++ -std=c++17 -Iinclude tests/test_runner.cpp \
    src/Account.cpp src/User.cpp src/Transaction.cpp \
    src/VirtualCard.cpp -o build/tests
./build/tests
```

---

## Fix VS Code Analyzer Warnings

The `.vscode/` config already handles this. If warnings still appear:
1. Open VS Code **Settings** (`Ctrl+,`)
2. Search `codeAnalysis`
3. Disable **Clang Tidy**, **CppCheck**, and **Flexelint**

Or install cppcheck for real analysis:
```bash
sudo apt install cppcheck   # Ubuntu/Debian
brew install cppcheck       # macOS
```

---

## Architecture

```
main.cpp
  └── NexusBank (Bank.h / Bank.cpp)
        ├── User       (User.h / User.cpp)
        ├── Account    (Account.h / Account.cpp)
        │     ├── Transaction  (Transaction.h / Transaction.cpp)
        │     └── VirtualCard  (VirtualCard.h / VirtualCard.cpp)
        ├── Analytics  (Analytics.h / Analytics.cpp)
        ├── Currency   (Currency.h)
        └── Utils      (Utils.h)
```

---

## License
MIT — Free to use, modify, and distribute.
