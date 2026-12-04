// Exercise: Manipulate data from vector (with classes)

// Import libraries
#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

#define N 1000

// Class storing velocities and computing summary stats
class Velocities {

  public:
    // Array of velocities
    double v[N];

    // Compute mean velocity
    double mean() {
      double sum = 0;
      for (int i = 0; i < N; i++) {
        sum += v[i];
      }
      return sum / N;
    }

    // Compute standard deviation
    double std_dev() {
      double m = mean();
      double sum2 = 0;
      for (int i = 0; i < N; i++) {
        sum2 += pow(v[i] - m, 2);
      }
      return sqrt(sum2/(N-1));
    }

    // Compute minumum velocity
    double minimum() {
      double vmin = v[0];
      for (int i = 1; i < N; i++) {
        if (v[i] < vmin) {
          vmin = v[i];
        }
      }
      return vmin;
    }

    // Compute maximum velocity
    double maximum() {
      double vmax = v[0];
      for (int i = 1; i < N; i++) {
        if (v[i] > vmax) {
          vmax = v[i];
        }
      }
      return vmax;
    }

};

// Main function
int main() {

  // Decalre variables;
  Velocities velocities;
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
    velocities.v[i] = space / time;
  }
  
  // Close fle
  f.close();

  // Compute summary stats with the methods of the class
  double mean = velocities.mean();
  double std_dev = velocities.std_dev();
  double vmin = velocities.minimum();
  double vmax = velocities.maximum();
  cout << "Mean velocity = " << mean << endl;
  cout << "Standard dev = " << std_dev << endl;
  cout << "Minimum velocity = " << vmin << endl;
  cout << "Maximum velocity = " << vmax << endl;

  // Save results to file
  ofstream output("results_motion.txt");
  output << "Mean velocity = " << mean << endl;
  output << "Standard dev = " << std_dev << endl;
  output << "Minimum velocity = " << vmin << endl;
  output << "Maximum velocity = " << vmax << endl;
  output.close();
  cout << "Results saved in results_motion.txt" << endl;
  
  return 0;

}
