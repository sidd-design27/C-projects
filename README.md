# C Programming Projects

Two menu-driven C projects demonstrating structures, functions, validation, and binary file handling.

## Projects

### 1. Library Management System
- Add books with unique IDs
- Display all books
- Search by book ID
- Issue and return books
- Tracks total and available copies

### 2. Bank Account Management System
- Create accounts with unique account numbers
- View account details
- Deposit and withdraw money
- Prevents withdrawals beyond the available balance
- Display all accounts

> The bank project is an educational simulation only. It is not secure or suitable for real financial use. Do not enter real personal or financial information.

## Requirements
- GCC or another C compiler
- Basic terminal / command prompt

## Compile and run

Library:
```bash
gcc library_management.c -o library
./library
```

Bank:
```bash
gcc bank_management.c -o bank
./bank
```

On Windows, run `library.exe` or `bank.exe` after compiling.

## Data files
The programs create `books.dat` and `accounts.dat` in the working directory. These files preserve records between runs. They are generated data files and do not need to be committed to GitHub.

## Suggested GitHub repository layout
```text
c-programming-projects/
├── library-management/
│   └── library_management.c
├── bank-management/
│   └── bank_management.c
└── README.md
```

## Concepts practised
- `struct`
- Functions and modular program design
- `fopen`, `fread`, `fwrite`, `fseek`, `fclose`
- Input validation
- Searching records
- Updating records stored in files
