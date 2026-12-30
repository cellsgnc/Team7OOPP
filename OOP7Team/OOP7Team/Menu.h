/*
 * Dosya: Menu.h
 * Yazar: Celil SİĞİNÇ
 * Tarih: 24.12.2026
 * Aciklama: Konsol tabanli kullanici arayuzunu nesne tabanli olarak yonetmek
 *           icin tasarlanan Menu sinifinin bildirim dosyasi.
 *           Ana Menu, giris ve ders listeleme akislarini yonetir;
 *           rol bazli menuler polimorfik olarak User::showMenu() uzerinden cagirilir.
 */

#pragma once

#include <string>
#include "Department.h"
#include "User.h"
#include "Course.h"

class Menu {
private:
    Department& department; // Sistemdeki kullanici ve derslere erisim icin bolum referansi

    // Ekran temizleyici ve bekleme yardimcisi:
    void clearScreen() const;
    void waitForEnter() const;

    // Girdi okuyucular:
    int readInt(const std::string& prompt) const;
    std::string readString(const std::string& prompt) const;

    // Ana menu islemleri:
    void handleLogin();
    void listAllCourses() const;

public:
    // Yapici fonksiyon: Menu yalnizca mevcut bir Department nesnesi ile calisir
    Menu(Department& dept);

    // Ana dongu:
    void run();
};
