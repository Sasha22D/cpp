#include "iter.hpp"

// Fonction prenant son argument par const reference (lecture seule)
void print_int(const int& e) {
	std::cout << e << " ";
}

// Fonction prenant son argument par non-const reference (modification)
void increment_int(int& e) {
	e += 1;
}

// Fonction prenant son argument par valeur (modifie une copie)
void print_int_by_value(int e) {
	std::cout << e << " ";
}

// Fonctions pour std::string
void print_string(const std::string& e) {
	std::cout << e << " ";
}

void append_suffix(std::string& e) {
	e += "_modifie";
}

// Structure et fonction associee
struct Point {
	int x;
	int y;
};

void print_point(const Point& e) {
	std::cout << "(" << e.x << ", " << e.y << ") ";
}

void double_point(Point& e) {
	e.x *= 2;
	e.y *= 2;
}

int main() {
	{
		int array[] = {1, 2, 3, 4, 5};
		const int length = sizeof(array) / sizeof(array[0]);

		std::cout << "Test 1 : print_int (const ref) sur un tableau d'int\n";
		std::cout << "  avant : ";
		iter(array, length, print_int);
		std::cout << "\n";

		std::cout << "Test 2 : increment_int (non-const ref) modifie le tableau\n";
		std::cout << "  avant : ";
		iter(array, length, print_int);
		iter(array, length, increment_int);
		std::cout << "  apres : ";
		iter(array, length, print_int);
		std::cout << "\n";

		std::cout << "Test 3 : print_int_by_value (par valeur)\n";
		std::cout << "  avant : ";
		iter(array, length, print_int_by_value);
		std::cout << "\n";
	}

	{
		std::string array[] = {"alpha", "beta", "gamma"};
		const int length = sizeof(array) / sizeof(array[0]);

		std::cout << "Test 4 : print_string (const ref) sur un tableau de std::string\n";
		std::cout << "  avant : ";
		iter(array, length, print_string);
		std::cout << "\n";

		std::cout << "Test 5 : append_suffix (non-const ref) modifie le tableau\n";
		std::cout << "  apres : ";
		iter(array, length, append_suffix);
		iter(array, length, print_string);
		std::cout << "\n";
	}

	{
		Point array[] = {{1, 2}, {3, 4}, {5, 6}};
		const int length = sizeof(array) / sizeof(array[0]);

		std::cout << "Test 6 : print_point (const ref) sur un tableau de structures\n";
		std::cout << "  avant : ";
		iter(array, length, print_point);
		std::cout << "\n";

		std::cout << "Test 7 : double_point (non-const ref) modifie le tableau\n";
		std::cout << "  apres : ";
		iter(array, length, double_point);
		iter(array, length, print_point);
		std::cout << "\n";
	}

	{
		const int array[] = {7, 8, 9};
		const int length = sizeof(array) / sizeof(array[0]);

		std::cout << "Test 8 : tableau const, seule une fonction en const ref compile\n";
		std::cout << "  valeurs : ";
		iter(array, length, print_int);
		std::cout << "\n";
	}

	{
		int array[] = {42};
		const int length = 0;

		std::cout << "Test 9 : iter sur un tableau de longueur 0 (aucun appel)\n";
		iter(array, length, increment_int);
		std::cout << "  valeur : ";
		iter(array, 1, print_int);
		std::cout << "\n";
	}

	return 0;
}
