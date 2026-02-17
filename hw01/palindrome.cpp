/*
 * palindrome.cpp
 * Author: Axelle Ineza (aineza02)
 * Date: 02/01/2026
 * Purpose: Continuously ask the user for words and determine whether
 *          each word is a palindrome or "close enough" to one.
 */

#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

/* is_a_palindrome
 * Input: A string word_to_check representing a word entered by the user.
 * Description: Creates a reversed copy of the word and compares it to
 *              the original to determine if they are identical.
 * Output: Returns true if the word is a palindrome, false otherwise.
 */
bool is_a_palindrome(string word_to_check) {

    // This helps reverse a word
    string word_reversed = "";
    for (int i = word_to_check.length() - 1; i >= 0; i--)
    {
        word_reversed += word_to_check[i];
    }

    if (word_to_check == word_reversed) {
        return true;
    }

    return false;
}

/* is_close_enough
 * Input: A string word_to_check representing a word entered by the user.
 * Description: Compares characters from the beginning and end of the
 *              word moving inward. If at least the first three have
 *              characters match, the word is considered "close enough"
 *              to a palindrome.
 * Output: Returns true if the word begins and ends like a palindrome,
 *         false otherwise.
 */
bool is_close_enough(string word_to_check) {

    int left = 0;
    int right = word_to_check.length() - 1;
    int match_count = 0;

    // Compare characters from both ends moving inward
    while (left < right) {

        if (word_to_check[left] == word_to_check[right]) {
            match_count++;
        } else {
            break;  // stop counting as soon as the pattern breaks
        }

        left++;
        right--;
    }

    // Must match for at least 3 characters
    if (match_count >= 3) {
        return true;
    }

    return false;
}


int main() {

    string word;

    cout << "Greetings! I am the palindrome decider!\n";

    while (true) {
        cout << "Please enter a word: ";
        cin >> word;

        if (is_a_palindrome(word)) {

            cout << "Your word is a palindrome! Fantastic!" << endl;

        } else if (is_close_enough(word)) {

            cout << "Not quite a palindrome, but close enough." << endl;

        } else {

            cout << "Your word is NOT a palindrome. Thanks anyway!" << endl;
            break;
        }
    }

    return 0;
}
