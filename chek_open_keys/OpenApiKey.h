#include <filesystem>
#include <unordered_map>
#include <string>

#include "../global_def/Queue.h"
#include "../global_def/Prefixtree.h"

#ifndef SYNTAXHACKS_OPENAPIKEY_H
#define SYNTAXHACKS_OPENAPIKEY_H

class OpenApiKey {
private:
    std::unordered_map<std::string, std::string> hits;
    Queue dir_files;
    PrefixTree errorList;

public:
    OpenApiKey(Queue q, const std::string& keywords_path);
    void check_que();
    ~OpenApiKey();
    //getter und setter
    std::unordered_map<std::string, std::string> get_hits();
};

#endif //SYNTAXHACKS_OPENAPIKEY_H
