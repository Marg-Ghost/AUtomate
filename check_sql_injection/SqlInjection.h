//
// Created by Admin on 31.12.2026.
//

#ifndef SYNTAXHACKS_SQLINJECTION_H
#define SYNTAXHACKS_SQLINJECTION_H

#include <unordered_map>
#include <vector>
#include "../global_def/Queue.h"

class SqlInjection {
private:
    struct Finding {
        std::string line;
        int score;
        std::string severity;
    };
    std::vector<Finding> findings;
    std::unordered_map<std::string, std::string> hits;
    Queue dir_files;

    bool hasSql(const std::string& line) const;
    bool hasClause(const std::string& line) const;
    bool isBuilt(const std::string& line) const;
    bool hasUserInput(const std::string& line) const;
    bool hasPlaceholder(const std::string& line) const;
    int riskScore(const std::string& line) const;

public:
    SqlInjection();
    void check_sql_injection();
    ~SqlInjection();
    std::vector<Finding> getFindings() const { return findings; }
};

#endif //SYNTAXHACKS_SQLINJECTION_H
