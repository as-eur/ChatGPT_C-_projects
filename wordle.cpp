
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

#define ATTEMPT 5;

int main(int argc, char const *argv[]) {

    // initialize with a seed
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    std::vector<std::string> dict;
    std::ifstream input("/usr/share/dict/words");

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

    for (int i = 0; i < ATTEMPT; i++) {

        std::string guess = "";
        std::cout << "_ _ _ _ _\n";

        while (guess.size() != 5) {
            std::cout << "Please only input an existing 5-letters word: \n";
            std::cin >> guess;

	    //make sure that the guess is a valid word
	}

	// fix the uppercase letter problem

        if (guess == wordToBeGuessed) {
            std::cout << "Well done !\n";
            break;
        } else {
            std::pair<std::vector<auto>, std::vector<int>> occGuess = make_pair({}, {});
            std::unordered_map<auto, int> occ2BGuessed = {};

	    for (int j = 0; j < 5; j++) {

	std::vector<char> cG, c2BG;
	std::vector<int> oG, o2BG;
	std::pair<auto> dG = std::make_pair(cG, oG);
	std::pair<auto> d2BG = std::make_pair(c2BG, o2BG);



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

