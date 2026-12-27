// Talha Yaşar
// Tarih: 23.12.2026
// User sınıfından türeyen öğrenci sınıfı

#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

class Student : public User {
private:
    int maxCredits; // dönemde alınabilecek max kredi

public:
    // varsayılan max kredi 30
    Student(int userID, const std::string& name,
            const std::string& username, const std::string& password,
            int maxCredits = 30);

    ~Student() override;

    // getter ve setter
    int getMaxCredits() const;
    void setMaxCredits(int maxCredits);

    // User'dan override edilen fonksiyonlar
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif // STUDENT_H
