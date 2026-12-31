#include <iostream>
#include <filesystem>
#include <iostream>
#include <string>

int main() {
    std::cout<< "||================||" << std::endl;
    std::cout << "|| Init Interface ||" << std::endl;
    std::cout<< "||================||" << std::endl;
    std::filesystem::path pfad = std::filesystem::current_path();
    printf("||current Dir |: %s\n", pfad.string().c_str());
    printf("\n");

    while (true) {
        std::cout<<"||Modes: 'Sec' | 'Automate' | 'Full'"<<std::endl;

        std::string input;
        std::getline(std::cin,input);
        if (input.compare("Sec") == 0) {
            input.clear();
            std::cout<<"'Sec'"<<std::endl;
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