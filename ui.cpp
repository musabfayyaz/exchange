#include "ui.hpp"
#include "trading.hpp" // For access to buy/sell logic
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <limits>

// The Tabulate header
#include <tabulate/table.hpp>

using namespace tabulate;

// --- Helper Functions ---

void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause_screen() {
    std::cout << "\nPress Enter to continue...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

int get_user_choice() {
    std::string line;
    if (!std::getline(std::cin, line)) {
        return -1; // EOF or error
    }

    try {
        return std::stoi(line);
    } catch (const std::exception& e) {
        return 0; // Invalid input, will be handled as default case
    }
}


// --- UI Display Functions ---

void display_dashboard(const Market& market, const std::string& username, const json& user_data) {
    clear_screen();
    
    double portfolio_value = user_data["balance_usd"];
    for (const auto& item : user_data["holdings"].items()) {
        for (const auto& asset : market.get_assets()) {
            if (asset.name.find(item.key()) != std::string::npos) {
                portfolio_value += item.value().get<double>() * asset.price;
                break;
            }
        }
    }

    std::cout << "================== Crypto & Gold Exchange Simulator ==================\n";
    std::cout << "USER: " << username 
              << " | PORTFOLIO VALUE: $" << std::fixed << std::setprecision(2) << portfolio_value
              << "\n--------------------------------------------------------------------\n";

    Table market_table;
    market_table.add_row({"Asset Name", "Current Price", "24h Change %", "Trend"});

    for (const auto& asset : market.get_assets()) {
        std::string change_str = std::to_string(asset.change_24h);
        change_str = change_str.substr(0, change_str.find(".") + 3);

        market_table.add_row({
            asset.name,
            "$" + std::to_string(asset.price),
            change_str + "%",
            asset.trend
        });
    }

    // --- Formatting and Coloring ---
    market_table.format()
        .font_style({FontStyle::bold})
        .border_top("─")
        .border_bottom("─")
        .border_left("│")
        .border_right("│")
        .corner("o");

    market_table[0].format() // Header
        .font_color(Color::yellow)
        .font_align(FontAlign::center);

    for (size_t i = 1; i <= market.get_assets().size(); ++i) {
        market_table[i][2].format() // 24h Change column
            .font_color(market.get_assets()[i-1].change_24h >= 0 ? Color::green : Color::red);
        market_table[i][3].format() // Trend column
            .font_color(market.get_assets()[i-1].change_24h >= 0 ? Color::green : Color::red);
    }

    std::cout << market_table << std::endl;
}

void display_portfolio(const json& user_data, const Market& market) {
    clear_screen();
    Table portfolio_table;
    portfolio_table.format().font_style({FontStyle::bold});
    portfolio_table.add_row({"Asset", "Holdings", "Current Value (USD)"});
    
    portfolio_table.add_row({"Cash (USD)", "", "$" + user_data["balance_usd"].dump()});

    double total_value = user_data["balance_usd"];

    if (user_data["holdings"].is_object()) {
        for (auto& [asset_symbol, quantity] : user_data["holdings"].items()) {
            double current_price = 0.0;
            for(const auto& market_asset : market.get_assets()){
                if(market_asset.name.find(asset_symbol) != std::string::npos){
                    current_price = market_asset.price;
                    break;
                }
            }
            double value = quantity.get<double>() * current_price;
            total_value += value;
            portfolio_table.add_row({asset_symbol, quantity.dump(), "$" + std::to_string(value)});
        }
    }
    
    std::cout << "--- Your Portfolio ---\n";
    std::cout << portfolio_table << std::endl;
    std::cout << "Total Portfolio Value: $" << std::fixed << std::setprecision(2) << total_value << std::endl;
}

void draw_price_chart(const std::string& asset_name, const std::vector<double>& history) {
    clear_screen();
    std::cout << "--- Price History Chart for " << asset_name << " (Last 30 Days) ---\n";

    if (history.empty()) {
        std::cout << "No historical data available.\n";
        return;
    }

    const int width = 60;
    const int height = 15;
    
    double min_price = *std::min_element(history.begin(), history.end());
    double max_price = *std::max_element(history.begin(), history.end());
    double price_range = max_price - min_price;

    if (price_range == 0) price_range = 1;

    std::vector<std::string> chart(height, std::string(width, ' '));

    for (int i = 0; i < width; ++i) {
        int history_index = static_cast<int>((static_cast<double>(i) / (width - 1)) * (history.size() - 1));
        double price = history[history_index];
        int y = static_cast<int>(((price - min_price) / price_range) * (height - 1));
        chart[height - 1 - y][i] = '*';
    }

    // Add axes
    std::cout << std::fixed << std::setprecision(2);
    for (int y = height - 1; y >= 0; --y) {
        double label = min_price + (static_cast<double>(y) / (height - 1)) * price_range;
        std::cout << std::setw(10) << label << " | " << chart[y] << std::endl;
    }
    std::cout << std::string(12, ' ') << std::string(width, '-') << std::endl;
    std::cout << "      (Past) " << std::string(width - 20, ' ') << " (Present)\n";
}


void display_analysis_menu(Market& market) {
    clear_screen();
    const auto& assets = market.get_assets();
    std::cout << "--- Analysis & Charting ---\n";
    for (size_t i = 0; i < assets.size(); ++i) {
        std::cout << i + 1 << ". " << assets[i].name << std::endl;
    }
    std::cout << assets.size() + 1 << ". Back to Main Menu\n";
    std::cout << "---------------------------\n";
    std::cout << "Select an asset to analyze: ";

    int choice = get_user_choice();
    if (choice > 0 && choice <= static_cast<int>(assets.size())) {
        const auto& asset = assets[choice - 1];
        
        while(true) {
            clear_screen();
            std::cout << "--- Analysis for " << asset.name << " ---\n";
            std::cout << "1. View Price Chart\n";
            std::cout << "2. Generate AI Technical Analysis Report\n";
            std::cout << "3. Back\n";
            std::cout << "Your choice: ";
            
            int analysis_choice = get_user_choice();
            if (analysis_choice == 1) {
                draw_price_chart(asset.name, market.get_price_history(asset.name));
                pause_screen();
            } else if (analysis_choice == 2) {
                clear_screen();
                std::cout << market.get_technical_analysis(asset.name);
                pause_screen();
            } else if (analysis_choice == 3) {
                break;
            } else {
                std::cout << "Invalid choice.\n";
                pause_screen();
            }
        }
    }
}

void display_trade_menu(const Market& market, const std::string& username) {
    clear_screen();
    const auto& assets = market.get_assets();
    std::cout << "--- Trade Assets ---\n";
    for (size_t i = 0; i < assets.size(); ++i) {
        std::cout << i + 1 << ". " << assets[i].name << std::endl;
    }
    std::cout << assets.size() + 1 << ". Back to Main Menu\n";
    std::cout << "---------------------\n";
    std::cout << "Select an asset to trade: ";

    int choice = get_user_choice();
    if (choice > 0 && choice <= static_cast<int>(assets.size())) {
        const auto& asset = assets[choice - 1];
        std::string asset_symbol = asset.name.substr(asset.name.find("(") + 1, 3);
        
        std::cout << "1. Buy " << asset_symbol << "\n";
        std::cout << "2. Sell " << asset_symbol << "\n";
        std::cout << "Your choice: ";
        int trade_choice = get_user_choice();
        
        std::cout << "Enter amount (in " << (trade_choice == 1 ? "USD" : asset_symbol) << "): ";
        std::string amount_str;
        std::getline(std::cin, amount_str);
        double amount = 0;
        try {
            amount = std::stod(amount_str);
        } catch(const std::exception& e) {
            std::cout << "Invalid amount.\n";
            pause_screen();
            return;
        }

        bool result = false;
        if (trade_choice == 1) {
            result = buy_asset(username, asset_symbol, amount, asset.price);
        } else if (trade_choice == 2) {
            result = sell_asset(username, asset_symbol, amount, asset.price);
        }

        if (result) {
            std::cout << "Trade executed successfully!\n";
        } else {
            std::cout << "Trade failed. Check your balance and holdings.\n";
        }
        pause_screen();
    }
}