
// create a wordle like game:
// only 5 word letters

#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <algorithm>
#include <string>
#include <ctime>

#define ATTEMPT 5;

bool is_valid_word(const std::vector<std::string>& dict, const std::string& word) {
    return std::binary_search(dict.begin(), dict.end(), word);
}

int main(int argc, char const *argv[]) {

    std::srand(static_cast<unsigned>(std::time(nullptr)));
    
    std::vector<std::string> dict;
    std::ifstream input("/usr/share/dict/words");

    for (std::string line; std::getline(input, line); ) {
        if (line.length() == 5) {
            dict.push_back(line);
        }
    }

    std::string wordToBeGuessed = dict[rand()%dict.size()];

    std::cout << "Game is ready:\n";
    
    for (int i = 0; i < ATTEMPT; i++) {


        std::string guess = "";
        std::cout << "_ _ _ _ _\n";
        
        while (guess.size() != 5) {
            std::cout << "Please only input a 5-letters word: \n";
            std::cin >> guess;

            
        }

        if (guess == wordToBeGuessed) {
            std::cout << "Well done !\n";
            break;
        } else {
            for (int j = 0; j < 5; j++) {
                if (guess[j] == wordToBeGuessed[j]) {
                    std::cout << "\033[1;32m" << guess[j] << "\033[0m";
                } else if (wordToBeGuessed.find(guess[j]) != std::string::npos && wordToBeGuessed.find(guess[j]) >= j) {
                    std::cout << "\033[1;33m" << guess[j] << "\033[0m";
                } else {
                    std::cout << "\033[1;30m" << guess[j] << "\033[0m";
                }

                if (j == 4) std::cout << "\n";
            }
        }
    }
    
    std::cout << "\nGame over\n";
    std::cout << "Word was: " << wordToBeGuessed <<  "\n";

    return 0;
}

