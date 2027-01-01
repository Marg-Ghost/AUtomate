#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <set>
#include <unordered_map>
#include "UI.h"
#include "../global_def/Reader.h"
#include "../check_sql_injection/SqlInjection.h"

namespace fs = std::filesystem;

UI::BrowserState populateState(Reader* reader) {
    UI::BrowserState state;
    
    // This is a placeholder. In a real app, we'd populate folders/files from the reader.
    // For now, we'll just add the test file.
    state.files.push_back("/work/SyntaxHacks/SqlVulnerabilities.cpp");
    state.folders.push_back("/work/SyntaxHacks/check_sql_injection");

    SqlInjection scanner;
    scanner.check_sql_injection();
    state.hits = scanner.getHits();

    return state;
}

void narrow_field(Reader* reader) {
    UI ui;
    ui.init();

    UI::BrowserState state = populateState(reader);
    bool running = true;

    ui.renderBrowser(state);

    while (running) {
        int key = ui.readKey();

        if (key == -1) continue;

        if (key == 'q') {
            running = false;
        } else if (key == 1001) { // Up
            if (state.selected_index > 0) {
                state.selected_index--;
            }
            ui.renderBrowser(state);
        } else if (key == 1002) { // Down
            size_t total = state.folders.size() + state.files.size();
            if (state.selected_index < static_cast<int>(total) - 1) {
                state.selected_index++;
            }
            ui.renderBrowser(state);
        } else if (key == 'x') {
            fs::path current_path;
            if (state.selected_index < state.folders.size()) {
                current_path = state.folders[state.selected_index];
            } else if (state.selected_index < state.folders.size() + state.files.size()) {
                current_path = state.files[state.selected_index - state.folders.size()];
            }

            if (state.excluded_paths.count(current_path)) {
                state.excluded_paths.erase(current_path);
            } else {
                state.excluded_paths.insert(current_path);
            }
            ui.renderBrowser(state);
        } else if (key == 10) { // Enter
            running = false;
        }
    }
}

int main() {
    std::string a = "C:\\Users\\Admin\\workspace\\SyntaxHacks";
    Reader reader("/work/SyntaxHacks");
    narrow_field(&reader);
    return 0;
}
