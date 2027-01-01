#pragma once
#include <vector>
#include <string>
#include <filesystem>
#include <iostream>
#include <termios.h>
#include <unistd.h>
#include <string.h>
#include <limits.h>
#include <libgen.h>
#include "StateManager.h"

namespace fs = std::filesystem;

class UI {
public:
    UI();
    ~UI();

    void init();
    void deactivate();
    void clearScreen();
    void printFile(const std::string& filepath);

    int init_desktop(StateManager& state, 
                      char* action_out, 
                      char* editor_out, 
                      char* newname_out);

private:
    char resource_root[PATH_MAX];
    void init_resource_root();
};