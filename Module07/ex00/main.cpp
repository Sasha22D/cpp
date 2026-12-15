#include <iostream>
#include <string>
#include "whatever.hpp"

int main()
{
	// Test swap
	int a = 5, b = 10;
	std::cout << "Before swap: a = " << a << ", b = " << b << std::endl;
	swap(a, b);
	std::cout << "After swap:  a = " << a << ", b = " << b << std::endl;

	// Test min
	std::cout << "min(3, 7)  = " << min(3, 7) << std::endl;
	std::cout << "min(7, 3)  = " << min(7, 3) << std::endl;
	std::cout << "min(5, 5)  = " << min(5, 5) << " (should be 2nd)" << std::endl;

	// Test max
	std::cout << "max(3, 7)  = " << max(3, 7) << std::endl;
	std::cout << "max(7, 3)  = " << max(7, 3) << std::endl;
	std::cout << "max(5, 5)  = " << max(5, 5) << " (should be 2nd)" << std::endl;

	// Test with other types
	double d1 = 3.14, d2 = 2.71;
	std::cout << "min(3.14, 2.71) = " << min(d1, d2) << std::endl;
	std::cout << "max(3.14, 2.71) = " << max(d1, d2) << std::endl;

	char c1 = 'a', c2 = 'z';
	swap(c1, c2);
	std::cout << "After swap: c1 = " << c1 << ", c2 = " << c2 << std::endl;

	// Test with std::string (comme dans l'exemple du sujet)
	std::string s1 = "chaine1";
	std::string s2 = "chaine2";
	swap(s1, s2);
	std::cout << "s1 = " << s1 << ", s2 = " << s2 << std::endl;
	std::cout << "min( s1, s2 ) = " << ::min(s1, s2) << std::endl;
	std::cout << "max( s1, s2 ) = " << ::max(s1, s2) << std::endl;

	return 0;
}
