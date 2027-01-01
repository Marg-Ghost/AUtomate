#include <iostream>
#include <string>

// High risk SQL injection
void unsafeQuery() {
    std::string userInput = "100; DROP TABLE users;--";
    std::string query = "SELECT * FROM users WHERE id = " + userInput;
    std::cout << "Executing: " << query << std::endl;
}

// Medium risk SQL injection
void semiUnsafeQuery() {
    std::string username = "admin' OR '1'='1";
    std::string query = "SELECT * FROM accounts WHERE username = '" + username + "';";
    std::cout << "Executing: " << query << std::endl;
}

// Safe query
void safeQuery() {
    int userId = 100;
    std::string query = "SELECT * FROM users WHERE id = ?";
    std::cout << "Executing: " << query << " with parameter " << userId << std::endl;
}
