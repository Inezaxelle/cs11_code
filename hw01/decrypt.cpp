// decrypt.cpp
// Written for HW1 by: Axelle Ineza (aineza02)
// Date: January 31, 2026
// Purpose: This program decrypts a user-provided word
//          using an n-shift value (Caesar cipher).

#include <iostream>
#include <string>

using namespace std;

int main()
{
    // Store the word entered by the user
    string word_to_decrypt;

    // Ask the user for the encrypted word
    cout << "Enter the word that you would like to decrypt (in lowercase characters)\n";
    cout << "Word to decrypt: ";
    cin >> word_to_decrypt;

    // This will store the shift amount
    int shift_amount;
    cout << "Enter the shift amount: ";
    cin >> shift_amount;

    // Variable to keep track of the current letter's position in the word
    int prev_letter_pos = 0;

    // Get the total number of letters in the word
    int word_length = word_to_decrypt.length();

    cout << "Decrypted word: ";

    // Loop through each letter of the word
    while (prev_letter_pos < word_length)
    {
        char new_letter;

        // Check if subtracting the shift stays within the alphabet range
        if (word_to_decrypt[prev_letter_pos] - shift_amount >= 'a')
        {
            // Normal case: just subtract the shift
            new_letter = word_to_decrypt[prev_letter_pos] - shift_amount;
        }
        else
        {
            // In case the letter falls out of the alphabet range
            new_letter = word_to_decrypt[prev_letter_pos] + 26 - shift_amount;
        }

        // Print the decrypted letter
        cout << new_letter;

        // Move to the next letter in the word
        prev_letter_pos++;
    }

    // Print a newline at the end for clean formatting
    cout << endl;

    return 0;
}
