/*
 * baby_g.cpp
 * purpose: To check whether the curly braces in a 
     * a program are valid
 * author: Axelle Ineza
 * last modified:February 11, 2025
 */

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int main(int argc, char *argv[])
{
    if (argc < 2) {
        cerr << "ERROR: A filename must be specified as the first argument.\n";
        exit(EXIT_FAILURE);
    }

    bool valid_braces = true;

    /* DO NOT MODIFY THE CODE ABOVE OR BELOW THIS COMMENT BLOCK */
    ifstream my_file;
    my_file.open(argv[1]);

    int open_braces=0;
    char c;

    while (my_file.get(c))
    {
        if (c=='{')
        {
            open_braces++;
        } 
        if (c=='}')
        {
            open_braces--;
        }
          
    }
    if (open_braces!=0)
    {
        valid_braces=false;
    }
    
    
    /* DO NOT MODIFY THE CODE ABOVE OR BELOW THIS COMMENT BLOCK */

    if (valid_braces) {
        cout << "Baby G approves!" << endl;
    } else {
        cout << "Baby G does NOT approve!" << endl;
    }

    return 0;
}
