#ifndef AUTH_HPP
#define AUTH_HPP

#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// Functions for user authentication
bool user_exists(const std::string& username);
bool register_user(const std::string& username, const std::string& password);
bool login_user(const std::string& username, const std::string& password);
json get_user_data(const std::string& username);

#endif // AUTH_HPP