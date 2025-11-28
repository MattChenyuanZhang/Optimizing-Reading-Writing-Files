/*
 * Filename: NoFlush.cpp
 * Purpose:  To test the speed of using "endl" and using "\n" respectively
 *           Using "endl" means will perform flush at the end of endl
 * Usage:    First, run: g++ -O2 NoFlush.cpp -o NoFlush
 *           Then, run:  ./NoFlush
 */
#include <iostream>
#include <fstream>
#include <chrono>

using namespace std; // Using it to omit all "std::" repetition below
// For example, from "std::string" to only use "string"


int main()
{
    // Create test file with lines of "NUM_LINES"
    // Note: The line number should be big enough to tell the time difference
    const int NUM_LINES = 10000000;
    string line = "this is a test line"; // Create test lines
    ofstream test_with_endl("test_endl.txt"); 
    ofstream test_without_endl("test_no_endl.txt");

    // Calculate the processing time by recording starting and ending time
    auto start1 = chrono::high_resolution_clock::now(); // Record start time

    // *************************** test1 ********************************* //
    for (int i = 0; i < NUM_LINES; i++)
    {
        test_with_endl << line << endl; // Using "endl" to split each line
    }
    // ******************************************************************* //

    auto end1 = chrono::high_resolution_clock::now(); // Record end time
    cout << "With endl: "
         << chrono::duration_cast<chrono::milliseconds>(end1 - start1).count()
         << " ms\n";

    auto start2 = chrono::high_resolution_clock::now();

    // *************************** test2 ********************************* //
    for (int i = 0; i < NUM_LINES; i++)
    {
        test_without_endl << line << "\n"; // Using "\n" to split each line
    }
    // ******************************************************************* //

    auto end2 = chrono::high_resolution_clock::now();
    cout << "Without endl: "
         << chrono::duration_cast<chrono::milliseconds>(end2 - start2).count()
         << " ms\n";
}