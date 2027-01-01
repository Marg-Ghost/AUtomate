//
// Created by Admin on 30.12.2026.
//
#include <filesystem>
#include <string>

#include "Prefixtree.h"
#include "Queue.h"

#ifndef SYNTAXHACKS_READER_H
#define SYNTAXHACKS_READER_H
#include <set>

namespace fs = std::filesystem;

class Reader {
private:
    fs::path directory;
    Queue directory_queue;
public:
    Reader(fs::path& directory);

    explicit Reader(const char * str);

    void load_paths(const fs::path& path, const std::set<fs::path>& excluded_paths);
    void remove_at(size_t index);
    void fill_qeue(const fs::path& current, const std::string& prefix, bool is_root);
    void print_summary();
    ~Reader();
    //getter und setter
    Queue get_directory_queue();
};


#endif //SYNTAXHACKS_READER_H
