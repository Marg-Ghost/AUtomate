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

void Reader::print_summary() {
    std::cout << "files found : " << this->directory_queue.size() << std::endl;
}

void Reader::remove_at(size_t index) {
    if (index < directory_queue.size()) {
        std::string path = directory_queue.get_item(index);
        if (std::filesystem::is_directory(path)) {
            // Remove all files from this directory in the queue
            for (size_t i = 0; i < directory_queue.size(); ++i) {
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
