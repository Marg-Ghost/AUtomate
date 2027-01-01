#include "UI.h"
#include <iostream>
#include <string>
#include <cstddef>

UI::UI() {}
UI::~UI() {}

void UI::init() {
    std::cout << "UI initialized" << std::endl;
}

void UI::deactivate() {
    std::cout << "UI deactivated" << std::endl;
}

int UI::readKey() {
    return -1;
}

void UI::clearScreen() {
    std::cout << "\033[2J\033[H" << std::endl;
}

void UI::printMessage(const std::string& msg) {
    std::cout << msg << std::endl;
}

void UI::printFile(const std::string& filepath) {
    std::cout << filepath << std::endl;
}

void UI::renderBrowser(const BrowserState& state) {
    clearScreen();
    std::cout << "PipeGuard  /work/SyntaxHacks" << std::endl;
    std::cout << "------------------------------------" << std::endl;
 
    // Folders
    for (size_t i = 0; i < state.folders.size(); ++i) {
        const auto& path = state.folders[i];
        bool is_excluded = state.excluded_paths.count(path);
        std::string path_str = path.string();
        bool is_red = (state.hits.count(path_str) && state.hits.at(path_str) == "rot");
        
        if (i == state.selected_index) {
            std::cout << " > \033[7m" << (is_red ? "\033[31m" + path_str + "\033[0m" : path_str) << " \033[0m" 
                  << (is_excluded ? " [ausgeschlossen]" : "") << std::endl;
        } else {
            std::cout << "   " << path_str 
                  << (is_excluded ? " [ausgeschlossen]" : "") << std::endl;
        }
    }
 
    std::cout << "------------------------------------" << std::endl;
 
    // Files
    for (size_t i = 0; i < state.files.size(); ++i) {
        const auto& path = state.files[i];
        bool is_excluded = state.excluded_paths.count(path);
        std::string path_str = path.string();
        bool is_red = (state.hits.count(path_str) && state.hits.at(path_str) == "rot");
 
        if (i == state.selected_index) {
            std::cout << " > \033[7m" << (is_red ? "\033[31m" + path_str + "\033[0m" : path_str) << " \033[0m" 
                  << (is_excluded ? " [ausgeschlossen]" : "") << std::endl;
        } else {
            std::cout << "   " << path_str 
                  << (is_excluded ? " [ausgeschlossen]" : "") << std::endl;
        }
    }
 
    std::cout << "------------------------------------" << std::endl;
    std::cout << "Findings:" << std::endl;
    for (auto const& [file, status] : state.hits) {
        if (status == "rot") {
            std::cout << "\033[31m[CRITICAL]\033[0m " << file << " -> " << status << std::endl;
        } else if (status == "gelb") {
            std::cout << "\033[33m[WARNING]\033[0m " << file << " -> " << status << std::endl;
        }
    }
    std::cout << "------------------------------------" << std::endl;
}
