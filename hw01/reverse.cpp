#include <iostream>
#include <string>

using namespace std;

int main()
{
    string word_to_check;
    cout << "Enter a word to reverse: ";
    cin >> word_to_check;
    string word_reversed = "";
    for (int i = word_to_check.length() - 1; i >= 0; i--)
    {
        word_reversed += word_to_check[i];
    }

    cout << "reversed word: " << word_reversed << endl;

    return 0;
}