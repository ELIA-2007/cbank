# 💰 cbank

**A command-line personal wallet manager, written in C.**

`cbank` lets you keep track of your money straight from the terminal: create multiple "wallets" (bank account, cash, savings…), record income and expenses, move money between wallets, and check your total balance with a single command.

![C11](https://img.shields.io/badge/C-C11-blue?logo=c)
![Build](https://img.shields.io/badge/build-make-brightgreen)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20macOS-lightgrey)

---

## ✨ Features

- 📂 Create and delete multiple wallets, each with a starting balance
- ➕ Record **income** and ➖ **expenses**
- 🔁 **Transfer** money between wallets, with a check for sufficient funds
- 📊 View the balance of a single wallet or the **total** across all of them
- 💾 Automatic persistence to a binary file (`data.bin`), created on first run
- ⚡ No external dependencies: just the C standard library and `getopt`

## 📦 Requirements

- A **C11**-compatible C compiler (`gcc` by default)
- `make`
- A POSIX system with `getopt_long` (Linux, macOS, WSL)

## 🔧 Installation

```bash
git clone https://github.com/ELIA-2007/cbank.git
cd cbank
make
```

When the build finishes, you'll find the `./cbank` executable in the project folder.

| Command      | Description                                  |
| ------------ | -------------------------------------------- |
| `make`       | Build the project                            |
| `make run`   | Build and run `cbank`                        |
| `make clean` | Remove the `build/` folder and the executable |

## 🚀 Usage

```text
cbank [OPTION]
```

| Option                                    | Description                                                          |
| ----------------------------------------- | -------------------------------------------------------------------- |
| `-h`, `--help`                            | Show help                                                            |
| `-l`, `--list`                            | List wallets                                                         |
| `-b`, `--balance [wallet]`                | Show a wallet's balance (no argument: all wallets + total)           |
| `-n`, `--newaccount <name> [amount]`      | Create a wallet with an optional starting amount (default `0`)       |
| `-d`, `--delete <name>`                   | Delete a wallet ⚠️ any money inside it is lost                       |
| `-e`, `--earned <name> <amount>`          | Add money to a wallet                                                |
| `-s`, `--spent <name> <amount>`           | Remove money from a wallet                                           |
| `-t`, `--transfer <from> <to> <amount>`   | Transfer money from one wallet to another                            |
| `-H`, `--history`                         | Transaction history *(not implemented yet)*                          |

### Example session

```console
$ ./cbank -n Bank 100
INITIALIZING DATA...
DATA INITIALIZED
$ ./cbank -n Cash
$ ./cbank -l
Bank
Cash
$ ./cbank -s Bank 30.5
$ ./cbank -e Cash 20
$ ./cbank -t Bank Cash 10
$ ./cbank -b
Bank: 59.50€
Cash: 30.00€
TOT: 89.50€
$ ./cbank -d Cash
```

> 💡 **Note:** the amount must always come **after** the wallet name(s) and must be a positive number (use a dot as the decimal separator, e.g. `12.50`).

## 🗂️ Project structure

```text
cbank/
├── include/
│   ├── functions.h   # Account struct, error codes and operation prototypes
│   └── input.h       # command-line argument handling
├── src/
│   ├── main.c        # entry point
│   ├── input.c       # argument parsing with getopt_long
│   └── functions.c   # wallet logic and file read/write
├── Makefile
└── README.md
```

### How it works

- **Data model:** each wallet is an `Account` struct with a name (max 40 characters) and a `float` balance.
- **Persistence:** on startup, `initData()` creates `data.bin` if it doesn't exist. Every operation reads the file, modifies the data in memory, and writes it straight back to disk.
- **Parsing:** `input.c` uses `getopt_long` to support both short options (`-s`) and long ones (`--spent`).
- **Build:** the Makefile generates dependency files automatically (`-MMD -MP`) and compiles with `-Wall -Wextra -std=c11`.

## ⚠️ Known limitations

- `data.bin` is created in the **directory you run the program from**: always run `cbank` from the same folder to find your data again.
- Maximum of **40 wallets**, with names up to **39 characters** long.
- Balances use the `float` type: for real-world use with large amounts, working in cents with integers would be preferable.
- There is no check for duplicate wallet names yet.
- The data file is binary and not portable across different architectures.

## 🛣️ Roadmap

- [ ] Transaction history (`--history`)
- [ ] Duplicate-name check and maximum wallet limit check
- [ ] Amounts in cents (integers) instead of `float`
- [ ] Configurable data file path (e.g. `~/.local/share/cbank/`)
- [ ] CSV export
- [ ] Automated tests

## 🤝 Contributing

Ideas, bug reports and pull requests are welcome!

1. Fork the repository
2. Create a branch for your change (`git checkout -b feature/my-feature`)
3. Commit your changes (`git commit -m "Add my feature"`)
4. Push to the branch (`git push origin feature/my-feature`)
5. Open a Pull Request

## 👤 Author

Created by [ELIA-2007](https://github.com/ELIA-2007).
