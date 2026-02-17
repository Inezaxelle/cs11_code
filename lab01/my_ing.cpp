// my_ing.cpp
// Purpose: This program decides whether a user-provided
//          word ends in the suffix "ing".
// Written by: Axelle Ineza (aineza02)
// Date: January 28, 2026

#include <iostream>
#include <string>

using namespace std;

int main()
{
    cout << "Greetings! I am the \"ing\" decider!" << endl;

    // Step 1. Get the word to check from the user.
    string word;

    cout << "Please enter a word: ";
    cin >> word;


    // Step 2. Check if the word is 3 letters long and ends in "ing".
    int length = word.length();
    bool ing_word = false;
    if (length >= 3 && word[length-3]=='i' && word[length-2]=='n' && word[length-1]) {
        ing_word = true;
    }


    // Step 3. Print out the appropriate message based on Step 2.
    if(ing_word) {
        cout << "Your word ends in \"ing\"! Fantastic!" << endl;
    } else {
        string wrong_word = word + "-ing";
        cout << "Oh no! I think you meant " << wrong_word << "!" << endl;
    }

    return 0;
}
