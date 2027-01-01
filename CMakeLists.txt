cmake_minimum_required(VERSION 3.31)
project(SyntaxHacks)

set(CMAKE_CXX_STANDARD 20)

add_executable(SyntaxHacks interface/main.cpp
        global_def/Reader.cpp
        global_def/Reader.h
        global_def/Prefixtree.cpp
        global_def/Prefixtree.h
        global_def/TrieNode.cpp
        global_def/TrieNode.h
        global_def/Queue.cpp
        global_def/Queue.h
        chek_open_keys/OpenApiKey.cpp
        chek_open_keys/OpenApiKey.h
        check_sql_injection/SqlInjection.cpp
        check_sql_injection/SqlInjection.h
        interface/UI.cpp
        interface/UI.h
        interface/StateManager.cpp
        interface/StateManager.h
)