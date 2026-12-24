
#include "Student.h"
#include "Course.h"
#include "CourseStatus.h"
#include "Department.h"
#include "Enrollment.h"

#include <limits>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <string>


Student::Student(int userID, const std::string& name, const std::string& username, const std::string& password, int maxCredits)
	:User(userID, name, username, password), maxCredits(maxCredits)
{
	if (maxCredits <= 0)
		throw std::invalid_argument("You cannot have negative or zero credits");
}

Student::~Student() = default;

int Student::getMaxCredits() const {
	return maxCredits;
}

void Student::setMaxCredits(int maxCredits) {
	if (maxCredits <= 0) {
		throw std::invalid_argument("You cannot have negative or zero credits");
	}
	this->maxCredits = maxCredits;
}

std::string Student::getRole() const {
	return "Student";
}

void Student::printProperties() const {
	std::cout << "ID: " << getID()
		<< " | Name: " << getName()
		<< " | Role: " << getRole()
		<< " | User Name: " << getUsername()
		<< " | Maximum Credits: " << maxCredits << "\n";
}


s




