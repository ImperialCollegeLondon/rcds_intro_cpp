// Exercise: Manipulate data from vector

// Import libraries
#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

// Main function
int main() {

  // Decalre variables;
  #define N 1000
  double v[N];
  double space, time;

  // Open datafile
  fstream f;
  f.open("../data/particle_motion.dat", ios::in);

  if (!f.good()) {
    cerr << "Error reading file ../data/particle_motion.dat" << endl;
    return 1;
  }

  // Reading data
  for (int i = 0; i < N; i++) {
    f >> space >> time;
    v[i] = space / time;
  }
  
  // Close fle
  f.close();

  // Compute mean velocity
  double sum = 0;
  for (int i = 0; i < N; i++) {
    sum += v[i];
  }
  double mean = sum / N;
  cout << "Mean velocity = " << mean << endl;

  // Compute standard deviation
  double sum2 = 0;
  for (int i = 0; i < N; i++){
    sum2 += pow(v[i] - mean, 2);
  }
  double std = sqrt(sum2/(N-1));
  cout << "Standard dev = " << std << endl;

  // Compute minumum velocity
  double vmin = v[0];
  for (int i = 1; i < N; i++) {
    if (v[i] < vmin) {
      vmin = v[i];
    }
  }
  cout << "Minimum velocity = " << vmin << endl;

  // Compute maximum velocity
  double vmax = v[0];
  for (int i = 1; i < N; i++) {
    if (v[i] > vmax) {
      vmax = v[i];
    }
  }
  cout << "Maximum velocity = " << vmax << endl;

  // Save results to file
  ofstream output("results_motion.txt");
  output << "Mean velocity = " << mean << endl;
  output << "Standard dev = " << std << endl;
  output << "Minimum velocity = " << vmin << endl;
  output << "Maximum velocity = " << vmax << endl;
  output.close();
  cout << "Results saved in results_motion.txt" << endl;
  
  return 0;

}