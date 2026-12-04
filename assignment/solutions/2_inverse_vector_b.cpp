// Function computing the inverse of a vector


// Import libraries
#include <vector>
#include <stdexcept>
using namespace std;

// Compute inverse of a vector
vector<double> inverse_vector(vector<double> v) {

    for (int i = 0; i < v.size(); i++) {
        if (v[i] == 0) throw runtime_error("\nDivision by zero in inverse_vector");
        v[i] = 1.0 / v[i];
    }
    
    return v;

}
