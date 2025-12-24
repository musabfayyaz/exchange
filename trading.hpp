#ifndef TRADING_HPP
#define TRADING_HPP

#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// Executes a buy order for a user
bool buy_asset(const std::string& username, const std::string& asset_symbol, double usd_amount, double price);

// Executes a sell order for a user
bool sell_asset(const std::string& username, const std::string& asset_symbol, double asset_quantity, double price);

#endif // TRADING_HPP