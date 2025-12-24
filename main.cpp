#include <iostream>
#include <string>
#include <limits> // Required for numeric_limits
#include <thread> // For std::this_thread::sleep_for
#include <chrono> // For std::chrono::seconds

#include "auth.hpp"
#include "market.hpp"
#include "ui.hpp" // Contains clear_screen, pause_screen, get_user_choice, display_* functions

// Function to handle the main application loop after successful login
void run_application(const std::string& username, Market& market) {
    int choice = 0;
    while (choice != 5) { // Option 5 for Logout
        json user_data = get_user_data(username); // Get updated user data
        market.update_market(); // Update market prices
        
        display_dashboard(market, username, user_data); // Display market overview

        std::cout << "\n=================================================\n";
        std::cout << "   Main Menu\n";
        std::cout << "=================================================\n";
        std::cout << "1. View Portfolio\n";
        std::cout << "2. Trade Assets\n";
        std::cout << "3. Analysis & Charts\n";
        std::cout << "4. Refresh Market (Auto-refreshes every 10s)\n";
        std::cout << "5. Logout\n";
        std::cout << "-------------------------------------------------\n";
        std::cout << "Enter your choice: ";

        choice = get_user_choice();

        switch (choice) {
            case 1:
                display_portfolio(user_data, market);
                pause_screen();
                break;
            case 2:
                display_trade_menu(market, username);
                break;
            case 3:
                display_analysis_menu(market);
                break;
            case 4:
                // Market automatically updates, just re-display
                std::cout << "Refreshing market...\n";
                std::this_thread::sleep_for(std::chrono::seconds(1)); // Small delay for effect
                break;
            case 5:
                std::cout << "Logging out. Goodbye, " << username << "!\n";
                pause_screen();
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                pause_screen();
                break;
        }
    }
}

int main() {
    Market market; // Initialize the market
    std::string current_username;

    int choice = 0;
    while (choice != 3) {
        clear_screen();
        std::cout << "=================================================\n";
        std::cout << "   Welcome to the Crypto & Gold Exchange Simulator\n";
        std::cout << "=================================================\n";
        std::cout << "1. Register\n";
        std::cout << "2. Login\n";
        std::cout << "3. Exit\n";
        std::cout << "-------------------------------------------------\n";
        std::cout << "Enter your choice: ";
        
        choice = get_user_choice();

        switch (choice) {
            case 1: {
                std::string username, password;
                std::cout << "--- Register New User ---\n";
                std::cout << "Enter username: ";
                std::getline(std::cin, username);
                std::cout << "Enter password: ";
                std::getline(std::cin, password);

                if (username.empty() || password.empty()) {
                    std::cout << "Username and password cannot be empty.\n";
                } else if (register_user(username, password)) {
                    std::cout << "Registration successful! You can now log in.\n";
                } else {
                    std::cout << "Registration failed. Username may already exist.\n";
                }
                pause_screen();
                break;
            }
            case 2: {
                std::string username, password;
                std::cout << "--- User Login ---\n";
                std::cout << "Enter username: ";
                std::getline(std::cin, username);
                std::cout << "Enter password: ";
                std::getline(std::cin, password);

                if (login_user(username, password)) {
                    current_username = username;
                    std::cout << "Login successful! Welcome, " << current_username << ".\n";
                    pause_screen();
                    run_application(current_username, market); // Enter main application loop
                    choice = 0; // Reset choice to stay in pre-login loop after logout
                } else {
                    std::cout << "Login failed. Please check your username and password.\n";
                    pause_screen();
                }
                break;
            }
            case 3:
                std::cout << "Goodbye!\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                pause_screen();
                break;
        }
    }

    return 0;
}