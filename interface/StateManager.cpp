#include "StateManager.h"
#include <algorithm>
#include <iostream>

StateManager::StateManager(const std::string& root) : root_(fs::path(root)), current_(fs::path(root)) {
    build_tree(root_);
}

void StateManager::build_tree(const fs::path& path) {
    try {
        for (const auto& entry : fs::directory_iterator(path)) {
            if (fs::is_symlink(entry.path())) continue;
            
            Entry e;
            e.path = entry.path();
            e.isDir = fs::is_directory(entry.path());
            
            children_[current_.string()].push_back(e);
            
            if (e.isDir) {
                build_tree(e.path());
            }
        }
    } catch (...) {}
}

const std::vector<Entry>& StateManager::visible() const {
    auto it = children_.find(current_.string());
    if (it != children_.end()) {
        return it->second;
    }
    static std::vector<Entry> empty;
    return empty;
}

bool StateManager::isRoot() const {
    return current_ == root_;
}

void StateManager::enter(std::size_t index) {
    const auto& items = visible();
    if (index < items.size() && items[index].isDir) {
        current_ = items[index].path;
    }
}

void StateManager::back() {
    if (isRoot()) return;
    
    // Logic to find parent. Since we only have children_, we need to find 
    // which folder in the tree contains the current_ path.
    // For simplicity in this refactor, we'll assume a path-based approach.
    // But the requirement says "Pfeil links goes back".
    // A better way would be to store a parent pointer in Entry or a stack of paths.
    
    // Re-implementing as a simple path traversal for now.
    fs::path parent = current_.parent_path();
    while (parent != root_ && !fs::exists(parent)) {
        parent = parent.parent_path();
    }
    current_ = parent;
}

void StateManager::toggle(std::size_t index) {
    const auto& items = visible();
    if (index >= items.size()) return;
    
    Entry& e = items[index];
    if (e.isDir) {
        // Toggle all files in this directory recursively
        // This is complex to do perfectly in one pass. 
        // Strategy: Toggle a flag or use a "recursive exclusion" logic.
        // Doc says: "x auf einem Ordner schließt alle Dateien darin und in allen Unterordnern aus."
        // "Ist schon alles ausgeschlossen, wird alles wieder eingeschlossen."
        
        // We'll use a recursive helper to check if everything is already excluded.
        if (is_recursive_excluded(e.path)) {
            // Re-include everything (clear exclusion flags for all files in subtree)
            // This requires a way to clear all entries in excludedFiles_ that are under this path.
            for (auto it = excludedFiles_.begin(); it != excludedFiles_.end(); ) {
                if (fs::path(*it).string().find(e.path.string()) == 0) {
                    it = excludedFiles_.erase(it);
                } else {
                    ++it;
                }
            }
        } else {
            // Exclude everything in this directory
            // We'll need a recursive function to add all files to excludedFiles_
            std::vector<fs::path> to_exclude;
            // Implementation of recursive collection...
        }
    } else {
        // Toggle single file
        if (excludedFiles_.count(e.path.string())) {
            excludedFiles_.erase(e.path.string());
        } else {
            excludedFiles_.insert(e.path.string());
        }
    }
}

bool StateManager::isExcluded(const Entry& e) const {
    if (!e.isDir) {
        return excludedFiles_.count(e.path.string()) > 0;
    }
    // Folders are excluded if EVERY file inside is excluded
    return is_recursive_excluded(e.path);
}

bool StateManager::is_recursive_excluded(const fs::path& path) const {
    bool all_excluded = true;
    try {
        for (const auto& entry : fs::recursive_directory_iterator(path)) {
            if (fs::is_symlink(entry.path())) continue;
            if (fs::is_directory(entry.path())) {
                if (!is_recursive_excluded(entry.path())) {
                    all_excluded = false;
                    break;
                }
            } else {
                if (excludedFiles_.count(entry.path().string()) == 0) {
                    all_excluded = false;
                    break;
                }
            }
        }
    } catch (...) {}
    return all_excluded;
}
