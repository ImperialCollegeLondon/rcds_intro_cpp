// RCDS introductoin to c++
// Advanced - rectilinear movement

// Import libraries
#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

#define N 1000

// Main function
int main() {

  // Decalre variables;
  double v[N];
  double spazio, tempo;

  // Open datafile
  fstream f;
  f.open("../data/particle_motion.dat", ios::in);

  if (!f.good()) {
    cerr << "Error reading file ../data/particle_motion.dat" << endl;
    return 1;
  }

  // Reading data
  for (int i = 0; i < N; i++) {
    f >> spazio >> tempo;
    v[i] = spazio / tempo;
  }
  
  // Close fle
  f.close();

  // Compute mean velocity
  double sum = 0;
  for (int i = 0; i < N; i++) {
    sum += v[i];
  }
  double vmedia = sum / N;
  cout << "Mean velocity = " << vmedia << endl;

  // Compute standard deviation
  double sum2 = 0;
  for (int i = 0; i < N; i++){
    sum2 += pow(v[i] - vmedia, 2);
  }
  double sigma = sqrt(sum2/(N-1));
  cout << "Standard dev = " << sigma << endl;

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
  output << "Mean velocity = " << vmedia << endl;
  output << "Standard dev = " << sigma << endl;
  output << "Minimum velocity = " << vmin << endl;
  output << "Maximum velocity = " << vmax << endl;
  output.close();
  cout << "Results saved in results_motion.txt" << endl;
  
  return 0;

}