#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <set>
#include <unordered_map>
#include "UI.h"
#include "StateManager.h"

namespace fs = std::filesystem;

int main() {
    StateManager state;
    UI ui;

    // 1. Initialize State
    state.set_root(fs::current_path().string());
    state.add_exclusion(".git");
    state.add_exclusion(".vscode");

    // 2. Populate Master Queue (Initial State)
    state.populate_master_queue(".", "initial");

    // 3. UI Interaction
    char action_out = 0;
    char editor_out[16] = "nano";
    char newname[100] = "";

    ui.init();
    ui.deactivate();

    // Start the UI loop using StateManager
    ui.init_desktop(state, &action_out, editor_out, newname);

    if (action_out == 'O') {
        // Handle 'Open' logic
        std::cout << "Opening file with " << editor_out << "..." << std::endl;
    } else if (action_out == 'A') {
        // Handle 'Add' logic
        std::cout << "Adding new file: " << newname << std::endl;
    } else if (action_out == 'D') {
        // Handle 'Delete' logic
        std::cout << "Deleting selected item..." << std::endl;
    }

    ui.deactivate(); // Ensure terminal is restored (though deactivate is called again for cleanup)
    return 0;
}