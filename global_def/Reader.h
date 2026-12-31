//
// Created by Admin on 30.12.2026.
//
#include <filesystem>
#include <string>

#include "Prefixtree.h"
#include "Queue.h"

#ifndef SYNTAXHACKS_READER_H
#define SYNTAXHACKS_READER_H
namespace fs = std::filesystem;

class Reader {
private:
    fs::path directory;
    Queue directory_queue;
public:
    Reader(fs::path& directory);
    void fill_qeue(const fs::path& current, const std::string& prefix, bool is_root);
    ~Reader();
    void remove_at(size_t index);
    //getter und setter
    Queue get_directory_queue();
};


#endif //SYNTAXHACKS_READER_H
