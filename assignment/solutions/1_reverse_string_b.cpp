// Exercise: Reverse string (pointers and dynamic arrays)


// Import libraries
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// Function reversing a string
char* reverse_string(string input);

// Main function
int main() {

    // Declare variables
    string original;

    cout << "Enter a string: ";
    // cin >> original; // Read string until space
    getline(cin, original); // Read entire line including spaces

    // Reverse the string
    char* reversed = reverse_string(original);

    // Print results
    cout << "\nOriginal string: " << original << endl;
    cout << "Reversed string: " << reversed << endl;

    // Check memory used
    int n = original.length();
    cout << "\nMemory allocated for reversed: " << (n + 1) * sizeof(char) << " bytes" << endl;
    cout << "Memory used by the pointer itself: " << sizeof(reversed) << " bytes" << endl;

    // Append reversed string to existing file
    ofstream file("results_string.txt", ios::app);
    if (!file) {
        cout << "Error: Could not open file for appending.\n";
        delete[] reversed;
        return 1;
    }

    file << reversed << "\n";
    file.close();
    
    cout << "\nReversed string appended to results_string.txt\n";

    // Free allocated memory
    delete[] reversed;

    return 0;
    
}

// Function reversing a string
char* reverse_string(string input) {

    // Allocate the exact memory once, plus one char for the end of string '\0'
    int n = input.length();
    char* reversed = new char[n + 1];

    // Iterate over input and fill reversed
    for (int i = 0; i < n; i++) {
        reversed[i] = input[n - 1 - i];
    }
    reversed[n] = '\0';

    return reversed;
    
}
