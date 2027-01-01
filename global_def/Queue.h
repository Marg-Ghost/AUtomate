#ifndef SYNTAXHACKS_QUEUE_H
#define SYNTAXHACKS_QUEUE_H

#include <string>
#include <list>
#include <vector>

class Queue {
public:
    void enqueue(const std::string& path);
    std::string dequeue();
    std::string get_item(size_t index) const;
    void remove_at(size_t index);
    bool isEmpty() const;
    std::vector<std::string> get_all_items() const;
    int get_item_count();
    void clear();

private:
    std::list<std::string> items;
};

#endif //SYNTAXHACKS_QUEUE_H
