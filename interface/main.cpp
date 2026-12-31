#include <iostream>
#include <filesystem>
#include <string>
#include <vector>

#include "../global_def/Reader.h"
#include "../chek_open_keys/OpenApiKey.h"

int narrow_field(Reader* read_dir);

int main() {
    std::cout<< "||================||" << std::endl;
    std::cout << "|| Init Interface ||" << std::endl;
    std::cout<< "||================||" << std::endl;
    std::filesystem::path pfad = std::filesystem::current_path();
    printf("||current Dir |: %s\n", pfad.string().c_str());
    printf("\n");
    Reader* read_dir = new Reader(pfad);
    read_dir->fill_qeue(pfad, "|", true);
    read_dir->print_summary();
    while (true) {
        std::cout<<"||Modes: 'Sec' | 'Automate' | 'Full'||"<<std::endl;

        std::string input;
        std::getline(std::cin,input);
        if (input.compare("Sec") == 0) {
            input.clear();

            std::cout<<"'Sec'"<<std::endl;
            std::cout<<"| 'APIKeys' | 'SQLi' | 'XSS' | 'all' |"<<std::endl;

            std::string input_sub;
            std::getline(std::cin,input_sub);

            if (input_sub.compare("APIKeys") == 0) {
                std::cout<<"'APIKeys'"<<std::endl;
                if (narrow_field(read_dir) != 0) {
                    std::cout<<"'narrow_field'"<<std::endl;
                }
                input_sub.clear();
                //globale Error list
                // 0 :: "apiKeyword"-l.10 ||
                std::vector<std::unordered_map<std::string, std::string>> ErrorsDetected;
                //einzelne Checks
                int checks = 0;
                //Open Api links?
                OpenApiKey open_api_key_check(read_dir->get_directory_queue(), "../system_check_data/api_keywords.txt");
                open_api_key_check.check_que();
                ErrorsDetected.push_back(open_api_key_check.get_hits());
                checks++;
                //Test Output
                std::cout << "Check Que | ";
                for (const auto& map : ErrorsDetected) {
                    for (const auto& [key, value] : map) {
                        std::cout << key << ": " << value << "; " << "\n" << std::endl;
                    }
                }
                std::cout << '\n';
            }
            else if (input_sub.compare("SQLi") == 0) {
                input_sub.clear();
                std::cout<<"'SQLi'"<<std::endl;
            }
            else if (input_sub.compare("XSS") == 0) {
                input_sub.clear();
                std::cout<<"'XSS'"<<std::endl;
            }
            else { //defaut is all
                input_sub.clear();
                //globale Error list
                // 0 :: "apiKeyword"-l.10 ||
                std::vector<std::unordered_map<std::string, std::string>> ErrorsDetected;
                //einzelne Checks
                int checks = 0;
                //Open Api links?
                OpenApiKey open_api_key_check(read_dir->get_directory_queue(), "../system_check_data/api_keywords.txt");
                open_api_key_check.check_que();
                ErrorsDetected.push_back(open_api_key_check.get_hits());
            }

        }
        else if (input.compare("Automate") == 0) {
            input.clear();
            std::cout<<"'Automate'"<<std::endl;

        }
        else if (input.compare("Full") == 0) {
            input.clear();
            std::cout<<"'Full'"<<std::endl;
        }
        else if (input.compare("quit") == 0) {
            std::cout<<"||===============||" << std::endl;
            exit(0);
        }
        else {
            std::cout<<"||Invalid Input!"<<std::endl;
            //doesnt break just returns to the standart loop
        }
    }
    return 0;
}

int narrow_field(Reader* read_dir) {
    while (true) {
        std::cout << "Current Queue:" << std::endl;
        Queue q = read_dir->get_directory_queue();
        for (size_t i = 0; i < q.size(); ++i) {
            std::cout << i << ": " << q.get_item(i) << std::endl;
        }

        std::cout << "Enter index to remove (or 'done' to finish): ";
        std::string input;
        std::getline(std::cin, input);

        if (input == "done") {
            break;
        }

        try {
            size_t index = std::stoul(input);
            if (index < q.size()) {
                read_dir->remove_at(index);
                std::cout << "Removed index " << index << std::endl;
            } else {
                std::cout << "Invalid index!" << std::endl;
            }
        } catch (...) {
            std::cout << "Invalid input. Please enter a number or 'done'." << std::endl;
        }
    }
    return 0;
}
