#include "UI.h"
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>

UI::UI() {
    init_resource_root();
}

UI::~UI() {}

void UI::init() {
    struct termios orig;
    if (tcgetattr(STDIN_FILENO, &orig) == 0) {
        struct termios raw = orig;
        raw.c_lflag &= ~(ECHO | ICANON);
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    }
}

void UI::deactivate() {
    struct termios orig;
    if (tcgetattr(STDIN_FILENO, &orig) == 0) {
        struct termios raw = orig;
        raw.c_lflag |= (ECHO | ICANON);
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    }
}

void UI::clearScreen() {
    printf("\033[H\033[J");
}

void UI::printFile(const std::string& filepath) {
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) == NULL) return;
    if (chdir(resource_root) != 0) return;
    FILE *file = fopen(filepath.c_str(), "r");
    if (file) {
        char buffer[512];
        while (fgets(buffer, sizeof(buffer), file)) {
            fputs(buffer, stderr);
        }
        fclose(file);
    }
    chdir(cwd);
}

void UI::init_resource_root() {
    char exe_path[PATH_MAX];
    ssize_t len = readlink("/proc/self/exe", exe_path, sizeof(exe_path) - 1);
    if (len == -1) {
        strcpy(resource_root, ".");
    } else {
        exe_path[len] = '\0';
        strncpy(resource_root, dirname(exe_path), PATH_MAX - 1);
    }
}

int UI::init_desktop(StateManager& state, 
                      char* action_out, 
                      char* editor_out, 
                      char* newname_out) {
    int selected_index = 0;
    std::vector<Entry> items = state.visible();
    int total_count = items.size();
    
    if (total_count == 0) return -1;

    std::vector<std::string> editorlist = {"nano", "vim"};
    int current_editor = 0;

    while (true) {
        clearScreen();
        
        fprintf(stderr, "PipeGuard  Current Dir: %s\n", resource_root);
        fprintf(stderr, "------------------------------------\n");

        for (int i = 0; i < total_count; ++i) {
            const auto& item = items[i];
            std::string status = "";
            if (item.isDir && state.isExcluded(item)) {
                status = " [ausgeschlossen]";
            }

            if (i == selected_index) {
                fprintf(stderr, " > \033[7m %s%s \033[0m\n", item.path.c_str(), status.c_str());
            } else {
                fprintf(stderr, "   %s%s\n", item.path.c_str(), status.c_str());
            }
        }
        
        fprintf(stderr, "------------------------------------\n");
        fprintf(stderr, "Editor : \033[7m %s \033[0m\n", editorlist[current_editor].c_str());
        fprintf(stderr, "Controls: Arrows=Nav, Enter=Enter, Left=Back, x=Toggle, q=Quit\n");

        char c;
        if (read(STDIN_FILENO, &c, 1) <= 0) break;

        if (c == 'q' || c == 'Q') {
            selected_index = -1;
            break;
        }
        if (c == '\n' || c == '\r') {
            *action_out = 'O';
            strcpy(editor_out, editorlist[current_editor].c_str());
            break;
        }
        if (c == 'x' || c == 'X') {
            state.toggle(selected_index);
            // Refresh items after toggle
            items = state.visible();
            total_count = items.size();
            continue;
        }
        if (c == 'a' || c == 'A') {
            *action_out = 'A';
            printf("Enter file name: ");
            fgets(newname_out, 100, stdin);
            newname_out[strcspn(newname_out, "\n")] = '\0';
            break;
        }
    
        if (c == '\033') {
            char key_queue[3];
            if (read(STDIN_FILENO, &key_queue[0], 1) > 0 && read(STDIN_FILENO, &key_queue[1], 1) > 0) {
                if (key_queue[0] == '[') {
                    if (key_queue[1] == 'A') {
                        selected_index = (selected_index - 1 + total_count) % total_count;
                    } else if (key_queue[1] == 'B') {
                        selected_index = (selected_index + 1) % total_count;
                    } else if (key_queue[1] == 'D') {
                        state.back();
                        items = state.visible();
                        total_count = items.size();
                        selected_index = 0;
                    }
                }
            }
        }
    }
    return selected_index;
}
