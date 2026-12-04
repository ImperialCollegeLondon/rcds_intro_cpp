// Function printing a vector


// Import libraries
#include <iostream>
#include <vector>
using namespace std;

// Print elements of a vector
void print_vector(vector<double> v) {

    for (int i = 0; i < v.size(); i++) {
        cout << v[i] << " ";
    }
    cout << "\n";

}
