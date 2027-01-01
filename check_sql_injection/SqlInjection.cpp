//
// Created by Admin on 31.12.2026.
//

#include "SqlInjection.h"
#include <algorithm>
#include <regex>
#include <iostream>
#include <filesystem>
#include <fstream>
namespace fs = std::filesystem;

SqlInjection::SqlInjection() {}

bool SqlInjection::hasSql(const std::string& line) const {
    std::string lower = line;
    //convert str to lower
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    //true -> find(native methode) SQL keywords fidnet
    return (lower.find("select") != std::string::npos && lower.find("from") != std::string::npos) ||
           (lower.find("insert into") != std::string::npos) ||
           (lower.find("update") != std::string::npos && lower.find("set") != std::string::npos) ||
           (lower.find("delete from") != std::string::npos);
}

bool SqlInjection::hasClause(const std::string& line) const {
    std::string lower = line;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    //true -> es hat concrete methoden zur spezifizierung nach ausen
    return (lower.find("where") != std::string::npos) ||
           (lower.find("values") != std::string::npos) ||
           (lower.find("set") != std::string::npos);
}

bool SqlInjection::isBuilt(const std::string& line) const {
    //->hat eine Variable im query
    return (line.find("+") != std::string::npos) ||
           (line.find("f\"") != std::string::npos) ||
           (line.find(".format") != std::string::npos) ||
           (line.find("%") != std::string::npos) ||
           (line.find("${") != std::string::npos) ||
           (line.find("sprintf") != std::string::npos) ||
           (line.find("std::format") != std::string::npos);
}

bool SqlInjection::hasUserInput(const std::string& line) const {
    //hat explizites einfügen des users
    return (line.find("request.") != std::string::npos) ||
           (line.find("argv") != std::string::npos) ||
           (line.find("cin") != std::string::npos) ||
           (line.find("input(") != std::string::npos);
}

bool SqlInjection::hasPlaceholder(const std::string& line) const {
    //platz für variable
    return (line.find("?") != std::string::npos) ||
           (line.find("%s") != std::string::npos);
}

int SqlInjection::riskScore(const std::string& line) const {
    if (line.empty()) return 0;
    //filter raus nicht execute code
    std::string trimmed = line;
    if (trimmed.find("//") == 0 || trimmed.find("#") == 0 || trimmed.find("--") == 0) {
        return 0;
    }

    if (!hasSql(line)) return 0;

    int score = 0;
    if (hasClause(line)) score += 1;
    if (isBuilt(line)) score += 4;
    if (hasUserInput(line)) score += 2;
    if (hasPlaceholder(line)) score -= 3;

    return score;
}

//this:
// dir_files = die Que
// findings die letzte List
// hits the findings hashmap
void SqlInjection::check_sql_injection() {
    while (!(dir_files.isEmpty())) {
        std::string file_dir = dir_files.dequeue();
        fs::path file_path(file_dir);
        std::ifstream inside(file_path);
        std::string line;
        int line_no = 0;
        while (std::getline(inside, line)) {
             int score = riskScore(line);
             if (score >= 7) {
                 findings.push_back({line, score, "rot"});
                 hits[line] = "rot";
             } else if (score >= 5) {
                 findings.push_back({line, score, "gelb"});
                 hits[line] = "gelb";
            }
         }
    }
}

SqlInjection::~SqlInjection() {}