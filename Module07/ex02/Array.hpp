#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <iostream>
#include <exception>

template< typename T >
class Array
{
public:
	Array();
	Array( unsigned int n );
	Array( const Array<T>& original );
	Array& operator=( const Array<T>& original );
	~Array();
	std::size_t size() const;
	T& operator[]( const std::size_t idx );
private:
	T* _element_array;
	std::size_t _size;
};

template< typename T >
Array<T>::Array(): _element_array(NULL), _size(0) {
	std::cout << "Array ctor called.\n";
}

template< typename T >
Array<T>::Array( unsigned int n ): _size(n) {
	std::cout << "Array unsigned int ctor called.\n";
	if (n > 0) {
		_element_array = new T[n];
	} else {
		_element_array = NULL;
	}
}

template< typename T >
Array<T>::Array( const Array<T>& original ): _size(original._size) {
	std::cout << "Array copy ctor called.\n";
	if (original._size > 0 ) {
		_element_array = new T[_size];
		for (std::size_t i = 0; i < _size; i++) {
			_element_array[i] = original._element_array[i];
		}
	} else {
		_element_array = NULL;
	}
}

template< typename T >
Array<T>& Array<T>::operator=( const Array<T>& original ) {
	std::cout << "Array copy assignment ctor called.\n";
	if (this != &original) {
		delete [] _element_array;
		_element_array = NULL;
		_size = original._size;
		if (_size > 0) {
			_element_array = new T[_size];
			for (std::size_t i = 0; i < _size; i++) {
				_element_array[i] = original._element_array[i];
			}
		}
	}
	return *this;
}

template< typename T >
Array<T>::~Array() {
	std::cout << "Array dtor called.\n";
	delete [] _element_array;
}

template< typename T>
std::size_t Array<T>::size() const {
	return _size;
}

template< typename T >
T& Array<T>::operator[]( const std::size_t idx ) {
	if (idx >= _size) {
		throw std::exception();
	}
	return _element_array[idx];
}

#endif