/*
 * Dosya: Menu.cpp
 * Yazar: Celil SİĞİNÇ
 * Tarih: 24.12.2026
 * Aciklama: Menu sinifinin gercekleme dosyasi. Ana Menu, Ogrenci Menusu ve
 *           Ogretim Elemani Menusu islemlerini, girdi dogrulamalarini ve
 *           try-catch hata yonetimini icerir.
 */

#include "Menu.h"
#include "Exceptions.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"

#include <iostream>
#include <iomanip>
#include <limits>
#include <vector>

Menu::Menu(Department& dept) : department(dept) {}

// ---------------- Guvenli Girdi Okuma Yardimcilari ----------------

int Menu::readInt(const std::string& prompt) const {
    std::cout << prompt;
    int value;
    if (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw InvalidInputException("Gecersiz tam sayi girisi.");
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

double Menu::readDouble(const std::string& prompt) const {
    std::cout << prompt;
    double value;
    if (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw InvalidInputException("Gecersiz ondalikli sayi girisi.");
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

std::string Menu::readString(const std::string& prompt) const {
    std::cout << prompt;
    std::string value;
    if (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw InvalidInputException("Gecersiz metin girisi.");
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

std::string Menu::readLine(const std::string& prompt) const {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    if (value.empty()) {
        throw InvalidInputException("Bos giris yapilamaz.");
    }
    return value;
}

// ---------------- Ana Menu ----------------

void Menu::run() {
    bool running = true;
    while (running) {
        std::cout << "\n==============================\n";
        std::cout << "           Ana Menu           \n";
        std::cout << "==============================\n";
        std::cout << "1. Giris yap\n";
        std::cout << "2. Dersleri listele\n";
        std::cout << "3. Cikis\n";

        try {
            int choice = readInt("Seciminiz: ");
            switch (choice) {
            case 1:
                handleLogin();
                break;
            case 2:
                listAllCourses();
                break;
            case 3:
                std::cout << "Sistemden cikis yapiliyor. Iyi gunler!\n";
                running = false;
                break;
            default:
                throw InvalidInputException("Lutfen 1 ile 3 arasinda bir secim yapiniz.");
            }
        }
        catch (const SystemException& ex) {
            std::cout << "[Hata] " << ex.what() << "\n";
        }
        catch (const std::exception& ex) {
            std::cout << "[Beklenmeyen Hata] " << ex.what() << "\n";
        }
    }
}

void Menu::handleLogin() {
    std::string username = readString("\nKullanici adini giriniz: ");
    std::string password = readString("Sifreyi giriniz: ");

    User* user = department.login(username, password);
    if (user == nullptr) {
        throw InvalidLoginException("Kullanici adi veya sifre hatali.");
    }

    std::cout << "Hos geldiniz, " << user->getName()
              << " (" << user->getRole() << ")\n";

    // UML tasarimina uygun olarak polimorfik showMenu() cagrisi yapilir.
    // (Student::showMenu ve Instructor::showMenu icinden Menu::showStudentMenu /
    //  Menu::showInstructorMenu cagrilabilir.)
    user->showMenu(department);
}

void Menu::listAllCourses() const {
    std::cout << "\n--- Acilan Dersler ---\n";
    const auto& courses = department.getCourses();
    if (courses.empty()) {
        std::cout << "Sistemde kayitli ders bulunmamaktadir.\n";
        return;
    }

    for (Course* course : courses) {
        if (course != nullptr) {
            course->printProperties();
        }
    }
}

// ---------------- Ogrenci Menusu ----------------

void Menu::showStudentMenu(Student* student) {
    if (student == nullptr) {
        throw StudentNotFoundException("Gecersiz ogrenci oturumu.");
    }

    bool loggedIn = true;
    while (loggedIn) {
        std::cout << "\n------------------------------\n";
        std::cout << "        Ogrenci Menusu        \n";
        std::cout << "------------------------------\n";
        std::cout << "1. Dersleri listele\n";
        std::cout << "2. Derse kaydol\n";
        std::cout << "3. Dersi birak\n";
        std::cout << "4. Derslerimi ve notlarimi goster\n";
        std::cout << "5. Oturumu kapat\n";

        try {
            int choice = readInt("Seciminiz: ");
            switch (choice) {
            case 1:
                listAllCourses();
                break;
            case 2:
                handleEnrollCourse(student);
                break;
            case 3:
                handleDropCourse(student);
                break;
            case 4:
                showStudentCoursesAndGrades(student);
                break;
            case 5:
                std::cout << "Oturum kapatildi.\n";
                loggedIn = false;
                break;
            default:
                throw InvalidInputException("Lutfen 1 ile 5 arasinda bir secim yapiniz.");
            }
        }
        catch (const SystemException& ex) {
            std::cout << "[Hata] " << ex.what() << "\n";
        }
        catch (const std::exception& ex) {
            std::cout << "[Beklenmeyen Hata] " << ex.what() << "\n";
        }
    }
}

void Menu::handleEnrollCourse(Student* student) {
    int courseID = readInt("\nDers kimligi: ");
    Course* course = department.findCourse(courseID);
    if (course == nullptr) {
        throw CourseNotFoundException();
    }

    department.enroll(student, courseID);

    std::cout << course->getID() << " " << course->getName()
              << " (" << course->getCredits() << " kredi) dersine kaydoldunuz.\n";
    std::cout << "Toplam kredi: " << department.totalCredits(student->getID())
              << "/" << student->getMaxCredits() << "\n";
}

void Menu::handleDropCourse(Student* student) {
    int courseID = readInt("\nBirakmak istediginiz ders kimligi: ");
    Course* course = department.findCourse(courseID);
    if (course == nullptr) {
        throw CourseNotFoundException();
    }

    course->drop(student->getID());
    std::cout << course->getID() << " " << course->getName()
              << " dersini biraktiniz.\n";
    std::cout << "Guncel toplam kredi: " << department.totalCredits(student->getID())
              << "/" << student->getMaxCredits() << "\n";
}

void Menu::showStudentCoursesAndGrades(Student* student) const {
    std::cout << "\n--- Derslerim ve Notlarim ---\n";
    student->printProperties();
    std::cout << "Toplam Kredi: " << department.totalCredits(student->getID())
              << "/" << student->getMaxCredits() << "\n\n";

    bool foundAny = false;
    for (Course* course : department.getCourses()) {
        if (course != nullptr && course->hasStudent(student->getID())) {
            foundAny = true;
            course->printStudentGrade(student->getID());
        }
    }

    if (!foundAny) {
        std::cout << "Henuz kayitli oldugunuz bir ders bulunmamaktadir.\n";
    }
}

// ---------------- Ogretim Elemani Menusu ----------------

void Menu::showInstructorMenu(Instructor* instructor) {
    if (instructor == nullptr) {
        throw UnauthorizedActionException("Gecersiz ogretim elemani oturumu.");
    }

    bool loggedIn = true;
    while (loggedIn) {
        std::cout << "\n------------------------------\n";
        std::cout << "    Ogretim Elemani Menusu    \n";
        std::cout << "------------------------------\n";
        std::cout << "1. Derslerimi goster\n";
        std::cout << "2. Degerlendirme ekle\n";
        std::cout << "3. Notlandirma politikasini degistir\n";
        std::cout << "4. Not girisini baslat\n";
        std::cout << "5. Not gir\n";
        std::cout << "6. Notlari kesinlestir\n";
        std::cout << "7. Not listesini goster\n";
        std::cout << "8. Oturumu kapat\n";

        try {
            int choice = readInt("Seciminiz: ");
            switch (choice) {
            case 1:
                showInstructorCourses(instructor);
                break;
            case 2:
                handleAddAssessment(instructor);
                break;
            case 3:
                handleChangeGradingPolicy(instructor);
                break;
            case 4:
                handleStartGrading(instructor);
                break;
            case 5:
                handleEnterScore(instructor);
                break;
            case 6:
                handleFinalizeGrades(instructor);
                break;
            case 7:
                handlePrintGradeList(instructor);
                break;
            case 8:
                std::cout << "Oturum kapatildi.\n";
                loggedIn = false;
                break;
            default:
                throw InvalidInputException("Lutfen 1 ile 8 arasinda bir secim yapiniz.");
            }
        }
        catch (const SystemException& ex) {
            std::cout << "[Hata] " << ex.what() << "\n";
        }
        catch (const std::exception& ex) {
            std::cout << "[Beklenmeyen Hata] " << ex.what() << "\n";
        }
    }
}

Course* Menu::selectInstructorCourse(Instructor* instructor) const {
    int courseID = readInt("\nIslem yapilacak ders kimligi: ");
    Course* course = department.findCourse(courseID);
    if (course == nullptr) {
        throw CourseNotFoundException();
    }

    // Ogretim elemani yalnizca kendi dersleri uzerinde islem yapabilir
    if (course->getInstructor() != instructor) {
        throw UnauthorizedActionException("Yalnizca kendi dersleriniz uzerinde islem yapabilirsiniz.");
    }
    return course;
}

void Menu::showInstructorCourses(Instructor* instructor) const {
    std::cout << "\n--- Verdigim Dersler ---\n";
    bool foundAny = false;
    for (Course* course : department.getCourses()) {
        if (course != nullptr && course->getInstructor() == instructor) {
            foundAny = true;
            course->printProperties();
        }
    }

    if (!foundAny) {
        std::cout << "Size atanmis bir ders bulunmamaktadir.\n";
    }
}

void Menu::handleAddAssessment(Instructor* instructor) {
    Course* course = selectInstructorCourse(instructor);

    std::cout << "\nDegerlendirme Turu Seciniz:\n";
    std::cout << "1. Sinav (Exam)\n";
    std::cout << "2. Odev (Homework)\n";
    std::cout << "3. Proje (Project)\n";

    int type = readInt("Seciminiz: ");
    std::string name = readLine("Degerlendirme adi (orn. Midterm): ");
    double weight = readDouble("Agirlik (%): ");

    Assessment* assessment = nullptr;
    switch (type) {
    case 1: {
        double minScore = readDouble("Asgari gecme notu (yoksa 0): ");
        assessment = new Exam(name, weight, minScore);
        break;
    }
    case 2: {
        double maxScore = readDouble("Odevin en yuksek notu (orn. 10): ");
        assessment = new Homework(name, weight, maxScore);
        break;
    }
    case 3: {
        double bonusLimit = readDouble("Ek puan (bonus) siniri (orn. 10): ");
        assessment = new Project(name, weight, bonusLimit);
        break;
    }
    default:
        throw InvalidInputException("Gecersiz degerlendirme turu.");
    }

    // addAssessment hata firlatirsa bellek sizintisini onlemek icin temizle
    try {
        course->addAssessment(assessment);
        std::cout << "Degerlendirme basariyla eklendi.\n";
    }
    catch (...) {
        delete assessment;
        throw;
    }
}

void Menu::handleChangeGradingPolicy(Instructor* instructor) {
    Course* course = selectInstructorCourse(instructor);

    std::cout << "\nNotlandirma Politikasi Seciniz:\n";
    std::cout << "1. Harf Notu (LetterGrading: AA - FF)\n";
    std::cout << "2. Gecer / Kalir (PassFailGrading: YT / YZ)\n";

    int choice = readInt("Seciminiz: ");
    GradingPolicy* policy = nullptr;
    if (choice == 1) {
        policy = new LetterGrading();
    }
    else if (choice == 2) {
        policy = new PassFailGrading();
    }
    else {
        throw InvalidInputException("Gecersiz notlandirma politikasi secimi.");
    }

    try {
        course->setPolicy(policy);
        std::cout << "Notlandirma politikasi guncellendi.\n";
    }
    catch (...) {
        delete policy;
        throw;
    }
}

void Menu::handleStartGrading(Instructor* instructor) {
    Course* course = selectInstructorCourse(instructor);
    course->startGrading();
    std::cout << course->getID() << " " << course->getName()
              << " dersi icin not girisi baslatildi (Grading).\n";
}

void Menu::handleEnterScore(Instructor* instructor) {
    Course* course = selectInstructorCourse(instructor);
    int studentID = readInt("Ogrenci numarasi (userID): ");
    int index = readInt("Degerlendirme indeksi (0'dan baslar): ");
    double score = readDouble("Not: ");

    course->enterScore(studentID, index, score);
    std::cout << "Not basariyla kaydedildi.\n";
}

void Menu::handleFinalizeGrades(Instructor* instructor) {
    Course* course = selectInstructorCourse(instructor);
    course->finalizeGrades();
    std::cout << course->getID() << " " << course->getName()
              << " dersinin notlari kesinlestirildi (Finalized).\n";
}

void Menu::handlePrintGradeList(Instructor* instructor) const {
    Course* course = selectInstructorCourse(instructor);
    std::cout << "\n";
    course->printGradeList();
}
