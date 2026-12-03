#ifndef BUREAUCRAT_HPP
#define BUREAUCRAT_HPP

#include <exception>
#include <string>
#include <iostream>

#include "AForm.hpp"
class AForm;

class Bureaucrat
{
public:
	class GradeTooHighException: public std::exception {
	public:
		const char* what() const throw();
	};
	class GradeTooLowException: public std::exception {
	public:
		const char* what() const throw();
	};
	Bureaucrat( const std::string& name, int grade );
	Bureaucrat( const Bureaucrat& other );
	const Bureaucrat& operator=( const Bureaucrat& other ) const;
	~Bureaucrat();
	void signForm( AForm& form );
	void executeForm( const AForm& form ) const;
	void incrementGrade();
	void decrementGrade();
	const std::string getName() const;
	int getGrade() const;
private:
	const std::string _name;
	int _grade;
};

std::ostream& operator<<( std::ostream& out, const Bureaucrat& bureaucrat );

#endif
