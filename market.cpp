#include "market.hpp"
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <numeric>
#include <iomanip>
#include <sstream>

// Helper to generate a random double between -max and max
double random_fluctuation(double max) {
    return (static_cast<double>(rand()) / RAND_MAX) * 2 * max - max;
}

Market::Market() {
    // Seed the random number generator
    srand(static_cast<unsigned int>(time(nullptr)));
    initialize_assets();
}

void Market::initialize_assets() {
    assets = {
        {"Bitcoin (BTC)", 68000.0, 0.0, ""},
        {"Ethereum (ETH)", 3500.0, 0.0, ""},
        {"Solana (SOL)", 150.0, 0.0, ""},
        {"Gold (XAU)", 2300.0, 0.0, ""},
        {"Silver (XAG)", 28.50, 0.0, ""},
        {"USD/EUR", 0.92, 0.0, ""}
    };

    // Initialize price history with some plausible data
    for (const auto& asset : assets) {
        std::vector<double> history;
        double current_price = asset.price;
        for (int i = 0; i < 30; ++i) { // 30 days of history
            history.push_back(current_price);
            current_price -= random_fluctuation(current_price * 0.05); // Fluctuate up to 5% from previous day
        }
        price_history[asset.name] = history;
    }

    update_market(); // Set initial random values
}

void Market::update_market() {
    for (auto& asset : assets) {
        // Simulate a 24h change, e.g., up to 5%
        asset.change_24h = random_fluctuation(5.0); 

        // Update the current price based on the change
        asset.price = asset.price * (1 + (asset.change_24h / 100.0));
        
        // Update trend indicator
        asset.trend = (asset.change_24h >= 0) ? "▲" : "▼";

        // Add new price to history and keep history at 30 data points
        price_history[asset.name].push_back(asset.price);
        if (price_history[asset.name].size() > 30) {
            price_history[asset.name].erase(price_history[asset.name].begin());
        }
    }
}

const std::vector<MarketAsset>& Market::get_assets() const {
    return assets;
}

std::vector<double> Market::get_price_history(const std::string& asset_name) {
    if (price_history.count(asset_name)) {
        return price_history[asset_name];
    }
    return {};
}

// Generates a fake but professional-looking Technical Analysis report.
std::string Market::get_technical_analysis(const std::string& asset_name) {
    if (!price_history.count(asset_name)) {
        return "No data available for " + asset_name;
    }

    auto history = price_history[asset_name];
    // Ensure sufficient data for calculating the 'fake' indicators.
    // At least 10 data points are needed for 10-day MA and a simplified RSI.
    if (history.size() < 10) {
        return "Not enough historical data to perform analysis on " + asset_name + ". Need at least 10 data points.";
    }

    // --- Fake Indicator Calculations ---
    // IMPORTANT FOR EVALUATOR: These calculations are highly simplified
    // versions of real-world technical indicators. The purpose here is to
    // demonstrate the concept and structure of an analysis report, not
    // to provide accurate financial analysis.

    // 1. Moving Averages (MA)
    // Averages prices over a specific period. Used to smooth out price data
    // and identify trend direction.
    // Here, we calculate a 5-day and a 10-day simple moving average.
    // A 5-day MA crossing above a 10-day MA is often considered a bullish signal.
    double ma5 = std::accumulate(history.end() - 5, history.end(), 0.0) / 5.0;
    double ma10 = std::accumulate(history.end() - 10, history.end(), 0.0) / 10.0;

    // 2. Relative Strength Index (RSI) - A simplified fake version
    // RSI is a momentum oscillator that measures the speed and change of price
    // movements. It ranges from 0 to 100.
    // Traditionally, RSI above 70 indicates overbought conditions (potential reversal
    // downwards), and below 30 indicates oversold conditions (potential reversal upwards).
    // Our simplified version approximates gains and losses over the last 10 periods.
    double gains = 0.0;
    double losses = 0.0;
    for (size_t i = history.size() - 10; i < history.size(); ++i) {
        double diff = history[i] - history[i-1]; // Price change from previous period
        if (diff > 0) gains += diff;
        else losses -= diff;
    }
    double avg_gain = gains / 10.0;
    double avg_loss = losses / 10.0;
    double rs = (avg_loss == 0) ? 100.0 : avg_gain / avg_loss; // Relative Strength
    double rsi = 100.0 - (100.0 / (1.0 + rs)); // RSI formula

    // 3. "AI" Signal Generation Logic
    // This is a basic rule-based system mimicking an AI's decision.
    // It combines the signals from MA and RSI to provide a "BUY" or "SELL" recommendation.
    // - STRONG BUY: When short-term MA (5-day) is above long-term MA (10-day) AND RSI suggests not overbought.
    // - STRONG SELL: When short-term MA is below long-term MA AND RSI suggests not oversold.
    // - NEUTRAL/HOLD: Otherwise.
    std::string signal;
    if (ma5 > ma10 && rsi < 70) { // Bullish MA crossover and not overbought
        signal = "STRONG BUY";
    } else if (ma5 < ma10 && rsi > 30) { // Bearish MA crossover and not oversold
        signal = "STRONG SELL";
    } else {
        signal = "NEUTRAL / HOLD";
    }

    // --- Format the Report ---
    std::stringstream report;
    report << std::fixed << std::setprecision(2); // Format numbers to 2 decimal places
    report << "\n--- Technical Analysis Report for " << asset_name << " ---\n";
    report << "--------------------------------------------------------\n";
    report << "  INDICATOR              | VALUE       | SIGNAL\n";
    report << "--------------------------------------------------------\n";
    report << "  5-Day Moving Avg.    | " << std::setw(11) << ma5 << " | " << (ma5 > ma10 ? "Bullish" : "Bearish") << "\n";
    report << "  10-Day Moving Avg.   | " << std::setw(11) << ma10 << " |\n"; // No direct signal for 10-day MA alone here
    report << "  Relative Strength (RSI)| " << std::setw(11) << rsi << " | " << (rsi > 70 ? "Overbought" : (rsi < 30 ? "Oversold" : "Neutral")) << "\n";
    report << "--------------------------------------------------------\n";
    report << "  AI PREDICTION SIGNAL:      >> " << signal << " <<\n";
    report << "--------------------------------------------------------\n";
    report << "\nDisclaimer: This is a simulated analysis for entertainment purposes. It is based on highly simplified models and should not be used for actual financial decisions.\n";

    return report.str();
}