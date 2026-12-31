//
// Created by Admin on 31.12.2026.
//

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <string>
#include <termios.h>
#include <unistd.h>
#include <vector>

#include "UI.h"

namespace fs = std::filesystem;
struct termios orig_termios;

UI::UI(Queue directory&) {
    this->directory = directory;
}

int UI::load_env() {
    if (tcgetattr(STDIN_FILENO, &orig_termios) == -1) {
        return 1;
    }
    //make orig == raw durch assosiation
    struct termios raw_termios = orig_termios;
    cfmakeraw(&raw_termios);

    return tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_termios) != -1 ? 0 : 1;
}
void UI::disable_raw_mode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

void UI::load_files() {

}

struct UiEntry {
    fs::path path;
    bool is_dir;
};

int UI::handle_reqeusts() {
    this->load_env();

    const fs::path current_dir = fs::weakly_canonical(fs::current_path());
    const std::vector<std::string> raw_items = this->directory.get_all_items();

    //
    std::vector<UiEntry> entries;
    for (const auto& raw : raw_items) {
        fs::path p(raw);
        std::error_code ec;
        const fs::path norm = fs::weakly_canonical(p, ec);
        const fs::path& target = ec ? p : norm;
        //checks for only current dir
        if (target.parent_path() != current_dir) {
            continue;
        }
        //caragorizes in entries dir und file
        if (fs::is_directory(target, ec)) {
            entries.push_back({target, true});
        } else if (fs::is_regular_file(target, ec)) {
            entries.push_back({target, false});
        }
    }

    std::sort(entries.begin(), entries.end(), [](const UiEntry& a, const UiEntry& b) {
        if (a.is_dir != b.is_dir) return a.is_dir > b.is_dir;
        return a.path.filename() < b.path.filename();
    });

    int selected = 0;
    char c = '\0';

    while (true) {
        std::cout << "\x1b[2J\x1b[H" << "Dir: " << current_dir.string() << "\r\n\r\n";

        if (entries.empty()) {
            std::cout << "(empty)\r\n";
        } else {
            for (int i = 0; i < static_cast<int>(entries.size()); ++i) {
                const auto& item = entries[i];
                const std::string marker = (i == selected) ? "> " : "  ";
                const std::string prefix = item.is_dir ? "/dir " : "     ";
                std::cout << marker << prefix << item.path.filename().string() << "\r\n";
            }
        }

        std::cout << "\r\n[j/k] bewegen  [q] beenden  [Taste: " << c << "]\r\n";
        std::cout.flush();

        if (read(STDIN_FILENO, &c, 1) <= 0) {
            continue;
        }
        if (c == 'q') {
            break;
        }
        if (!entries.empty()) {
            if (c == 'j') {
                selected = (selected + 1) % static_cast<int>(entries.size());
            } else if (c == 'k') {
                selected = (selected - 1 + static_cast<int>(entries.size())) %
                           static_cast<int>(entries.size());
            }
        }
    }

    this->disable_raw_mode();
    return 0;
}
UI::~UI() {}