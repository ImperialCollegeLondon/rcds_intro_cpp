# All executables
all: 1_reverse_string_a 2_vectors_and_functions_a 3_compute_mean_value_a 4_compute_min_max_a \
     1_reverse_string_b 2_vectors_and_functions_b 3_compute_mean_value_b 4_compute_min_max_b

# Compilation instructions: exercise a
1_reverse_string_a: 1_reverse_string_a.cpp
	g++ -std=c++17 1_reverse_string_a.cpp -o 1_reverse_string_a

2_vectors_and_functions_a: 2_vectors_and_functions_a.cpp
	g++ -std=c++17 2_vectors_and_functions_a.cpp -o 2_vectors_and_functions_a

3_compute_mean_value_a: 3_compute_mean_value_a.cpp
	g++ -std=c++17 3_compute_mean_value_a.cpp -o 3_compute_mean_value_a

4_compute_min_max_a: 4_compute_min_max_a.cpp
	g++ -std=c++17 4_compute_min_max_a.cpp -o 4_compute_min_max_a

# Compilation instructions: exercise b
1_reverse_string_b: 1_reverse_string_b.cpp
	g++ -std=c++17 1_reverse_string_b.cpp -o 1_reverse_string_b

2_vectors_and_functions_b: 2_vectors_and_functions_b.cpp 2_print_vector_b.cpp 2_inverse_vector_b.cpp
	g++ -std=c++17 2_vectors_and_functions_b.cpp 2_print_vector_b.cpp 2_inverse_vector_b.cpp -o 2_vectors_and_functions_b

3_compute_mean_value_b: 3_compute_mean_value_b.cpp
	g++ -std=c++17 3_compute_mean_value_b.cpp -o 3_compute_mean_value_b

4_compute_min_max_b: 4_compute_min_max_b.cpp
	g++ -std=c++17 4_compute_min_max_b.cpp -o 4_compute_min_max_b

# Clean instructions
clean:
	rm -f 1_reverse_string_a 2_vectors_and_functions_a 3_compute_mean_value_a 4_compute_min_max_a
	rm -f 1_reverse_string_b 2_vectors_and_functions_b 3_compute_mean_value_b 4_compute_min_max_b
	rm -f results_string.txt results_vectors.txt results_gravity.txt results_motion.txt
