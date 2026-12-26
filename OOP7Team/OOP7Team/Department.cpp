// Talha Yaþar
// Tarih: 26.12.2026


#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Course.h"
#include "Enrollment.h"

#include <string>
#include <vector>
#include <stdexcept>

static bool ogrenciKayitliMi(const Course* ders, int ogrenciID) {
    std::vector<Enrollment> kayitlar = ders->getEnrollments();

    for (int i = 0; i < (int)kayitlar.size(); i++) {
        if (kayitlar[i].getStudent()->getID() == ogrenciID) {
            return true;   
        }
    }
    return false;          
}

Department::Department(const std::string& name) {
    if (name.empty()) {
        throw std::invalid_argument("Bolum adi bos olamaz.");
    }
    this->name = name;
}

Department::~Department() {
    for (int i = 0; i < (int)courses.size(); i++) {
        delete courses[i];
    }
    for (int i = 0; i < (int)users.size(); i++) {
        delete users[i];   
        
    }
}

std::string Department::getName() const {
    return name;
}

void Department::addUser(User* user) {
    if (user == nullptr) {
        throw std::invalid_argument("Bos kullanici eklenemez.");
    }

    for (int i = 0; i < (int)users.size(); i++) {
        if (users[i]->getID() == user->getID()) {
            throw std::runtime_error("Bu ID zaten kullaniliyor.");
        }
        if (users[i]->getUsername() == user->getUsername()) {
            throw std::runtime_error("Bu kullanici adi zaten kullaniliyor.");
        }
    }
    users.push_back(user);   
}

void Department::addCourse(Course* course) {
    if (course == nullptr) {
        throw std::invalid_argument("Bos ders eklenemez.");
    }
    if (findByID(courses, course->getID()) != nullptr) {
        throw std::runtime_error("Bu ID'ye sahip ders zaten var.");
    }
    courses.push_back(course);
}

const std::vector<User*>& Department::getUsers() const {
    return users;
}

const std::vector<Course*>& Department::getCourses() const {
    return courses;
}

User* Department::login(const std::string& user, const std::string& pass) const {
    for (int i = 0; i < (int)users.size(); i++) {
        if (users[i]->checkAccount(user, pass)) {
            return users[i];
        }
    }
    throw std::runtime_error("Kullanici adi veya sifre hatali.");
}

Course* Department::findCourse(int courseID) const {
    Course* ders = findByID(courses, courseID);   

    if (ders == nullptr) {
        throw std::runtime_error("Ders bulunamadi: " + std::to_string(courseID));
    }
    return ders;
}

User* Department::findUser(int userID) const {
    User* kullanici = findByID(users, userID);   

    if (kullanici == nullptr) {
        throw std::runtime_error("Kullanici bulunamadi: " + std::to_string(userID));
    }
    return kullanici;
}

void Department::enroll(Student* s, int courseID) {
    if (s == nullptr) {
        throw std::invalid_argument("Gecersiz ogrenci.");
    }

    Course* ders = findCourse(courseID);

    if (ogrenciKayitliMi(ders, s->getID())) {
        throw std::runtime_error("Bu derse zaten kayitlisiniz.");
    }

    int mevcutKredi = totalCredits(s->getID());
    int yeniToplam = mevcutKredi + ders->getCredits();

    if (yeniToplam > s->getMaxCredits()) {
        throw std::runtime_error("Kredi siniri asiliyor! (" +std::to_string(yeniToplam) + "/" +std::to_string(s->getMaxCredits()) + ")");
    }

    ders->enroll(s);
}

int Department::totalCredits(int studentID) const {
    int toplam = 0;
    for (int i = 0; i < (int)courses.size(); i++) {
        if (ogrenciKayitliMi(courses[i], studentID)) {
            toplam += courses[i]->getCredits();
        }
    }
    return toplam;
}