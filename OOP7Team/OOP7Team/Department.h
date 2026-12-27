// Talha Yaşar
// Tarih: 23.12.2026
// bölüm, kullanıcılar ve dersleri tutan sınıf

#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <string>
#include <vector>

// ileri tanımlamalar
class User;
class Student;
class Instructor;
class Course;

// ID ile vektör içinde arama yapan template fonksiyon
template <typename T>
T* findByID(const std::vector<T*>& list, int id) {
    for (T* item : list) {
        if (item != nullptr && item->getID() == id) {
            return item;
        }
    }
    return nullptr;
}

class Department {
private:
    std::string name;
    std::vector<User*> users;
    std::vector<Course*> courses;

public:
    Department(const std::string& name);

    ~Department();

    // pointer tuttuğu için kopyalamayı kapattık
    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;

    std::string getName() const;

    // kullanıcı ve ders ekleme / listeleri alma
    void addUser(User* user);
    void addCourse(Course* course);
    const std::vector<User*>& getUsers() const;
    const std::vector<Course*>& getCourses() const;

    // giriş, arama ve derse kayıt fonksiyonları
    User* login(const std::string& user, const std::string& pass) const;
    Course* findCourse(int courseID) const;
    User* findUser(int userID) const;
    void enroll(Student* s, int courseID);
    int totalCredits(int studentID) const;
};

#endif // DEPARTMENT_H
