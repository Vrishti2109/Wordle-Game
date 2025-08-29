#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

#define GREEN  "\033[1;32m"
#define YELLOW "\033[1;33m"
#define GREY   "\033[1;30m"
#define RESET  "\033[0m"

string toLowerCase(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

int main() {
    vector<string> words;
    ifstream wordList("wordList.txt"); 

    string word;
    while (wordList >> word) {
        words.push_back(toLowerCase(word));
    }
    wordList.close();

    if (words.empty()) {
        cout << "wordList.txt not found or empty!\n";
        return 1;
    }

    srand(time(0));
    string secretWord = words[rand() % words.size()];
    int wordLength = secretWord.size();

    cout << "Welcome to Wordle! Guess the " << wordLength << "-letter word.\n";

    int attempts = 6;
    while (attempts--) {
        string guess;
        cout << "\nEnter your guess: ";
        cin >> guess;

        guess = toLowerCase(guess);

        if (guess.size() != wordLength) {
            cout << "Word must be " << wordLength << " letters long!\n";
            attempts++;
            continue;
        }

      
        if (find(words.begin(), words.end(), guess) == words.end()) {
            cout << "No such word exists!\n";
            attempts++;
            continue;
        }

     
        vector<int> letterCount(26, 0);
        for (int i = 0; i < wordLength; i++) {
            if (secretWord[i] != guess[i]) {
                letterCount[secretWord[i] - 'a']++;
            }
        }

        vector<string> result(wordLength, "");
        for (int i = 0; i < wordLength; i++) {
            if (guess[i] == secretWord[i]) {
                result[i] = GREEN + string(1, guess[i]) + RESET;
            }
        }

        for (int i = 0; i < wordLength; i++) {
            if (result[i] != "") continue;
            int idx = guess[i] - 'a';
            if (letterCount[idx] > 0) {
                result[i] = YELLOW + string(1, guess[i]) + RESET;
                letterCount[idx]--;
            } else {
                result[i] = GREY + string(1, guess[i]) + RESET;
            }
        }

        for (string &r : result) cout << r;
        cout << endl;

        if (guess == secretWord) {
            cout << "Congratulations! You guessed it!\n";
            return 0;
        }
    }

    cout << "Out of attempts! The word was: " << secretWord << endl;
    return 0;
}
