#include "ScalarConverter.hpp"
#include <iostream>
#include <cstdlib>
#include <cerrno>
#include <climits>
#include <cmath>
#include <cctype>
#include <cstring>
#include <cfloat>
#include <iomanip>

static bool is_valid_literal(const std::string &s)
{
	if (s.empty())
		return false;

	size_t i = 0;
	size_t len = s.size();

	if (s[i] == '+' || s[i] == '-')
		i++;

	if (i >= len)
		return false;

	if (len - i >= 3 && (s.compare(i, 3, "inf") == 0 || s.compare(i, 3, "nan") == 0))
	{
		i += 3;
		if (i < len && (s[i] == 'f' || s[i] == 'F'))
			i++;
		return (i == len);
	}

	bool has_digit = false;
	bool has_dot = false;
	bool has_exp = false;

	while (i < len)
	{
		char c = s[i];
		if (isdigit(c))
		{
			has_digit = true;
			i++;
		}
		else if (c == '.' && !has_dot && !has_exp)
		{
			has_dot = true;
			i++;
		}
		else if ((c == 'e' || c == 'E') && !has_exp && has_digit)
		{
			has_exp = true;
			i++;
			if (i < len && (s[i] == '+' || s[i] == '-'))
				i++;
			if (i >= len || !isdigit(s[i]))
				return false;
		}
		else if ((c == 'f' || c == 'F') && has_digit && i + 1 == len)
		{
			i++;
		}
		else
		{
			return false;
		}
	}

	return has_digit;
}

static double parse_double(const std::string &s)
{
	return strtod(s.c_str(), NULL);
}

static long long round_value(double value)
{
	if (value >= 0)
		return static_cast<long long>(value + 0.5);
	return static_cast<long long>(value - 0.5);
}

static void print_char(double value)
{
	if (isnan(value) || isinf(value))
	{
		std::cout << "Non displayable";
		return;
	}
	long long lval = round_value(value);
	if (lval < 32 || lval > 126)
	{
		std::cout << "Non displayable";
		return;
	}
	std::cout << "'" << static_cast<char>(lval) << "'";
}

static void print_int(double value)
{
	if (isnan(value) || isinf(value))
	{
		std::cout << "Overflow";
		return;
	}
	long long lval = round_value(value);
	if (lval > INT_MAX || lval < INT_MIN)
	{
		std::cout << "Overflow";
		return;
	}
	std::cout << static_cast<int>(lval);
}

static void print_float(double value)
{
	if (isnan(value))
	{
		std::cout << "nanf";
		return;
	}
	if (isinf(value))
	{
		if (value > 0)
			std::cout << "inf";
		else
			std::cout << "-inf";
		std::cout << "f";
		return;
	}
	if (value > static_cast<double>(FLT_MAX) || value < -static_cast<double>(FLT_MAX))
	{
		std::cout << "Overflow";
		return;
	}
	std::cout << std::fixed << std::setprecision(1) << static_cast<float>(value) << "f";
}

static void print_double(double value)
{
	if (isnan(value))
	{
		std::cout << "nan";
		return;
	}
	if (isinf(value))
	{
		if (value > 0)
			std::cout << "inf";
		else
			std::cout << "-inf";
		return;
	}
	if (value > DBL_MAX || value < -DBL_MAX)
	{
		std::cout << "Overflow";
		return;
	}
	std::cout << std::fixed << std::setprecision(1) << value;
}

void ScalarConverter::convert(const std::string &parameter)
{
	if (!is_valid_literal(parameter))
	{
		std::cout << "ERROR" << std::endl;
		std::cout << "not a literal" << std::endl;
		return;
	}

	double value = parse_double(parameter);

	std::cout << "char: ";
	print_char(value);
	std::cout << std::endl;

	std::cout << "int: ";
	print_int(value);
	std::cout << std::endl;

	std::cout << "float: ";
	print_float(value);
	std::cout << std::endl;

	std::cout << "double: ";
	print_double(value);
	std::cout << std::endl;
}
