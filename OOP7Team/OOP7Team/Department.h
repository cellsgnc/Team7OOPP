// Talha Yaþar
// Tarih: 23.12.2026


#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <string>
#include <vector>

class User;
class Student;
class Instructor;
class Course;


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

   
    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;

    std::string getName() const;

    
    void addUser(User* user);
    void addCourse(Course* course);
    const std::vector<User*>& getUsers() const;
    const std::vector<Course*>& getCourses() const;


    User* login(const std::string& user, const std::string& pass) const;
    Course* findCourse(int courseID) const;
    User* findUser(int userID) const;
    void enroll(Student* s, int courseID);
    int totalCredits(int studentID) const;

  
    
};

#endif // DEPARTMENT_H