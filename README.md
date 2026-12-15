# Bank Management System (C++ / OOP)

A console banking system written in C++ using object-oriented design. Bank staff log in, manage client accounts, run transactions, and manage other users, with access controlled by per-user permissions. All data is stored in plain-text files.

## Features

**Clients**
- List, add, update, delete, and find client accounts

**Transactions**
- Deposit and withdraw
- Transfer between accounts, with every transfer written to a transfer log
- Total balances across all clients

**Users and security**
- Login screen that locks after 3 failed attempts
- Permissions per user, stored as a bitmask (list, add, delete, update, find, transactions, manage users, login register)
- Login register: a record of every successful login

## Design

Each screen is its own class (`clsMainScreen`, `clsTransferScreen`, ...) that inherits from a shared `clsScreen` base, which draws the header and checks the current user's permission for that screen.

The data layer is a small hand-built "flat-file database":

| Class | Role |
|---|---|
| `clsPerson` | Base class with name, email, and phone |
| `clsBankClient` | Client account: load/save, deposit, withdraw, transfer, transfer log |
| `clsUser` | System user: load/save, permissions, login register |
| `clsString`, `clsDate`, `clsUtil`, `clsInputValidate` | Reusable helper libraries |

Each record is one line in a `.txt` file, with fields separated by `#//#`. Objects carry a mode (`EmptyMode`, `UpdateMode`, `AddNewMode`) so one `Save()` call knows whether to update an existing line or append a new one.

## Build and run

Requires a C++17 compiler.

```bash
clang++ -std=c++17 main.cpp -o bank
./bank
```

Run it from the project folder so it can find the data files.

**Demo login:** `Admin` / `1234` (full permissions)

## Data files

| File | Contents |
|---|---|
| `Clients.txt` | Client accounts |
| `Users.txt` | System users and their permissions |
| `TransferLog.txt` | One line per transfer |
| `LoginRegister.txt` | One line per login |

The included data is fictional demo data.

## Known limitations

This is a learning project, not production banking software:
- Passwords and PIN codes are stored in plain text.
- There is no locking, so two copies of the program running at once can overwrite each other's changes.
