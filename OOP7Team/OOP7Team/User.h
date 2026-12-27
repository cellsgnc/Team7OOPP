// Talha Yaşar
// Tarih: 23.12.2026
// Student ve Instructor için soyut temel sınıf

#ifndef USER_H
#define USER_H

#include <string>

// Department ile include çakışması olmasın diye
class Department;

class User {
private:
    int userID;
    std::string name;
    std::string username;
    std::string password;

public:
    User(int userID, const std::string& name,
         const std::string& username, const std::string& password);

    // virtual destructor (abstract base class)
    virtual ~User();

    // getterlar
    int getID() const;
    std::string getName() const;
    std::string getUsername() const;

    // kullanıcı adı ve şifre kontrolü
    bool checkAccount(const std::string& user, const std::string& pass) const;

    // alt sınıfların override edeceği fonksiyonlar
    virtual std::string getRole() const = 0;
    virtual void showMenu(Department& dept) = 0;
    virtual void printProperties() const = 0;
};

#endif // USER_H
