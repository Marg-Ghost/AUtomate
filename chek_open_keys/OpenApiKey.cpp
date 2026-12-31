#include "OpenApiKey.h"
#include <fstream>
#include <sstream>
#include <iostream>

namespace fs = std::filesystem;

OpenApiKey::OpenApiKey(Queue q, const std::string& keywords_path) : dir_files(q) {
    errorList.load_from_file(keywords_path);
}

void OpenApiKey::check_que() {
    while (!dir_files.isEmpty()) {
        std::string path_str = dir_files.dequeue();
        if (path_str.ends_with(".env")) {
            continue;
        }
        fs::path path(path_str);
        
        if (fs::exists(path)) {
            std::ifstream file(path);
            std::string line;
            int line_num = 1;
            while (std::getline(file, line)) {
                std::string keyword = errorList.find(line);
                if (!keyword.empty()) {
                    hits[path.string() + " : l." + std::to_string(line_num)] = keyword;
                    break;
                }
                line_num++;
            }
        }
    }
}

OpenApiKey::~OpenApiKey() {}

std::unordered_map<std::string, std::string> OpenApiKey::get_hits() {
    return hits;
}