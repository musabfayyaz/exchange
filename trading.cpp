#include "trading.hpp"
#include "auth.hpp" // For get_user_data
#include <fstream>
#include <iostream>

// --- JSON Data Helpers (duplicated from auth.cpp for simplicity) ---
// In a larger project, these would be in a shared data_access module.

const std::string TRADE_DATA_FILE = "data.json";

// Helper function to read the JSON data from the file
json read_trade_data() {
    std::ifstream file(TRADE_DATA_FILE);
    json data;
    if (file.is_open() && file.peek() != std::ifstream::traits_type::eof()) {
        file >> data;
    }
    return data;
}

// Helper function to write the JSON data to the file
void write_trade_data(const json& data) {
    std::ofstream file(TRADE_DATA_FILE);
    file << data.dump(4); // pretty print with 4 spaces
}


// --- Trading Logic ---

bool buy_asset(const std::string& username, const std::string& asset_symbol, double usd_amount, double price) {
    if (usd_amount <= 0 || price <= 0) return false;

    json all_data = read_trade_data();
    json user_data = all_data["users"][username];

    double current_usd = user_data["balance_usd"];

    if (current_usd < usd_amount) {
        return false; // Insufficient funds
    }

    double asset_quantity = usd_amount / price;

    // Update holdings
    if (!user_data["holdings"].contains(asset_symbol)) {
        user_data["holdings"][asset_symbol] = 0.0;
    }
    user_data["holdings"][asset_symbol] = user_data["holdings"][asset_symbol].get<double>() + asset_quantity;
    
    // Update balance
    user_data["balance_usd"] = current_usd - usd_amount;

    // Save changes
    all_data["users"][username] = user_data;
    write_trade_data(all_data);

    return true;
}

bool sell_asset(const std::string& username, const std::string& asset_symbol, double asset_quantity, double price) {
    if (asset_quantity <= 0 || price <= 0) return false;

    json all_data = read_trade_data();
    json user_data = all_data["users"][username];

    if (!user_data["holdings"].contains(asset_symbol)) {
        return false; // User does not own this asset
    }

    double current_asset_balance = user_data["holdings"][asset_symbol];

    if (current_asset_balance < asset_quantity) {
        return false; // Insufficient asset quantity
    }

    double usd_value = asset_quantity * price;

    // Update holdings
    user_data["holdings"][asset_symbol] = current_asset_balance - asset_quantity;
    if (user_data["holdings"][asset_symbol].get<double>() == 0.0) {
        user_data["holdings"].erase(asset_symbol); // Clean up empty holdings
    }

    // Update balance
    user_data["balance_usd"] = user_data["balance_usd"].get<double>() + usd_value;

    // Save changes
    all_data["users"][username] = user_data;
    write_trade_data(all_data);

    return true;
}