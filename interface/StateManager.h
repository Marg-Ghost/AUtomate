#pragma once
#include <vector>
#include <string>
#include <filesystem>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include "../global_def/Queue.h"

namespace fs = std::filesystem;

struct Entry {
    fs::path path;
    bool isDir;
};

class StateManager {
public:
    explicit StateManager(const std::string& root);

    const std::vector<Entry>& visible() const;
    bool isRoot() const;
    void enter(std::size_t index);
    void back();
    void toggle(std::size_t index);
    bool isExcluded(const Entry& e) const;

    Queue& get_master_queue() { return master_queue; }
    void populate_master_queue();
    const std::set<fs::path>& get_exclusions() const { return exclusions; }

private:
    fs::path root_, current_;
    std::unordered_map<std::string, std::vector<Entry>> children_;
    std::unordered_set<std::string> excludedFiles_;
    std::set<fs::path> exclusions; // Keep for compatibility if needed
    Queue master_queue;

    void build_tree(const fs::path& path);
    bool is_recursive_excluded(const fs::path& path) const;
};
