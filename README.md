# Bank Management System – C++

A console-based Bank Management System developed in C++ using Object-Oriented Programming (OOP). It provides client and user administration, financial transactions, transfer tracking, and currency exchange through a menu-driven interface.

## Features

- **Client Management:** Add, update, delete, find, and list bank clients.
- **User Management:** Register, add, update, delete, find, and list system users.
- **Access Control:** Assign individual permissions or full access to system users.
- **Financial Transactions:** Deposit, normal withdrawal, quick withdrawal, and money transfers.
- **Transfer History:** Maintain and display records of transfers.
- **Currency Management:** List currencies, find currencies by country or currency code, update exchange rates, and calculate conversions.
- **Login Activity Log:** Record and review system login activity.

## Edge Cases & Validation

- **Non-numeric input:** Rejects text when a numeric value is required.
- **Invalid transaction amounts:** Rejects negative amounts; currency conversion requires an amount greater than zero.
- **Insufficient balance:** Prevents withdrawals and transfers when the account does not have enough funds.
- **Self-transfer:** Prevents transferring money from a client account to the same account.
- **Nonexistent client:** Checks account existence before proceeding with client-related operations.
- **Duplicate account numbers:** Prevents creating a client with an account number that is already in use.
- **Duplicate usernames:** Prevents registering a username that already exists.
- **Invalid currency:** Handles unsuccessful currency lookups when the requested currency code or country is not found.
- **Invalid exchange rate:** Rejects exchange rates that are zero or negative.
- **Access restrictions:** Blocks restricted operations when the current user does not have the required permissions.
- **Failed login attempts:** Terminates the login process after three unsuccessful attempts.
- **Missing records:** Uses empty-object states to identify records that could not be found.

## Code Organization & Architecture

The source code is organized into core business classes, reusable helper classes, and module-based console screens.

### Main

- **Bank-Management-System-OOP-CPP.cpp:** Application entry point. Starts the login screen and controls the main application flow.

### Header Files

#### Core Files

- **clsPerson**
  - Provides shared personal information, including first name, last name, email, and phone number.
  - Acts as a base class for `clsBankClient` and `clsUser`.

- **clsBankClient**
  - Represents a bank client and manages personal and account information.
  - Handles client creation, lookup, updating, deletion, and persistence.
  - Implements deposits, withdrawals, and transfers.
  - Calculates client balances and maintains transfer history.

- **clsUser**
  - Represents system users and their account information.
  - Handles user creation, lookup, updating, deletion, and persistence.
  - Manages user permissions and checks whether a user can perform a specific operation.
  - Records login activity and provides access to login activity records.
  - Inherits shared personal information from `clsPerson`.

- **clsCurrency**
  - Represents a currency through its country, currency code, name, and exchange rate.
  - Handles currency lookup by country or code.
  - Loads and saves currency records.
  - Updates exchange rates and performs conversion calculations.

#### Lib Files

- **clsDate**
  - Handles date and time operations.
  - Retrieves the system date and time.
  - Converts between string and date representations.
  - Provides leap-year checks, month-length calculations, and calendar-related operations.

- **clsString**
  - Provides reusable string manipulation functions.
  - Includes splitting, changing letter case, counting, searching, and other string operations.
  - Provides reversible text encryption and decryption helper functions.

- **clsInputValidate**
  - Provides reusable input-reading and validation functions.
  - Handles numeric input and range validation.
  - Provides dedicated functions for reading integer and decimal values.

#### UI Screens

Console screen classes use protected inheritance from the base `clsScreen` class, which provides shared screen headers and access-right checking functionality. Screens are grouped by functional module:

- **Authentication & Main Menu:** Login, login activity log, and main navigation menu (`clsLoginScreen`, `clsMainScreen`).
- **Client Management (5 screens):** Dedicated screens for listing, adding, updating, deleting, and finding clients.
- **User Management (5 screens):** Dedicated screens for managing system users and assigning access permissions.
- **Transactions (6 screens):** Deposit, normal and quick withdrawal, account-to-account transfers, and transfer logs.
- **Currency Exchange (5 screens):** Currency listing, lookup, exchange-rate updates, and conversion calculator.

### Additional Support Files

- **Global:** Provides shared global declarations used across the application.
- **clsSave:** Provides reusable save operations for client and user objects.

## Implementation Details

- **Financial Data Types:** Uses `double` for client account balances and financial transaction amounts.
- **File Handling:** Uses file streams to load, append, and update persistent records.
- **Collections:** Uses `vector` to manage collections of clients, users, currencies, and transfer records.
- **Text Processing:** Uses the `#//#` delimiter to serialize and deserialize records.
- **Password Transformation:** Applies a reversible character-shift transformation with a default key of 2 to passwords stored in user records and login activity records. This is not secure cryptographic password storage.

## Data Storage

The application uses local text files for persistent data storage instead of a database.

| **File** | **Purpose** |
|---|---|
| `Clients.txt` | Client records and account information |
| `Users.txt` | System user records |
| `Currencies.txt` | Currency information and exchange rates |
| `TransferLog.txt` | Transfer history and related transaction details |
| `LoginRegister.txt` | Login Activity Log |

Records are stored as delimiter-separated text lines and loaded into objects when needed.

## Technologies & Tools

- **Programming Language:** C++
- **Standard Library:** C++ Standard Library (STL)
- **IDE:** Visual Studio

كده؟

## Requirements

- Windows
- Visual Studio with the **Desktop development with C++** workload.

## Installation & How to Run

1. Clone or download the repository.
2. Open `Bank-Management-System-OOP-CPP.sln` in Visual Studio.
3. Select a build configuration and platform (such as Debug and x64).
4. Build the solution.
5. Run the application.

**Note:** Keep the required text data files in the application's working directory so the program can load and update its records.

## Login & Usage

1. Launch the application to open the Login Screen.
2. Log in using an existing username and password from the provided user records.
3. Navigate through the Main Menu to access the available modules:
   - **Client Management:** Manage bank clients.
   - **User Management:** Manage system users and their permissions.
   - **Transactions:** Perform deposits, withdrawals, and transfers.
   - **Login Activity Log:** Review login activity records.
   - **Currency Exchange:** Browse currencies, update exchange rates, and calculate conversions.
4. Select the logout option to end the current session.

## Project Purpose

Built to practice Object-Oriented Programming, class design, file persistence, and input validation in C++ through a console-based banking simulation.

---

*Note: Educational simulation only; not intended for real financial operations.*
