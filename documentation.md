# Crypto Exchange Simulator Documentation

This document provides a comprehensive overview of the Crypto Exchange Simulator project, its structure, and the interaction between its different components.

## Project Structure

The project is organized into several files, each responsible for a specific part of the application's functionality:

-   `main.cpp`: The main entry point of the application. It handles the user interface flow and calls functions from other modules.
-   `auth.hpp` / `auth.cpp`: Manages user authentication, including registration, login, and user data management.
-   `market.hpp` / `market.cpp`: Simulates the cryptocurrency market, including price fluctuations and technical analysis.
-   `trading.hpp` / `trading.cpp`: Handles the buying and selling of assets.
-   `ui.hpp` / `ui.cpp`: Responsible for displaying the user interface and handling user input.
-   `data.json`: A JSON file that stores user data, such as usernames, passwords, balances, and asset holdings.
-   `include/`: This directory contains header-only libraries.
    -   `tabulate/`: A header-only library for creating formatted tables in the console.
    -   `nlohmann/`: A header-only library for working with JSON data.

## How the Files Interact

The application follows a modular design, where each file has a specific responsibility. The interaction between the files can be summarized as follows:

1.  **`main.cpp`** is the orchestrator. It initializes the `Market` object and handles the main application loop. It calls functions from `ui.hpp` to display menus and get user input. Based on the user's choice, it calls functions from `auth.hpp`, `trading.hpp`, or `ui.hpp`.

2.  **`ui.hpp` / `ui.cpp`** is the presentation layer. It's responsible for everything the user sees. It uses the `tabulate` library to display data in a clean and organized way. It calls functions from `trading.hpp` to execute trades and from `market.hpp` to get market data and technical analysis.

3.  **`auth.hpp` / `auth.cpp`** is the authentication and user data layer. It reads and writes user data to `data.json` using the `nlohmann/json` library. It provides functions for registering new users, logging in existing users, and retrieving user data.

4.  **`market.hpp` / `market.cpp`** is the market simulation layer. It simulates the price fluctuations of different assets and provides functions for getting market data, price history, and technical analysis.

5.  **`trading.hpp` / `trading.cpp`** is the trading layer. It provides functions for buying and selling assets. It updates the user's data in `data.json` after a trade.

## The Role of Libraries

### `nlohmann/json`

The `nlohmann/json` library is used for working with JSON data. It provides a simple and intuitive way to parse, create, and manipulate JSON objects. In this project, it's used in the following files:

-   **`auth.cpp`**: To read and write user data from/to `data.json`.
-   **`trading.cpp`**: To read and write user data from/to `data.json`.
-   **`ui.cpp`**: To parse and display user data.

The `data.json` file has the following structure:

```json
{
    "users": {
        "username": {
            "password": "user_password",
            "balance_usd": 10000.0,
            "holdings": {
                "BTC": 0.5,
                "ETH": 2.0
            }
        }
    }
}
```

-   The root object has a single key, `users`.
-   The `users` object contains a key for each registered user.
-   Each user object has a `password`, `balance_usd`, and `holdings`.
-   The `holdings` object contains a key for each asset the user owns, with the value being the amount of that asset.

### `tabulate`

The `tabulate` library is a header-only library for creating formatted tables in the console. It's used in `ui.cpp` to display the market dashboard and the user's portfolio in a clean and readable format.

## How it All Works Together: A Walkthrough

1.  When the application starts, the `main` function in `main.cpp` is executed.
2.  The user is presented with a login/register menu.
3.  If the user chooses to register, the `register_user` function in `auth.cpp` is called. A new user is added to `data.json`.
4.  If the user chooses to login, the `login_user` function in `auth.cpp` is called to verify the credentials.
5.  Once logged in, the `run_application` function in `main.cpp` is called.
6.  The `run_application` function enters a loop, where it first calls `market.update_market()` to simulate price changes.
7.  Then, it calls `display_dashboard` in `ui.cpp` to show the main dashboard. The dashboard displays the current market data, which it gets from the `Market` object.
8.  The user can then choose from various options, such as viewing their portfolio, trading, or getting technical analysis.
9.  If the user chooses to trade, the `display_trade_menu` in `ui.cpp` is called. This function gets the user's input and then calls `buy_asset` or `sell_asset` in `trading.cpp`.
10. The `buy_asset` and `sell_asset` functions update the user's `balance_usd` and `holdings` in `data.json`.
11. If the user chooses to view analysis, `display_analysis_menu` in `ui.cpp` is called, which in turn can call `draw_price_chart` or `get_technical_analysis`.

This modular design makes the code easy to understand, maintain, and extend. Each part of the application is self-contained and has a clear responsibility.
