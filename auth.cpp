#include "auth.hpp"
#include <iostream>
#include <fstream>
#include <string>

const std::string DATA_FILE = "data.json";

// Helper function to read the JSON data from the file
json read_data() {
    std::ifstream file(DATA_FILE);
    json data;
    if (file.is_open() && file.peek() != std::ifstream::traits_type::eof()) {
        file >> data;
    } else {
        // If the file doesn't exist or is empty, initialize with an empty "users" object
        data = json{{"users", json::object()}};
    }
    return data;
}

// Helper function to write the JSON data to the file
void write_data(const json& data) {
    std::ofstream file(DATA_FILE);
    file << data.dump(4); // pretty print with 4 spaces
}

// Check if a user already exists
bool user_exists(const std::string& username) {
    json data = read_data();
    return data["users"].contains(username);
}

// Register a new user
bool register_user(const std::string& username, const std::string& password) {
    if (user_exists(username)) {
        return false; // User already exists
    }

    json data = read_data();
    data["users"][username] = {
        {"password", password},
        {"balance_usd", 10000.0},
        {"holdings", json::object()}
    };

    write_data(data);
    return true;
}

// Log in an existing user
bool login_user(const std::string& username, const std::string& password) {
    if (!user_exists(username)) {
        return false; // User does not exist
    }

    json data = read_data();
    return data["users"][username]["password"] == password;
}

// Get all data for a specific user
json get_user_data(const std::string& username) {
    json data = read_data();
    if (data["users"].contains(username)) {
        return data["users"][username];
    }
    return nullptr;
}