/*
 * tradecraft.cpp
 * Author: Axelle Ineza (aineza02)
 * Date: 2/15/2026
 * Purpose: Finding the shift amount.
 */

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

/* read_letters
 * Input: A filename with the text.
 * Description: Read from the file and puts what is read in a string.
 * Output: A string with read text.
 */
string read_letters(string filename);

/* most_frequent_letter
 * Input: The string that was returned from read_letters function.
 * Description: Declares a new int max_index to store the most frequent letter
 * Output: A character which is the most frequent letter.
 */
char most_frequent_letter(string text);

/* calculate_shift
 * Input: Character returned by most_frequent_letter.
 * Description: Assumes the most frequent is 'e and calculates the shifts amount.
 * Output: An integer of the shift amount.
 */
int calculate_shift(char letter);

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        cerr << "ERROR: A filename must be specified as the first argument.\n";
        exit(EXIT_FAILURE);
    }

    string text = read_letters(argv[1]);

    char frequent = most_frequent_letter(text);

    int shift = calculate_shift(frequent);

    cout << "The shift amount is: " << shift << endl;

    return 0;
}

string read_letters(string filename)
{
    ifstream my_file;
    my_file.open(filename);

    if (my_file.fail())
    {
        cerr << "Opening the input file failed." << endl;
        return "";
    }

    string text;
    char character;

    // Reads each letter from file and skips other characters like spaces
    while (my_file.get(character))
    {
        // If it is in uppercase, we convert to lowercase
        if (character >= 'A' && character <= 'Z')
        {
            // new text is an addition of old text and lowercase letter read
            text += (character - 'A' + 'a');
        }
        // If it is in lowercase
        else if (character >= 'a' && character <= 'z')
        {
            // New text is old text plus this new character read
            text += character;
        }

        // We will ignore everything else(spaces) except from the above
    }
    my_file.close();

    return text;
}

char most_frequent_letter(string text)
{
    int counts[26] = {0};

    for (unsigned int i = 0; i < text.length(); i++)
    {
        // This is to turn chars into numbers eg: a->0, b->2
        int index = text[i] - 'a';
        counts[index]++;
    }

    // We assume the maximum index is 'a'
    int max_index = 0;
    for (int i = 1; i < 26; i++)
    {
        // If letter we reach is greater than current max then it becomes the max
        if (counts[i] > counts[max_index])
        {
            max_index = i;
        }
    }

    // We need to convert index back to char
    return (char)(max_index + 'a');
}

int calculate_shift(char letter)
{

    // Since we assume the letter with max occurence is e
    int shift = letter - 'e';

    // If the shift is negative the we add 26
    if (shift < 0)
    {
        shift += 26;
    }
    return shift;
}