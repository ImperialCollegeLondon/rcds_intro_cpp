// Exercise: Compute summary stats (with classes)

// Import libraries
#include <iostream>
#include <fstream>
using namespace std;

// Class collecting measurements
class Measurements {

  public:
    // Sum and number of values
    double sum = 0.0;
    double n = 0.0;
    // Method adding a new value
    void add(double x) {sum += x; n++;}
    // Method computing the mean value
    double mean() {return sum / n;}

};

// Main function
int main() {

  // Declare variables
  fstream f;
  double num;
  Measurements gravity;

  // Ope file
  f.open("../data/gravity_measurements.dat", ios::in);
  if (!f.good()) {

      cout << "Problems with the file ../data/gravity_measurements.dat" << endl;
      return -1;
  
  }
      
  // Read the numbers and compute sum 
  for (;;) {

      f >> num;
      if (f.eof()) break;
      gravity.add(num);
  }
  
  f.close();

  // Compute mean
  double mean = gravity.mean();
  cout << "Mean = " << mean << endl;

  // Save results to file
  ofstream output("results_gravity.txt");
  output << "Mean = " << mean << endl;
  output.close();
  cout << "Results saved in results_gravity.txt" << endl;
  
  return 0;

}
