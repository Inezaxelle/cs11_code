/*
 * top3.cpp
 * Date: February 13, 2026
 * Purpose: Take a file and return the top 3 largest numbers
 * Author: Axelle Ineza (aineza02)
 */

#include <iostream>
#include <fstream>

using namespace std;

/* main
 * Input: A filename from the command line.
 * Description: Opens the file, reads numbers into an array,
 *              sorts them, and prints the 3 largest.
 * Output: Prints numbers to the screen.
 */
int main(int argc, char *argv[]) {

    // Make sure the user gave a filename
    if (argc < 2) {
        cout << "ERROR: A filename must be specified as the first argument." << endl;
        exit(EXIT_FAILURE);
    }

    // Create a file 
    ifstream my_file;

    // Array to store up to 100 numbers
    int nums[100];

    // Count how many numbers we read
    int count =0;

    // Hold each number we read from the file
    int current_number;

    // Open the file
    my_file.open(argv[1]);

    // Check if the file did not open
    if (my_file.fail())
    {
        cout << "ERROR: Could not open file." << endl;
    }
    
    // Read numbers from the file into the array
    while (my_file >> current_number)
    {
        nums[count]=current_number;
        count++;
    }
    
    // Close the file when done reading
    my_file.close();
    
    // Sort the numbers from smallest to largest
    // Iterate through the array and compare current element with adjacent
    // If they are in wrong order, they are swapped
    // I learned about bubble sort in highschool
    for (int k=0; k<count-1; k++) {
        for(int j=0; j<count-1-k; j++) {
            int temp;
            if(nums[j]>nums[j+1]) {
                temp = nums[j];
                nums[j]= nums[j+1];
                nums[j+1] = temp;
            }
        }
    }
    
    // This prints 3 last numbers
    for (int i=count-1; i>count-4; i--) {
        cout << nums[i] << endl;
    }

    return 0;
}