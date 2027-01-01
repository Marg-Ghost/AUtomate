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
    StateManager StateM = StateManager(fs::current_path().string());
    UI ui;


    // 2. Populate Master Queue (Initial StateM)
    StateM.populate_master_queue();

    // 3. Mode Selection
    char mode[32];
    while (true) {
        printf("||Modes: 'Sec' | 'Automate' | 'Full' | 'quit'\n");
        if (scanf("%s", mode) != 1) break;
        std::string m(mode);
        if (m == "Sec" || m == "Automate" || m == "Full") {
            break;
        } else if (m == "quit") {
            return 0;
        } else {
            printf("||Invalid Input!\n");
        }
    }
    printf("||Selected Mode: %s\n", mode);

    // 4. UI Interaction
    char action_out = 0;
    char editor_out[16] = "nano";
    char newname[100] = "";

    ui.init();
    ui.deactivate();

    // Start the UI loop using StateManager
    ui.init_desktop(StateM, &action_out, editor_out, newname);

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

    // Finalize execution based on selected mode
    std::string selected_mode(mode);
    if (selected_mode == "Sec" || selected_mode == "Full") {
        std::cout << "Running Security Scan..." << std::endl;
        // TODO: Trigger security scan modules here
    }
    if (selected_mode == "Automate" || selected_mode == "Full") {
        std::cout << "Running Automation..." << std::endl;
        // TODO: Trigger automation modules here
    }

    ui.deactivate();
    return 0;
}