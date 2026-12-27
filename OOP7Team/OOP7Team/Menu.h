/*
 * Dosya: Menu.h
 * Yazar: Celil SİĞİNÇ
 * Tarih: 24.12.2026
 * Aciklama: Konsol tabanli kullanici arayuzunu nesne tabanli olarak yonetmek
 *           icin tasarlanan Menu sinifinin bildirim dosyasi.
 *           Ana Menu, Ogrenci Menusu ve Ogretim Elemani Menusu akislarini yonetir.
 */

#pragma once

#include <string>
#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"

class Menu {
private:
    Department& department; // Sistemdeki kullanici ve derslere erisim icin bolum referansi

    //ekran temizleyici:
    void clearScreen() const;

    // girdi okuyucular:
    int readInt(const std::string& prompt) const;
    double readDouble(const std::string& prompt) const;
    std::string readString(const std::string& prompt) const;
    std::string readLine(const std::string& prompt) const;

    // Ana menü:
    void handleLogin();
    void listAllCourses() const;

    // öğrenci menu:
    void handleEnrollCourse(Student* student);
    void handleDropCourse(Student* student);
    void showStudentCoursesAndGrades(Student* student) const;

    // öğretici menü:
    Course* selectInstructorCourse(Instructor* instructor) const;
    void showInstructorCourses(Instructor* instructor) const;
    void handleAddAssessment(Instructor* instructor);
    void handleChangeGradingPolicy(Instructor* instructor);
    void handleStartGrading(Instructor* instructor);
    void handleEnterScore(Instructor* instructor);
    void handleFinalizeGrades(Instructor* instructor);
    void handlePrintGradeList(Instructor* instructor) const;

public:
    // Yapici fonksiyon: Menu yalnizca mevcut bir Department nesnesi ile calisir
    Menu(Department& dept);

    // ana döngü:
    void run();

    // Rol bazli menuler (Student::showMenu ve Instructor::showMenu icinden de cagrilabilir)
    void showStudentMenu(Student* student);
    void showInstructorMenu(Instructor* instructor);
};
