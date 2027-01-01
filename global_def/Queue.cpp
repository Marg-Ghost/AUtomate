#include "Queue.h"

void Queue::enqueue(const std::string& path) {
    items.push_back(path);
}

std::string Queue::dequeue() {
    if (items.empty()) {
        return "";
    }
    std::string path = items.front();
    items.pop_front();
    return path;
}

std::string Queue::get_item(size_t index) const {
    if (index >= items.size()) {
        return "";
    }
    auto it = items.begin();
    std::advance(it, index);
    return *it;
}

void Queue::remove_at(size_t index) {
    if (index < items.size()) {
        auto it = items.begin();
        std::advance(it, index);
        items.erase(it);
    }
}

bool Queue::isEmpty() const {
    return items.empty();
}

int Queue::get_item_count() {
    return items.size();
}

std::vector<std::string> Queue::get_all_items() const {
    return std::vector<std::string>(items.begin(), items.end());
}

void Queue::clear() {
    items.clear();
}
