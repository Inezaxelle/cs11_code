/*
 * snowcrash.cpp
 * Date: February 5, 2026
 * Purpose: Unscramble a 10x10 bitmap in four phases to determine what English
 *          letter it encodes.
 * Author: Axelle Ineza (aineza02)
 */

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int SIZE = 10;

/* Function declarations must come before they are called */
void read_letter(string filename, int letter[SIZE][SIZE]);
void write_letter(string filename, int letter[SIZE][SIZE]);
void unscramble_ph4(int letter[SIZE][SIZE]);
void unscramble_ph3(int letter[SIZE][SIZE]);
void unscramble_ph2(int letter[SIZE][SIZE]);
void unscramble_ph1(int letter[SIZE][SIZE]);

/*
 * The main function takes three arguments from the terminal:
 * 1.) The phase to unscramble down to
 * 2.) The input file to read the letter from
 * 3.) The name of the output file to write the unscrambled letter to
 */
int main(int argc, char *argv[])
{
    if (argc < 4)
    {
        cerr << "ERROR: Not enough arguments specified\n";
        exit(EXIT_FAILURE);
    }

    /* 2D array that will store the letter bitmap */
    int letter[SIZE][SIZE];
    int phase = (int)(argv[1][0] - '0');

    /* Read the letter file into a 2D array */
    read_letter(argv[2], letter);

    /* Unscramble the letter */
    unscramble_ph4(letter);
    if (phase <= 3)
        unscramble_ph3(letter);
    if (phase <= 2)
        unscramble_ph2(letter);
    if (phase <= 1)
        unscramble_ph1(letter);

    /* Write the unscrambled letter to file */
    write_letter(argv[3], letter);

    return 0;
}

/* - - - - - - - - - - - - - - - - - - - - - */
/* - - - - - YOUR CODE GOES BELOW  - - - - - */
/* - - - - - - - - - - - - - - - - - - - - - */

/* unscramble_ph4
 * Input: A 10x10 grid that was scrambled in Phase 4.
 * Description: This phase swapped a few specific positions in the grid.
 *              We undo those swaps in the reverse order.
 * Output: The grid is returned to how it looked before Phase 4.
 */
void unscramble_ph4(int letter[SIZE][SIZE])
{
    cout << "Unscrambling Phase 4\n";

    int start;

    start = letter[3][5];
    letter[3][5] = letter[4][7];
    letter[4][7] = letter[6][5];
    letter[6][5] = letter[4][2];
    letter[4][2] = start;

    // undo the 2nd scramble
    start = letter[6][7];
    letter[6][7] = letter[6][2];
    letter[6][2] = letter[3][5];
    letter[3][5] = start;

    // undo first scramble
    start = letter[4][5];
    letter[4][5] = letter[4][4];
    letter[4][4] = start;

    return;
}

/* unscramble_ph3
 * Input: A 10x10 grid that was turned sideways in Phase 3.
 * Description: The whole grid was rotated. This rotates it back.
 * Output: The grid is returned to how it looked before Phase 3.
 */
void unscramble_ph3(int letter[SIZE][SIZE])
{
    cout << "Unscrambling Phase 3\n";

    int temp[SIZE][SIZE];

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            temp[SIZE - j - 1][i] = letter[i][j];
        }
    }

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            letter[i][j] = temp[i][j];
        }
    }
}

/* unscramble_ph2
 * Input: A 10x10 grid where the four corners were moved around.
 * Description: Each 5x5 corner block was moved to a new place.
 *              We put each block back where it originally belongs.
 * Output: The grid is returned to how it looked before Phase 2.
 */
void unscramble_ph2(int letter[SIZE][SIZE])
{
    cout << "Unscrambling Phase 2\n";

    int temp[5][5];

    // STEP 1: Save the top-left quadrant before it gets overwritten.
    // In the scrambled grid, the top-left currently contains Q3.
    // We store it in temp so we can move it later.
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            temp[i][j] = letter[i][j];
        }
    }

    // STEP 2: Move Q1 into the top-left position.
    // Q1 is currently in the bottom-right (rows 5-9, cols 5-9).
    // Top-left is where Q1 belongs in the original layout.
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            letter[i][j] = letter[i + 5][j + 5];
        }
    }

    // STEP 3: Move Q4 into Q1's old position (bottom-right).
    // Q4 is currently in the bottom-left (rows 5-9, cols 0-4).
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            letter[i + 5][j + 5] = letter[i + 5][j];
        }
    }

    // STEP 4: Move the saved quadrant (Q3) into the bottom-left.
    // Bottom-left is where Q3 belongs in the original layout.
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            letter[i + 5][j] = temp[i][j];
        }
    }
}

/* unscramble_ph1
 * Input: A 10x10 grid that had its columns shifted and some values flipped.
 * Description:
 *   1) Flip those values back (same code as scramble because
 *      flipping twice restores original values).
 *   2) Shift each column back to where it was.
 * Output: The grid is returned to how it looked before Phase 1.
 */
void unscramble_ph1(int letter[SIZE][SIZE])
{
    cout << "Unscrambling Phase 1\n";

    int temp[SIZE];
    int offset = 1;

    // STEP 1: Undo the flip (same code as scramble)
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if((i + j) % 2 == 1)
            {
                letter[i][j] = (letter[i][j] + 1) % 2;
            }
        }
    }

    // STEP 2: Undo the column shifts
    for(int j = 0; j < SIZE; j++)
    {
        for(int i = 0; i < SIZE; i++)
        {
            // Since the values were moved down, we need to move them back up
            temp[i] = letter[(i + offset) % SIZE][j];
        }

        for(int i = 0; i < SIZE; i++)
        {
            letter[i][j] = temp[i];
        }

        offset += 3;
    }
}


/* - - - - - - - - - - - - - - - - - - - - - */
/* - - - - - YOUR CODE GOES ABOVE  - - - - - */
/* - - - - - - - - - - - - - - - - - - - - - */

/*
 * Reads a letter from the specified file into a 2D array of ints
 * Input: the file name and the 2D array to write into
 */
void read_letter(string filename, int letter[SIZE][SIZE])
{
    /* Declare a variable to read in from the file */
    ifstream infile;
    infile.open(filename);

    /* Error check */
    if (infile.fail())
    {
        cerr << "ERROR: Error opening file - ";
        cerr << "please check that you specified the correct file name\n";
        exit(EXIT_FAILURE);
    }

    char next_char;
    int count = 0;

    /* Read characters until we have the full 10x10 letter */
    while (count < 100)
    {
        /*
         * If we hit the end of the file before we have the full letter,
         * we have a problem
         */
        if (infile.eof())
        {
            cerr << "ERROR: Letter file is not properly formatted.\n";
            exit(EXIT_FAILURE);
        }

        /* Get the next character from the file */
        infile >> next_char;

        if ((next_char == '0') || (next_char == '1'))
        {
            /* What is the next line of code doing? */
            letter[count / SIZE][count % SIZE] = (int)(next_char - '0');
            count++;
        }
    }

    /* Close the file we're reading */
    infile.close();
}

/*
 * Writes a letter from a 2D array of ints into the specified file
 * Input: the file name and the 2D array to read from
 */
void write_letter(string filename, int letter[SIZE][SIZE])
{
    /* Declare a file variable to write to */
    ofstream outfile;
    outfile.open(filename);

    /* Loop through our letter array and write out each digit */
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            outfile << letter[i][j];
        }
        outfile << endl;
    }

    /* Close the file we're writing to */
    outfile.close();
}
