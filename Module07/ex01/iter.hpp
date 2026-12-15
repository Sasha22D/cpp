#ifndef ITER_HPP
#define ITER_HPP

#include <string>
#include <iostream>

template< typename T, typename F>
void iter( T *array, const int length, F f) {
	if (!array) {
		std::cout << "Error in iter\n";
		return ;
	}
	for (int i = 0; i < length; i++) {
		f(array[i]);
	}
}

#endif