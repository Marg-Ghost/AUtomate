#include "Prefixtree.h"
#include <fstream>
#include <cctype>

PrefixTree::PrefixTree() {}

static char low(char c) {
    return std::tolower(static_cast<unsigned char>(c));
}

void PrefixTree::insert(const std::string& word) {
    Node* n = &root;
    for (char c : word) {
        auto& child = n->next[low(c)];
        if (!child) child = std::make_unique<Node>();
        n = child.get();
    }
    n->end = true;
}

std::string PrefixTree::find(const std::string& line) const {
    for (size_t i = 0; i < line.size(); ++i) {
        const Node* n = &root;
        for (size_t j = i; j < line.size(); ++j) {
            auto it = n->next.find(low(line[j]));
            if (it == n->next.end()) break;
            n = it->second.get();
            if (n->end) return line.substr(i, j - i + 1);
        }
    }
    return "";
}

void PrefixTree::load_from_file(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Keyword-Datei fehlt: " + filename);
    }
    std::string word;
    while (file >> word) {
        insert(word);
    }
}
