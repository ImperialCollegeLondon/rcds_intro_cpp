## Chapter 7 - Memory and classes

- Stack and heap memory. Passing by value and by reference.
- Classes with constructors, destructors and private members.
- Classes that manage their own memory.

Before starting we suggest to create a folder for Chapter 7 where you can save all files that will be created for the exercise
```bash
cd ~/           # Go the home directory
mkdir Chapter7  # Create the directory Chapter7
cd Chapter7     # Go inside Chapter7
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

### Stack and heap

In Chapter 5 we created arrays in two different ways. It is worth now understanding where in memory each of them lives.

- **Stack**: variables declared normally, e.g. `double a[5];`. Their size must be known when compiling, and they are freed automatically when the function ends.
- **Heap**: memory requested while the program runs with `new`, e.g. `double* b = new double[n];`. The size can be decided at run time, but **we** are responsible for freeing it with `delete[]`.

* Join in the following syntax in a C++ file, and save it as `stack_heap.cpp`
```c++
#include <iostream>
using namespace std;

int main() {

    // Stack array: size fixed at compile time
    double a[5] = {1, 2, 3, 4, 5};

    // Heap array: size decided at run time
    int n;
    cout << "Enter size of the array: ";
    cin >> n;
    double* b = new double[n];
    for (int i = 0; i < n; i++) {
        b[i] = 1.5 * i;
    }

    // Compare sizes
    cout << "sizeof(a) = " << sizeof(a) << " bytes" << endl;
    cout << "sizeof(b) = " << sizeof(b) << " bytes" << endl;

    // Print the type of each variable
    cout << "type of a: " << typeid(a).name() << endl; // A5_d  ->  double [5]
    cout << "type of b: " << typeid(b).name() << endl; // Pd    ->  double*

    // This answers the README question directly.
    // a is an array of 5 doubles, so sizeof(a) = 5 × 8 = 40 bytes.
    // b is a pointer to a double, so sizeof(b) is the size of a memory address, 8 bytes on 64-bit machines, however many elements new allocated.

    // Free heap memory
    delete[] b;

    return 0;

}
```
* Compile and run!

Your turn:
* Why does `sizeof(b)` not depend on `n`? (Hint: what type is `b`?)
* Try `n = 100000000`. Does the program still work? Try now a stack array of that size, `double c[100000000];`. What happens?
* If we forget `delete[] b;`, the memory is never given back to the system. This is called a *memory leak*.

With `g++` or `clang`, which is what you'll get on Mac, Linux and Codespaces, the names come out in a short coded form, called "mangled" names. Compiled and ran it to check:
```bash
./stack_heap | c++filt -t
```
### Passing by value and by reference

When a variable is passed to a function **by value**, the function receives a full copy. When it is passed **by reference** (`&`), the function works on the original, and no copy is made.
For large objects this makes a real difference.

* Join in the following syntax in a C++ file, and save it as `value_reference.cpp`
```c++
#include <iostream>
#include <vector>
#include <chrono>
using namespace std;
using namespace std::chrono;

// Pass by value: the whole vector is copied
double sum_by_value(vector<double> v) {
    double sum = 0.0;
    for (int i = 0; i < v.size(); i++) {
        sum += v[i];
    }
    return sum;
}

// Pass by reference: no copy, const means the function cannot modify v
double sum_by_reference(const vector<double>& v) {
    double sum = 0.0;
    for (int i = 0; i < v.size(); i++) {
        sum += v[i];
    }
    return sum;
}

// Main function
int main() {

    // Large vector with 10 million elements equal to 1
    vector<double> big(10000000, 1.0);

    // Time both versions
    auto t1 = high_resolution_clock::now();
    double s1 = sum_by_value(big);
    auto t2 = high_resolution_clock::now();
    double s2 = sum_by_reference(big);
    auto t3 = high_resolution_clock::now();

    // Print results
    cout << "By value:     " << s1 << " in " << duration_cast<milliseconds>(t2 - t1).count() << " ms" << endl;
    cout << "By reference: " << s2 << " in " << duration_cast<milliseconds>(t3 - t2).count() << " ms" << endl;

    return 0;

}
```
* Compile and run!

Your turn:
* Remove `const` from `sum_by_reference` and add the line `v[0] = 100;` inside it. Print `big[0]` in the `main` after the call. What happened?
* Put `const` back. What does the compiler say now?

### Constructors and destructors

In Chapter 6 we created the class `Rectangle` and set its dimensions with `set_dimensions()`.
A **constructor** is a special method with the same name as the class, called automatically when an object is created.
A **destructor**, written with `~` in front of the class name, is called automatically when the object is destroyed, for instance when the function where it was created ends.

We can also make members **private**, so they can only be accessed through the methods of the class.

* Join in the following syntax in a C++ file, and save it as `data_array.cpp`
```c++
#include <iostream>
using namespace std;

class DataArray {

   private:
      // Number of elements
      int n;
      // Pointer to the memory on the heap
      double* data;

   public:
      // Constructor: allocates memory
      DataArray(int size) {
         n = size;
         data = new double[n];
         for (int i = 0; i < n; i++) {
            data[i] = 0.0;
         }
         cout << "Allocated " << n << " doubles" << endl;
      }

      // Destructor: frees memory
      ~DataArray() {
         delete[] data;
         cout << "Freed " << n << " doubles" << endl;
      }

      // Methods
      int size() {return n;}
      void set(int i, double value) {data[i] = value;}
      double get(int i) {return data[i];}

};

// Main function
int main() {

   // Create object, the constructor is called here
   DataArray arr(5);

   // Fill and print
   for (int i = 0; i < arr.size(); i++) {
      arr.set(i, i * i);
   }
   for (int i = 0; i < arr.size(); i++) {
      cout << arr.get(i) << " ";
   }
   cout << endl;

   // No delete needed: the destructor is called when main ends
   return 0;

}
```
* Compile and run! Look at the order of the messages.

Your turn:
* Add the line `cout << arr.data[0] << endl;` in the `main`. What does the compiler say? Why?
* Create a second object inside a pair of braces `{ DataArray tmp(3); }` in the middle of the `main`. When is its destructor called?
* Add a method `mean()` that returns the mean value of the elements.

Note: be careful not to copy objects of this class, e.g. `DataArray b = arr;`. Both objects would point to the same memory, and it would be freed twice.
How to handle this properly (the "rule of three") is left for more advanced courses.

### Exercise 1 - Rectangles on the heap

Write a C++ program that creates an array of rectangles with dynamic memory.

1. Create a class `Rectangle` with **private** members `width` and `height`.

2. Implement a default constructor `Rectangle()` that sets both dimensions to `1.0`, and a constructor `Rectangle(double w, double h)`.

3. Implement the methods `set_dimensions(double w, double h)`, `area()` and `perimeter()`.

4. Add a destructor that prints `Rectangle destroyed` on screen.

5. Move the class to a header file `rectangle.hpp` and include it from `exercise1.cpp`.

6. In the `main`, ask the user for an integer `n` and create a dynamic array `Rectangle* recs = new Rectangle[n];`.

7. Give rectangle `i` the dimensions `(i + 1, 2 * (i + 1))`, print the area and perimeter of each one, and the total area.

8. Free the memory with `delete[]`. How many times is the destructor called?

Verify, for `n = 3`, a total area of `2 + 8 + 18 = 28`.

### Exercise 2 - A class for datasets

Write a C++ program with a class that reads data from a file and computes simple statistics.

1. Copy the file `data_gravity.dat` from Chapter 6 into this folder. It contains `1000` measurements of the acceleration of gravity `g`.

2. Create a class `Dataset` with private members `int n` and `double* data`.

3. Implement a constructor `Dataset(string filename, int size)` that allocates `data` with `new`, opens the file, checks it with `good()`, and reads the values.

4. Implement a destructor that frees the memory.

5. Implement the methods `mean()`, `std_dev()`, `minimum()` and `maximum()`. Use the standard deviation with `N - 1`, as in Chapter 6.

6. In the `main`, create a `Dataset` for `data_gravity.dat` and print all results.

7. Add the program to your `makefile`.

Verify:
- Mean ≈ `9.798` m/s²
- Standard deviation ≈ `1.009` m/s²
- Minimum ≈ `6.796` m/s², maximum ≈ `13.483` m/s²