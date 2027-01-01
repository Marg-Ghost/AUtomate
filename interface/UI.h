#pragma once

#include <vector>
#include <string>
#include <filesystem>
#include <set>
#include <termios.h>
#include <iostream>
#include <unordered_map>

namespace fs = std::filesystem;

class UI {
public:
    UI();
    ~UI();

    void init();
    void deactivate();
    
    int readKey(); // Returns key code, -1 for timeout/error
    void clearScreen();
    void printMessage(const std::string& msg);
    void printFile(const std::string& filepath);
    
    struct BrowserState {
        std::vector<fs::path> folders;
        std::vector<fs::path> files;
        std::vector<fs::path> hidden_folders;
        std::set<fs::path> excluded_paths;
        int selected_index = 0;
        std::unordered_map<std::string, std::string> hits;
    };

    void renderBrowser(const BrowserState& state);
};

