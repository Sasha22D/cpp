#include <iostream>
#include "Data.hpp"
#include "Serializer.hpp"

int main()
{
	Data data;
	data.id = 42;
	data.name = "sasha";
	data.value = 3.14;

	Data* original = &data;
	uintptr_t raw = Serializer::serialize(original);
	Data* deserialized = Serializer::deserialize(raw);

	std::cout << "Original address:     " << original << std::endl;
	std::cout << "Serialized value:     " << raw << std::endl;
	std::cout << "Deserialized address: " << deserialized << std::endl;

	if (deserialized == original)
		std::cout << "SUCCESS: deserialized pointer equals original pointer." << std::endl;
	else
		std::cout << "FAILURE: pointers do not match." << std::endl;

	return (deserialized == original) ? 0 : 1;
}
