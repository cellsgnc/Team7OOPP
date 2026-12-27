// Talha Yaşar
// Tarih: 23.12.2026
// User sınıfından türeyen öğretim elemanı sınıfı

#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"

class Instructor : public User {
private:
    std::string title; // akademik unvan (Dr., Prof. Dr. vb.)

public:
    Instructor(int userID, const std::string& name,
               const std::string& username, const std::string& password,
               const std::string& title);

    ~Instructor() override;

    // getter ve setter
    std::string getTitle() const;
    void setTitle(const std::string& title);

    // User'dan override edilen fonksiyonlar
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif // INSTRUCTOR_H
