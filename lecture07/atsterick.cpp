/*******************************************************************************
 * activity.cpp
 *
 * Written By: Richard Townsend (updated by Elyse Cornwall)
 * Last Updated On: 9/23/25
 *
 * Debugging Class Activity 
 *
 * This file contains a buggy version of our bowling pin program from class.
 * Instead of printing whether the bowling pin configuration in a file is valid,
 * THIS VERSION OF THE PROGRAM SHOULD JUST PRINT THE CORRECT CONFIGURATION,
 * given some number of rows from the user.
 *
 * YOUR GOAL: Debug the program until it can successfully compile without errors
 * and run, producing the following output:
 *    
 * g++ activity.cpp -o activity -Wall -Wextra
 * ./activity
   How many rows of bowling pins: 5
       *    
      * *   
     * * *  
    * * * * 
   * * * * *
 ******************************************************************************/

#include <iostream>
#include <string>

using namespace std;

string create_gt(int num_rows);

int main() {
    int num_rows;
    cout << "How many rows of bowling pins: ";
    cin >> num_rows;

    // Compute ground truth (GT) bowling pin configuration as string
    string gt = create_gt(num_rows);

    // In this version of the program, just print the GT configuration
    cout << gt;
    return 0;
}

/*
 * create_gt
 *
 * Builds a ground truth bowling pin configuration based on the number of rows
 * Input: The number of rows (a positive integer)
 * Returns: A string containing a valid pin configuration
 */
string create_gt(int num_rows) {
    string gt = "";
    
    // For each row of the pin configuration
    for (int row = 0; row <= num_rows; row++) {
        // Draw the pre-pin spaces
        for (int i = 0; row < num_rows - 1 - row; i++) {
            gt += " ";    
        }
        // Draw the pins and the single spaces between them
        for (int i = 0; i < row; i++) {
            gt += "* ";
        }
        gt += "*";
        // Draw the post-pin spaces
        for (int i = 0; i < num_rows - 1 - row; i++) {
            gt += " ";    
        }
    }
    
    return gt;
}
