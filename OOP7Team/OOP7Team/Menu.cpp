/*
 * Dosya: Menu.cpp
 * Yazar: Celil SİĞİNÇ
 * Tarih: 24.12.2026
 * Aciklama: Menu sinifinin gercekleme dosyasi. Ana Menu, giris ve ders
 *           listeleme islemlerini, girdi dogrulamalarini ve try-catch
 *           hata yonetimini icerir. Rol bazli menuler polimorfik olarak
 *           User::showMenu() uzerinden acilir.
 */

#include "Menu.h"
#include "Exceptions.h"

#include <iostream>
#include <limits>
#include <vector>
#include <cstdlib>

Menu::Menu(Department& dept) : department(dept) {}

// Ekran temizleyici ve bekleme yardimcisi:
void Menu::clearScreen() const {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void Menu::waitForEnter() const {
    std::cout << "\nDevam etmek icin Enter'a basiniz...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

// Girdi okuyucular:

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

// Ana menu:

void Menu::run() {
    bool running = true;
    while (running) {
        clearScreen();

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
                waitForEnter();
                break;
            case 3:
                std::cout << "Sistemden cikis yapiliyor. Iyi gunler!\n\n";
                running = false;
                break;
            default:
                throw InvalidInputException("Lutfen 1 ile 3 arasinda bir secim yapiniz.");
            }
        }
        catch (const SystemException& ex) {
            std::cout << "[Hata] " << ex.what() << "\n\n";
            waitForEnter();
        }
        catch (const std::exception& ex) {
            std::cout << "[Beklenmeyen Hata] " << ex.what() << "\n\n";
            waitForEnter();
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

    // Polymorphism menu cagirma:
    user->showMenu(department);
}

void Menu::listAllCourses() const {
    std::cout << "\n--- Acilan Dersler ---\n";
    const std::vector<Course*>& courses = department.getCourses();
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
