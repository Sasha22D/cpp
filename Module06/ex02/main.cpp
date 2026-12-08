#include <iostream>
#include <cstdlib>
#include <ctime>
#include <exception>
#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"

Base * generate(void)
{
	int r = rand() % 3;
	if (r == 0)
		return new A();
	if (r == 1)
		return new B();
	return new C();
}

void identify(Base* p)
{
	if (dynamic_cast<A*>(p) != NULL)
		std::cout << "A" << std::endl;
	else if (dynamic_cast<B*>(p) != NULL)
		std::cout << "B" << std::endl;
	else if (dynamic_cast<C*>(p) != NULL)
		std::cout << "C" << std::endl;
}

template <typename T>
static bool is_type(Base& p)
{
	try
	{
		T& t = dynamic_cast<T&>(p);
		(void)t;
		return true;
	}
	catch (std::exception const &)
	{
		return false;
	}
}

void identify(Base& p)
{
	if (is_type<A>(p))
		std::cout << "A" << std::endl;
	else if (is_type<B>(p))
		std::cout << "B" << std::endl;
	else
		std::cout << "C" << std::endl;
}

int main(void)
{
	srand(time(NULL));

	std::cout << "== identify on known objects ==" << std::endl;

	A a;
	B b;
	C c;

	std::cout << "A (ptr): ";
	identify(&a);
	std::cout << "A (ref): ";
	identify(a);
	std::cout << "B (ptr): ";
	identify(&b);
	std::cout << "B (ref): ";
	identify(b);
	std::cout << "C (ptr): ";
	identify(&c);
	std::cout << "C (ref): ";
	identify(c);

	std::cout << std::endl << "== generate + identify (10 iterations) ==" << std::endl;

	for (int i = 0; i < 10; i++)
	{
		Base* p = generate();
		std::cout << "iter " << i << " -> ptr: ";
		identify(p);
		std::cout << "iter " << i << " -> ref: ";
		identify(*p);
		delete p;
	}

	return 0;
}
