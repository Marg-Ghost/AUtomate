#include "Reader.h"
#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

Reader::Reader(fs::path& directory) {
    this->directory = directory;
}

void Reader::fill_qeue(const fs::path& current, const std::string& prefix, bool is_root) {
    if (is_root) {
        std::cout << "Selected Scale" << std::endl;
        std::cout << "Directory: " << current.filename().string() << '\n';
    }
    for (const auto& entry : fs::directory_iterator(current)) {
        const auto name = entry.path().filename().string();

        if (entry.is_regular_file()) {
            std::cout << prefix << name << '\n';
            this->directory_queue.enqueue(entry.path().string());
        } else if (entry.is_directory()) {
            std::cout << prefix << "/" << name << '\n';
            this->fill_qeue(entry.path(), prefix + "-", false);
        }
    }
}

void Reader::load_paths(const fs::path& path, const std::set<fs::path>& excluded_paths) {
    if (excluded_paths.count(path)) {
        return;
    }

    if (fs::is_directory(path)) {
        for (const auto& entry : fs::directory_iterator(path)) {
            const fs::path& entry_path = entry.path();
            if (excluded_paths.count(entry_path)) {
                continue;
            }

            if (fs::is_regular_file(entry_path)) {
                this->directory_queue.enqueue(entry_path.string());
            } else if (fs::is_directory(entry_path)) {
                this->load_paths(entry_path, excluded_paths);
            }
        }
    } else if (fs::is_regular_file(path)) {
        this->directory_queue.enqueue(path.string());
    }
}

void Reader::print_summary() {
    std::cout << "files found : " << this->directory_queue.get_item_count() << std::endl;
}

void Reader::remove_at(size_t index) {
    if (index < directory_queue.get_item_count()) {
        std::string path = directory_queue.get_item(index);
        if (std::filesystem::is_directory(path)) {
            // Remove all files from this directory in the queue
            for (size_t i = 0; i < directory_queue.get_item_count(); ++i) {
                std::string current_path = directory_queue.get_item(i);
                if (std::filesystem::is_regular_file(current_path) && 
                    current_path.find(path) != std::string::npos) {
                    directory_queue.remove_at(i);
                }
            }
        } else {
            directory_queue.remove_at(index);
        }
    }
}

Queue Reader::get_directory_queue() {
    return this->directory_queue;
}
Reader::~Reader(){}