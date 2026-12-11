#include "iter.hpp"

void print_int_array(const int *array, const int length) {
	std::cout << "[";
	for (int i = 0; i < length; i++) {
		std::cout << array[i];
		if (i < length - 1)
			std::cout << ", ";
	}
	std::cout << "]\n";
}

void print_string_array(const std::string *array, const int length) {
	std::cout << "[";
	for (int i = 0; i < length; i++) {
		std::cout << "\"" << array[i] << "\"";
		if (i < length - 1)
			std::cout << ", ";
	}
	std::cout << "]\n";
}

void increment_int(int *element) {
	*element += 1;
}

void zero_int(int *element) {
	*element = 0;
}

void append_suffix(std::string *element) {
	*element += " (modifie)";
}

struct Point {
	int x;
	int y;
};

void double_point(Point *element) {
	element->x *= 2;
	element->y *= 2;
}

void print_point_array(const Point *array, const int length) {
	std::cout << "[";
	for (int i = 0; i < length; i++) {
		std::cout << "(" << array[i].x << ", " << array[i].y << ")";
		if (i < length - 1)
			std::cout << ", ";
	}
	std::cout << "]\n";
}

int main() {
	{
		int array[] = {1, 2, 3, 4, 5};
		const int length = sizeof(array) / sizeof(array[0]);

		std::cout << "Test 1 : increment_int sur un tableau d'int\n";
		std::cout << "  avant : ";
		print_int_array(array, length);
		iter(array, length, increment_int);
		std::cout << "  apres : ";
		print_int_array(array, length);
		std::cout << "\n";
	}

	{
		int array[] = {10, 20, 30};
		const int length = sizeof(array) / sizeof(array[0]);

		std::cout << "Test 2 : zero_int sur un tableau d'int\n";
		std::cout << "  avant : ";
		print_int_array(array, length);
		iter(array, length, zero_int);
		std::cout << "  apres : ";
		print_int_array(array, length);
		std::cout << "\n";
	}

	{
		std::string array[] = {"alpha", "beta", "gamma"};
		const int length = sizeof(array) / sizeof(array[0]);

		std::cout << "Test 3 : append_suffix sur un tableau de std::string\n";
		std::cout << "  avant : ";
		print_string_array(array, length);
		iter(array, length, append_suffix);
		std::cout << "  apres : ";
		print_string_array(array, length);
		std::cout << "\n";
	}

	{
		Point array[] = {{1, 2}, {3, 4}, {5, 6}};
		const int length = sizeof(array) / sizeof(array[0]);

		std::cout << "Test 4 : double_point sur un tableau de structures\n";
		std::cout << "  avant : ";
		print_point_array(array, length);
		iter(array, length, double_point);
		std::cout << "  apres : ";
		print_point_array(array, length);
		std::cout << "\n";
	}

	{
		int array[] = {42};
		const int length = 0;

		std::cout << "Test 5 : iter sur un tableau de longueur 0\n";
		std::cout << "  avant : ";
		print_int_array(array, 1);
		iter(array, length, zero_int);
		std::cout << "  apres : ";
		print_int_array(array, 1);
		std::cout << "\n";
	}

	return 0;
}
