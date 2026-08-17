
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
    std::ifstream input("./words"); // get the words from file "word"

    for (std::string line; std::getline(input, line); ) {
        if (line.length() == 5) {
            dict.push_back(line);
        }
    }


    // fallback when file didn't exist/open or is empty
    if (dict.empty()) {
	std::cout << "<ERROR> - The dictionary is empty";
	return 0;
    }

    // choose a 5-letter word
    std::string wordToBeGuessed = dict[rand()%dict.size()];


    // initialisation
    std::cout << "Game is ready:\n";

    // main game loop -- 6 guesses until solution is revealed
    for (int i = 0; i < 6; i++) {

        std::string guess = "";
        std::cout << "_ _ _ _ _\n";
        bool isValid = false;

        // make sure that only valid words can be guessed
        while (!isValid) {
            std::getline(std::cin, guess); // auto flush of cin

            if (guess.size() != 5) {
                std::cout << "Please make sure that you enter an existing 5-letter word: \n";
                continue;
            } 
            isValid = dict.end() != std::find(dict.begin(), dict.end(), guess);
            if (!isValid) {
                std::cout << "That's not a word in the dictionary, try again: \n";                
            }
	    }


        if (guess == wordToBeGuessed) {
            std::cout << "\nWell done !\n";
            return 0;

        
        } else {

            std::string result;
            std::vector<int> matchedPos, leftPos;
            std::vector<std::string> res = {"a", "a", "a", "a", "a"};

            for (int j = 0; j < 5; j++) {
                if (guess[j] == wordToBeGuessed[j]) {
                    matchedPos.push_back(j);
                    res[j] = (std::string)"\033[1;32m" + guess[j] + (std::string)"\033[0m";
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

