//
// Created by Admin on 31.12.2026.
//

#ifndef SYNTAXHACKS_UI_H
#define SYNTAXHACKS_UI_H

#include "../global_def/Queue.h"

class UI {
private:
    Queue &directory;
public:
    UI(Queue &directory);
    int load_env();
    void disable_raw_mode();
    void load_files();
    int handle_reqeusts();
    ~UI();
};


#endif //SYNTAXHACKS_UI_H
