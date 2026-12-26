
// Talha Yaþar
// Tarih: 24.12.2026

#include "User.h"

#include <string>
#include <stdexcept>

User::User(int userID, const std::string& name, const std::string& username, const std::string& password)
	:userID(userID), name(name), username(username), password(password)
{
	if (userID <= 0)
		throw std::invalid_argument("UserID has to be positive number. Please enter positive number");
	if (name.empty())
		throw std::invalid_argument("Name blank has to be filled,Please fill the name blank.");
	if (username.empty())
		throw std::invalid_argument("Username blank has to be filled,Please fill the username blank.");
	if (password.empty())
		throw std::invalid_argument("You cannot enter without password.Please enter your password");

}
User::~User() = default;

int User::getID() const {
	return userID;
}

std::string User::getName() const {
	return name;
}

std::string User::getUsername() const {
	return username;
}

bool User::checkAccount(const std::string& user, const std::string& pass) const {
	return(username == user && password == pass);
}

