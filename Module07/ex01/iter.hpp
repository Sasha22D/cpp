#ifndef ITER_HPP
#define ITER_HPP

#include <string>
#include <iostream>

template< typename T >
void print_element(const T* element) {
	std::cout << *element << "\n";
}

template< typename T, typename F>
void iter( T *array, const int length, F f) {
	if (!array || !f) {
		std::cout << "Error in iter\n";
		return ;
	}
	for (int i = 0; i < length; i++) {
		f(array);
		array += 1;
	}
}

#endif