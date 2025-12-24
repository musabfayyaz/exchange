#ifndef UI_HPP
#define UI_HPP

#include "market.hpp"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// --- UI Display Functions ---

// Displays the main market overview dashboard
void display_dashboard(const Market& market, const std::string& username, const json& user_data);

// Displays the user's current portfolio
void display_portfolio(const json& user_data, const Market& market);

// Displays the trading interface
void display_trade_menu(const Market& market, const std::string& username);

// Displays the analysis and charting menu
void display_analysis_menu(Market& market);

// Draws an ASCII chart for asset price history
void draw_price_chart(const std::string& asset_name, const std::vector<double>& history);


// --- Helper Functions ---

// Clears the console screen
void clear_screen();

// Pauses execution and waits for user to press Enter
void pause_screen();

// Gets a choice from the user safely
int get_user_choice();

#endif // UI_HPP