
// create a wordle like game:
// - only 5-letter words
// - has to exist in the english dictionary

#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <algorithm>
#include <string>
#include <ctime>
#include <utility>

/*

GOAL = make a wordle like game work in a terminal

1- randomly choose a word from a file containing only 5-letter words (extensive enough)
2- ask for a word from user while stating clearly the rules
3- very that the word given by the user is in the list
4- colorate the letters: 
    - green = letter is at the right place;
    - yellow = letter is not at the right place;
    - black/gray = letter is not in the word to find;
5- print the result and goto 1- if game hasn't finished

*/

int main(int argc, char const *argv[]) {

    // initialize with a seed
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    std::vector<std::string> dict;
    std::ifstream input("./words");

    for (std::string line; std::getline(input, line); ) {
        if (line.length() == 5) {
            dict.push_back(line);
        }
    }

    if (dict.empty()) {
	std::cout << "<ERROR> - The dictionary is empty";
	return 0;
    }

    std::string wordToBeGuessed = dict[rand()%dict.size()];

    std::cout << "Game is ready:\n";

    for (int i = 0; i < 5; i++) {

        std::string guess = "";
        std::cout << "_ _ _ _ _\n";
        bool isValid = false;

        while (guess.size() != 5 && !isValid) {
            std::cin >> guess;

            if (guess.size() != 5) {
                std::cout << "Please make sure that you enter an existing 5-letter word: \n";
                continue;
            } else {
                // we asume that dict is alphatically ordered
                isValid = std::binary_search(dict.begin(), dict.end(), guess);
            }
	    }

        if (guess == wordToBeGuessed) {
            std::cout << "Well done !\n";
            break;
        } else {

            std::string result;
            std::vector<int> matchedPos, leftPos;
            std::vector<std::string> res = {"a", "a", "a", "a", "a"};

            for (int j = 0; j < 5; j++) {
                if (guess[j] == wordToBeGuessed[j]) {
                    matchedPos.push_back(j);
                    res[i] = (std::string)"\033[1;32m" + guess[j] + (std::string)"\033[0m"; // review the casting if needed
                }
                else {
                    leftPos.push_back(j);
                }
            }
                        
            for (int j:leftPos) {
                for (int k:leftPos) {
                    if (guess[j] == wordToBeGuessed[k] && std::find(matchedPos.begin(), matchedPos.end(), k) == matchedPos.end()) {
                        matchedPos.push_back(k);
                        res[j] = (std::string)"\033[1;33m" + guess[j] + (std::string)"\033[0m";
                    }
                }
                if (res[j] == "a") {
                    res[j] = (std::string)"\033[1;30m" + guess[j] + (std::string)"\033[0m";
                }
            }
        
            for (std::string s:res) {
                result += s;
            }
            std::cout << result << "\n";
            
        }
    }
    
    std::cout << "\nGame over\n";
    std::cout << "Word was: " << wordToBeGuessed <<  "\n";

    return 0;
}

