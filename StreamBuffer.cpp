/*
 * Filename: StreamBuffer.cpp
 * Purpose:  To test the speed of different reading file codes
 *           Test1: simply using getline()
 *           Test2: read streambuffer from ifstream first, then transfer stream
 *                  buffer into string.
 *           Test3: extract the characters from the streambuffer using sgetn()
 * Usage:    First, run: g++ -O2 StreamBuffer.cpp -o StreamBuffer
 *           Then, run:  ./StreamBuffer
 */

#include <chrono>
#include <sstream>
#include <fstream>
#include <iostream>

using namespace std; // Using it to omit all "std::" repetition below
// For example, from "std::string" to only use "string"

int main()
{
    // First, let's create test file with lines of "NUM_LINES"
    const int NUM_LINES = 100000000;
    string line = "this is a test line"; // Create test lines
    ofstream test1("test1.txt"); // 3 files to avoid influence to another test
    ofstream test2("test2.txt"); 
    ofstream test3("test3.txt");

    for (int i = 0; i < NUM_LINES; i++)
    {
        test1 << line << "\n"; // Write into test files respectively
        test2 << line << "\n";
        test3 << line << "\n";
    }

    test1.close(); // Close test file to avoid caching.
    test2.close();
    test3.close();

    // Calculate the processing time by recording starting and ending time
    auto start1 = chrono::high_resolution_clock::now(); // Record start time

    // *************************** test1 ********************************* //
    ifstream ifstream1("test1.txt"); // Open the ifstream fron our test file
    string content1;
    // Write the string by using getline() to write each line into it
    while (getline(ifstream1, line))
    {
        content1 += line + "\n";
    }
    // ******************************************************************* //

    auto end1 = chrono::high_resolution_clock::now(); // Record end time
    cout << "test1: "
         << chrono::duration_cast<chrono::milliseconds>(end1 - start1).count()
         << " ms\n";

    auto start2 = chrono::high_resolution_clock::now();

    // *************************** test2 ********************************* //
    ifstream ifstream2("test2.txt"); // Open the ifstream fron our test file
    ostringstream buf; 
    buf << ifstream2.rdbuf(); // Read streambuffer and overload it into buf
    string content2 = buf.str(); // Transfer the streambuffer into string
    // ******************************************************************* //

    auto end2 = chrono::high_resolution_clock::now();
    cout << "test2: "
         << chrono::duration_cast<chrono::milliseconds>(end2 - start2).count()
         << " ms\n";

    auto start3 = chrono::high_resolution_clock::now();

    // *************************** test3 ********************************* //
    string content3;
    ifstream ifstream3("test3.txt"); // Open the ifstream fron our test file
    // First record the size of the ifstream
    ifstream3.seekg(0, ios::end); // Run ifstream to the end
    streamoff size = ifstream3.tellg(); // Assign the value to size
    ifstream3.seekg(0, ios::beg); // Rest ifstream to start for second reading

    // Resize the string to have the same size as ifstream
    content3.resize(static_cast<string::size_type>(size)); 
    ifstream3.rdbuf()->sgetn(&content3[0], size);
    // ******************************************************************* //

    auto end3 = chrono::high_resolution_clock::now();
    cout << "test3: "
         << chrono::duration_cast<chrono::milliseconds>(end3 - start3).count()
         << " ms\n";

    return 0;
}
