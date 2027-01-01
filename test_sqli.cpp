#include <iostream>
#include <string>
#include <vector>
#include "check_sql_injection/SqlInjection.h"

int main() {
    SqlInjection scanner;
    
    // Use std::string explicitly to avoid literal addition issues
    std::string vulnerable = std::string("SELECT * FROM users WHERE id = ") + "100; DROP TABLE users;--";
    std::string safe = "SELECT * FROM users WHERE id = ?";
    
    std::cout << "Vulnerable score: " << scanner.riskScore(vulnerable) << std::endl;
    std::cout << "Safe score: " << scanner.riskScore(safe) << std::endl;
    
    return 0;
}
