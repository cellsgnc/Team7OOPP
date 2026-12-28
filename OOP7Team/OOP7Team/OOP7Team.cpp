/*
 * Dosya: OOP7Team.cpp
 * Yazar: Celil SİĞİNÇ
 * Tarih: 24.12.2026
 * Aciklama: Ders Kayit ve Not Sistemi ana giris noktasi (main).
 *           Gereksinimlere uygun baslangic verilerini (en az 2 ogretim elemani,
 *           5 ogrenci, 4 ders, her derste en az 3 degerlendirme, tum degerlendirme
 *           turleri ve notlandirma politikalari) olusturur ve Menu arayuzunu baslatir.
 */

#include <iostream>
#include "Department.h"
#include "Instructor.h"
#include "Student.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Menu.h"
#include "Exceptions.h"

// verileri oluşturan fonksiyon
void initializeSampleData(Department& dept) {
    // 1. öğreticiler
    Instructor* inst1 = new Instructor(2001, "Burak Demir", "bdemir", "1234", "Prof. Dr.");
    Instructor* inst2 = new Instructor(2002, "Kerem Deniz", "kdeniz", "1234", "Dr. Ogr. Uyesi");
    dept.addUser(inst1);
    dept.addUser(inst2);

    // 2. öğrenciler
    Student* stu1 = new Student(1001, "Ali Tas", "atas", "12345", 30);
    Student* stu2 = new Student(1002, "Ayse Yilmaz", "ayilmaz", "12345", 30);
    Student* stu3 = new Student(1003, "Mert Kara", "mkara", "12345", 30);
    Student* stu4 = new Student(1004, "Ceylin Su", "csu", "12345", 20);
    Student* stu5 = new Student(1005, "Ismail Kapi", "ikapi", "12345", 10);
    dept.addUser(stu1);
    dept.addUser(stu2);
    dept.addUser(stu3);
    dept.addUser(stu4);
    dept.addUser(stu5);

    // 3. Dersler

    // Ders 1: Nesne Tabanli Programlama I (LetterGrading, Exam + Homework + Exam)
    Course* c101 = new Course(101, "Nesne Tabanli Programlama I", 4, 3, inst1);
    c101->setPolicy(new LetterGrading());
    c101->addAssessment(new Exam("Vize", 30.0, 0.0));
    c101->addAssessment(new Homework("Odev", 20.0, 10.0));
    c101->addAssessment(new Exam("Final", 50.0, 40.0));
    dept.addCourse(c101);

    // Ders 2: Veri Yapilari (LetterGrading, Exam + Project + Exam)
    Course* c102 = new Course(102, "Veri Yapilari", 4, 4, inst1);
    c102->setPolicy(new LetterGrading());
    c102->addAssessment(new Exam("Vize", 30.0, 0.0));
    c102->addAssessment(new Project("Donem Projesi", 30.0, 10.0));
    c102->addAssessment(new Exam("Final", 40.0, 35.0));
    dept.addCourse(c102);

    // Ders 3: Numerical Methods (LetterGrading, Homework + Project + Exam)
    Course* c103 = new Course(103, "Numerical Methods", 3, 5, inst2);
    c103->setPolicy(new LetterGrading());
    c103->addAssessment(new Homework("Odev 1", 15.0, 20.0));
    c103->addAssessment(new Project("Takim Projesi", 35.0, 15.0));
    c103->addAssessment(new Exam("Final", 50.0, 40.0));
    dept.addCourse(c103);

    // Ders 4: Sayisal Tasarim (PassFailGrading, Homework + Project + Exam)
    Course* c104 = new Course(104, "Sayisal Tasarim", 2, 5, inst2);
    c104->setPolicy(new PassFailGrading());
    c104->addAssessment(new Homework("Makale Incelemesi", 25.0, 10.0));
    c104->addAssessment(new Project("Sunum Projesi", 35.0, 5.0));
    c104->addAssessment(new Exam("Final", 40.0, 50.0));
    dept.addCourse(c104);

    dept.enroll(stu1, 101);
    dept.enroll(stu2, 102);
    dept.enroll(stu1, 103);
    dept.enroll(stu3, 104);
    dept.enroll(stu4, 101);
}

int main() {
    try {
        Department department("Bilgisayar Muhendisligi");
        initializeSampleData(department);

        Menu menu(department);
        menu.run();
    }
    catch (const SystemException& ex) {
        std::cerr << "[Kritik Sistem Hatasi] " << ex.what() << "\n";
        return 1;
    }
    catch (const std::exception& ex) {
        std::cerr << "[Beklenmeyen Hata] " << ex.what() << "\n";
        return 1;
    }
    catch (...) {
        std::cerr << "[Bilinmeyen Hata] Program sonlandirildi.\n";
        return 1;
    }

    return 0;
}
