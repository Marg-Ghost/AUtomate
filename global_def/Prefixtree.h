//
// Created by Admin on 30.12.2026.
//

#ifndef SYNTAXHACKS_PREFIXTREE_H
#define SYNTAXHACKS_PREFIXTREE_H

#include <map>
#include <memory>
#include <string>
#include <vector>

class Node {
public:
    std::map<char, std::unique_ptr<Node>> next;
    bool end = false;
};

class PrefixTree {
private:
    Node root;
public:
    PrefixTree();
    void insert(const std::string& word);
    std::string find(const std::string& line) const;
    void load_from_file(const std::string& filename);
};

#endif //SYNTAXHACKS_PREFIXTREE_H

