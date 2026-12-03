## Chapter 8 - Reading files, statistics and plotting

- Reading files of unknown length.
- Basic statistics: mean, standard deviation, error of the mean.
- Histograms. Writing results to file and plotting them.

Before starting we suggest to create a folder for Chapter 8 where you can save all files that will be created for the exercise
```bash
cd ~/           # Go the home directory
mkdir Chapter8  # Create the directory Chapter8
cd Chapter8     # Go inside Chapter8
```
Create a `makefile` with targets:
- `all`: compile all programs in this folder.
- `clean`: delete all programs created by `all`.

Example of `makefile`:

```makefile
all: program1

program1: exercise1.cc
  g++ exercise1.cc -o program1
  # also: g++ $< -o $@

clean:
  rm program1
```

in this way all programs will be compiled using the following command in the terminal:
```bash
$ make
```
while all programs will be eliminated by using the folloing one:
```bash
$ make clean
```

### Reading files of unknown length

In Chapter 6 we always knew how many values the file contained, e.g. `N = 1000`. In real problems this is rarely the case.
Combining `while` loops from Chapter 3 with `vector` and `push_back()` from Chapter 4, we can read any number of values.

* Copy the files `data_gravity.dat` and `data_higgs.dat` from Chapter 6 into this folder.
* Join in the following syntax in a C++ file, and save it as `read_unknown.cpp`
```c++
#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

int main() {

    // Open file
    ifstream file("data_gravity.dat");
    if (!file) {
        cout << "Error: cannot open data_gravity.dat" << endl;
        return 1;
    }

    // Read until no more numbers can be read
    vector<double> data;
    double x;
    while (file >> x) {
        data.push_back(x);
    }
    file.close();

    // Print how many values were read
    cout << "Read " << data.size() << " values" << endl;
    cout << "First value: " << data[0] << endl;
    cout << "Last value: " << data[data.size() - 1] << endl;

    return 0;

}
```
* Compile and run!
* Note `file >> x` is `true` while a number is read correctly, and `false` at the end of the file. This replaces the infinite loop with `eof()` we used in Chapter 5.

Your turn:
* Modify the program to read `data_higgs.dat`. How many values does it contain?
* For a file with two columns, such as `data_moto.dat`, the condition becomes `while (file >> x >> t)`. Try it.

### Basic statistics

Given `N` measurements `x_i`, the most common quantities are:
```
mean          = (1/N) * Sum_i x_i
std deviation = sqrt( Sum_i (x_i - mean)^2 / (N - 1) )
error of mean = std deviation / sqrt(N)
```
- The **standard deviation** says how spread out a single measurement is.
- The **error of the mean** says how precisely we know the mean. It decreases as we take more measurements.

* Join in the following syntax in a C++ file, and save it as `statistics.cpp`
```c++
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
using namespace std;

// Compute mean value
double mean(const vector<double>& v) {
    double sum = 0.0;
    for (int i = 0; i < v.size(); i++) {
        sum += v[i];
    }
    return sum / v.size();
}

// Compute standard deviation
double std_dev(const vector<double>& v) {
    double m = mean(v);
    double sum2 = 0.0;
    for (int i = 0; i < v.size(); i++) {
        sum2 += pow(v[i] - m, 2);
    }
    return sqrt(sum2 / (v.size() - 1));
}

// Main function
int main() {

    // Read data
    ifstream file("data_gravity.dat");
    if (!file) {
        cout << "Error: cannot open data_gravity.dat" << endl;
        return 1;
    }
    vector<double> data;
    double x;
    while (file >> x) {
        data.push_back(x);
    }
    file.close();

    // Compute statistics
    double m = mean(data);
    double s = std_dev(data);
    double error = s / sqrt(data.size());

    // Print results
    cout << "N = " << data.size() << endl;
    cout << "g = " << m << " +/- " << error << " m/s^2" << endl;
    cout << "Standard deviation = " << s << " m/s^2" << endl;

    return 0;

}
```
* Compile and run!

Your turn:
* Read only the first 100 values. How do the standard deviation and the error of the mean change?
* Add a function `median` that sorts a copy of the vector (use `sort_array` from Chapter 4) and returns the middle value.

### Histograms

A histogram counts how many values fall inside each interval, or *bin*. Given the minimum value `xmin` and the bin width `width`, the bin of a value `x` is
```
bin = int( (x - xmin) / width )
```
* Join in the following syntax in a C++ file, and save it as `histogram.cpp`
```c++
#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

int main() {

    // Example data
    vector<double> data = {1.2, 2.5, 2.7, 3.1, 3.3, 3.4, 3.8, 4.4, 4.9, 5.0};

    // Find minimum and maximum
    double xmin = data[0], xmax = data[0];
    for (int i = 1; i < data.size(); i++) {
        if (data[i] < xmin) xmin = data[i];
        if (data[i] > xmax) xmax = data[i];
    }

    // Prepare bins
    int nbins = 4;
    double width = (xmax - xmin) / nbins;
    vector<int> freq(nbins, 0);

    // Fill histogram
    for (int i = 0; i < data.size(); i++) {
        int bin = int((data[i] - xmin) / width);
        if (bin == nbins) bin = nbins - 1; // the maximum value goes in the last bin
        freq[bin]++;
    }

    // Write histogram to file: lower edge and frequency
    ofstream output("histogram.dat");
    for (int b = 0; b < nbins; b++) {
        output << xmin + b * width << "\t" << freq[b] << endl;
    }
    output.close();

    cout << "Histogram written to histogram.dat" << endl;

    return 0;

}
```
* Compile and run, and check the content of `histogram.dat` with `cat`.

### Plotting

The simplest plot needs no extra tool: print one `*` per count directly on the terminal.
* Add the following lines at the end of `histogram.cpp`
```c++
    // Draw histogram on screen
    for (int b = 0; b < nbins; b++) {
        cout << xmin + b * width << "\t| ";
        for (int s = 0; s < freq[b]; s++) {
            cout << "*";
        }
        cout << endl;
    }
```
* Compile and run!

When there are many counts, scale the number of stars, e.g. `int n_stars = freq[b] * 50 / freq_max;`, being `freq_max` the largest frequency.

Since the histogram is saved in a file with two columns, it can be plotted with any external tool. For instance, if `gnuplot` is installed:
```bash
gnuplot -p -e "plot 'histogram.dat' using 1:2 with boxes"
```

### Exercise 1 - Measuring gravity

Write a C++ program that analyses the gravity measurements of `data_gravity.dat`.

1. Read the values into a `vector<double>` without assuming how many there are.

2. Implement the functions `mean` and `std_dev`, passing the vector by `const` reference.

3. Print the result as `g = <mean> +/- <error of mean> m/s^2`.

4. Count how many measurements lie within one standard deviation of the mean, i.e. `|x - mean| < std`, and print the fraction.

5. Build a histogram with `20` bins between the minimum and maximum value, and write it to `histogram_gravity.dat`.

6. Draw the histogram on the terminal, scaled so the largest bin has `50` stars.

Verify:
- `N = 1000`
- `g = 9.798 +/- 0.032` m/s², standard deviation ≈ `1.009` m/s²
- Fraction within one standard deviation ≈ `0.685` (close to the `68%` expected for a Gaussian distribution)

### Exercise 2 - Higgs mass, revisited

Revisit the Higgs exercise from Chapter 6, now without knowing the number of values in advance and saving the results.

1. Read `data_higgs.dat` into a `vector<double>`.

2. Find the minimum and maximum mass with a single loop (no sorting needed this time).

3. Build a histogram with bins of `5` GeV starting at the minimum value. Compute the number of bins as `int((max - min) / 5) + 1`.

4. Fill the histogram using the formula `bin = int((x - min) / 5)`.

5. Write the lower edge and frequency of every bin to `histogram_higgs.dat`.

6. Draw the histogram on the terminal, scaled to `50` stars.

7. Find and print the bin with the highest frequency.

8. Optional: plot `histogram_higgs.dat` with `gnuplot` and compare with `images/higgs.png` from Chapter 6.

Verify:
- `N = 10000`, minimum mass `50` GeV, maximum mass `200` GeV, `31` bins
- Most frequent bin: lower edge `125` GeV, with `822` entries