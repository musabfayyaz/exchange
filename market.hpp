#ifndef MARKET_HPP
#define MARKET_HPP

#include <string>
#include <vector>
#include <map>

// Represents a single asset in the market
struct MarketAsset {
    std::string name;
    double price;
    double change_24h;
    std::string trend; // "▲" or "▼"
};

// Represents the entire market state
class Market {
public:
    Market(); // Constructor to initialize assets
    void update_market(); // Function to simulate price changes
    const std::vector<MarketAsset>& get_assets() const;
    std::vector<double> get_price_history(const std::string& asset_name);
    std::string get_technical_analysis(const std::string& asset_name);

private:
    std::vector<MarketAsset> assets;
    std::map<std::string, std::vector<double>> price_history;

    void initialize_assets();
};

#endif // MARKET_HPP