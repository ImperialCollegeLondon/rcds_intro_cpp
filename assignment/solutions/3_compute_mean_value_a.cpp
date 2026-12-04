// Exercise: Compute summary stats

// Import libraries
#include <iostream>
#include <fstream>
using namespace std;

// Main function
int main() {

  // Declare variables
  fstream f;
  double num;
  double sum = 0.0, n = 0.0; 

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
      sum += num;
      n++;
  }
  
  f.close();

  // Compute mean
  double mean = sum / n;
  cout << "Mean = " << mean << endl;

  // Save results to file
  ofstream output("results_gravity.txt");
  output << "Mean = " << mean << endl;
  output.close();
  cout << "Results saved in results_gravity.txt" << endl;
  
  return 0;

}