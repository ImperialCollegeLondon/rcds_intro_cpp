## Assignment

- Recap of chapters 1 - 6: strings, vectors and functions, reading files, simple statistics.
- Each exercise has two versions: **a** (basic) and **b** (improved with pointers, separate files or classes).
- Input data is in `data/`. Solutions are in `solutions/`.

Before starting create a folder `exercises` inside `assignment`, next to `solutions`, where you will write and run all your programs
```bash
cd assignment     # Go inside the assignment folder
mkdir exercises   # Create the directory exercises
cd exercises      # Go inside exercises
```
Data files are then read from `../data/`, in the same way as in the solutions.

Create a `makefile` with targets:
- `all`: compile all programs in this folder.
- `clean`: delete all programs and results files created by `all`.

### Exercise 1a - Reverse string

Write a program `1_reverse_string_a.cpp` that:

1. Reads a full line from the keyboard with `getline`.

2. Reverses it with a function `string reverse_string(string input)`.

3. Prints the original and reversed strings, and appends the reversed one to `results_string.txt`.

### Exercise 1b - Reverse string with pointers

Copy the previous exercise into `1_reverse_string_b.cpp` and:

1. Change the function to `char* reverse_string(string input)`, building the result in a dynamic array `new char[n + 1]` (the extra character is the end of string `'\0'`).

2. Print the memory allocated, `(n + 1) * sizeof(char)`, and the size of the pointer, `sizeof(reversed)`.

3. Free the memory with `delete[]`.

### Exercise 2a - Vectors and functions

Write a program `2_vectors_and_functions_a.cpp` that:

1. Asks for the size `n` of a vector and its elements.

2. Uses a function `print_vector` to print it, and a function `inverse_vector` to compute the inverse `1 / v[i]` of each element.

3. Measures the time taken by `inverse_vector` with `chrono`.

4. Saves the original and inverse vectors to `results_vectors.txt`.

### Exercise 2b - Functions in separate files

Copy the previous exercise into `2_vectors_and_functions_b.cpp` and:

1. Move `print_vector` to `2_print_vector_b.cpp` and `inverse_vector` to `2_inverse_vector_b.cpp`, keeping only the declarations in the main file.

2. Compile the three files together:
```bash
g++ 2_vectors_and_functions_b.cpp 2_print_vector_b.cpp 2_inverse_vector_b.cpp -o 2_vectors_and_functions_b
```

### Exercise 3a - Mean value

Write a program `3_compute_mean_value_a.cpp` that:

1. Reads all the measurements of the acceleration of gravity from `../data/gravity_measurements.dat`.

2. Computes the mean value and prints it on screen.

3. Saves the result to `results_gravity.txt`.

Verify: `Mean = 9.7976`.

### Exercise 3b - Mean value with classes

Copy the previous exercise into `3_compute_mean_value_b.cpp` and:

1. Create a class `Measurements` with members `sum` and `n`, a method `add(double x)` and a method `mean()`.

2. Use `add` while reading the file, and `mean` to obtain the result.

### Exercise 4a - Mean, standard deviation, minimum and maximum

Write a program `4_compute_min_max_a.cpp` that:

1. Reads the `1000` rows of space and time from `../data/particle_motion.dat`, and computes the velocity `v = space / time` of each one.

2. Computes the mean velocity, standard deviation, minimum and maximum, and prints them on screen.

3. Saves the results to `results_motion.txt`.

Verify:
- Mean velocity = `204.377`
- Standard dev = `55.346`
- Minimum velocity = `52.3144`
- Maximum velocity = `416.481`

### Exercise 4b - Statistics with classes

Copy the previous exercise into `4_compute_min_max_b.cpp` and:

1. Create a class `Velocities` that stores the array of velocities.

2. Turn each computation into a method: `mean()`, `std_dev()`, `minimum()` and `maximum()`.

3. Check you obtain the same results as in 4a.
