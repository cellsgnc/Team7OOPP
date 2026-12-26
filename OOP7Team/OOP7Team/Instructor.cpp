// Talha Yaþar
// Tarih: 26.12.2026


#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

static Course* kendiDersiniBul(Department& dept, const Instructor* hoca) {
    int dersID;
    std::cout << "Ders kimligi: ";
    std::cin >> dersID;

    Course* ders = dept.findCourse(dersID);   

    if (ders->getInstructor() == nullptr ||
        ders->getInstructor()->getID() != hoca->getID()) {
        throw std::runtime_error("Bu ders size ait degil!");
    }
    return ders;
}

Instructor::Instructor(int userID, const std::string& name,const std::string& username, const std::string& password,const std::string& title)
    : User(userID, name, username, password)
{
    if (title.empty()) {
        throw std::invalid_argument("Unvan bos olamaz.");
    }
    this->title = title;
}


Instructor::~Instructor() {
}

std::string Instructor::getTitle() const {
    return title;
}

void Instructor::setTitle(const std::string& title) {
    if (title.empty()) {
        throw std::invalid_argument("Unvan bos olamaz.");
    }
    this->title = title;
}

std::string Instructor::getRole() const {
    return "Instructor";
}


void Instructor::printProperties() const {
    std::cout << "ID         : " << getID() << std::endl;
    std::cout << "Ad Soyad   : " << title << " " << getName() << std::endl;
    std::cout << "Kullanici  : " << getUsername() << std::endl;
}
void Instructor::showMenu(Department& dept) {
    int secim = 0;

    while (secim != 8) {
        std::cout << "\n===== Ogretim Elemani Menusu =====" << std::endl;
        std::cout << "1. Derslerimi goster" << std::endl;
        std::cout << "2. Degerlendirme ekle" << std::endl;
        std::cout << "3. Notlandirma politikasini degistir" << std::endl;
        std::cout << "4. Not girisini baslat" << std::endl;
        std::cout << "5. Not gir" << std::endl;
        std::cout << "6. Notlari kesinlestir" << std::endl;
        std::cout << "7. Not listesini goster" << std::endl;
        std::cout << "8. Oturumu kapat" << std::endl;
        std::cout << "Seciminiz: ";
        std::cin >> secim;

      if (std::cin.fail()) {
       std::cin.clear();
       std::cin.ignore(1000, '\n');
       std::cout << "Lutfen bir sayi giriniz!" << std::endl;
       secim = 0;
            continue;
        }

     try {
      switch (secim) {
            case 1: {
            std::vector<Course*> dersler = dept.getCourses();
             bool dersVar = false;
            for (int i = 0; i < (int)dersler.size(); i++) {
            Instructor* dersinHocasi = dersler[i]->getInstructor();
            if(dersinHocasi != nullptr && dersinHocasi->getID() == getID()) {
               dersler[i]->printProperties();
               dersVar = true;
         }
      }

        if (!dersVar) {
            std::cout << "Size ait ders yok." << std::endl;
                }
        break;
            }

            case 2: {
                Course* ders = kendiDersiniBul(dept, this);
                int tur;
                std::string ad;
                double agirlik;

                std::cout << "Tur (1: Sinav, 2: Odev, 3: Proje): ";
                std::cin >> tur;
                std::cout << "Degerlendirme adi: ";
                std::cin >> ad;             
                std::cout << "Agirlik (%): ";
                std::cin >> agirlik;

                Assessment* yeni = nullptr;  

                if (tur == 1) {
                    double minNot;
                    std::cout << "Gecmek icin minimum not (yoksa 0): ";
                    std::cin >> minNot;
                    yeni = new Exam(ad, agirlik, minNot);
                }
                else if (tur == 2) {
                    double maxNot;
                    std::cout << "Odevin en yuksek notu (orn. 10): ";
                    std::cin >> maxNot;
                    yeni = new Homework(ad, agirlik, maxNot);
                }
                else if (tur == 3) {
                    double bonus;
                    std::cout << "Ek puan siniri (orn. 10): ";
                    std::cin >> bonus;
                    yeni = new Project(ad, agirlik, bonus);
                }
                else {
                    throw std::invalid_argument("Gecersiz tur secimi.");
                }

                try {
                    ders->addAssessment(yeni);
                    std::cout << "Degerlendirme eklendi." << std::endl;
                }
                catch (...) {
                    delete yeni;   
                    throw;         
                }
                break;
            }

            case 3: {
                Course* ders = kendiDersiniBul(dept, this);

                int tur;
                std::cout << "Politika (1: Harf Notu, 2: Yeterli/Yetersiz): ";
                std::cin >> tur;

                GradingPolicy* politika = nullptr;

                if (tur == 1) {
                    politika = new LetterGrading();
                }
                else if (tur == 2) {
                    politika = new PassFailGrading();
                }
                else {
                    throw std::invalid_argument("Gecersiz politika secimi.");
                }

                try {
                    ders->setPolicy(politika);
                    std::cout << "Politika degistirildi." << std::endl;
                }
                catch (...) {
                    delete politika;
                    throw;
                }
                break;
            }

            case 4: {
                Course* ders = kendiDersiniBul(dept, this);
                ders->startGrading();
                std::cout << "Not girisi baslatildi." << std::endl;
                break;
            }

            case 5: {
                Course* ders = kendiDersiniBul(dept, this);

                std::vector<Assessment*> liste = ders->getAssessments();
                for (int i = 0; i < (int)liste.size(); i++) {
                    std::cout << i << ") " << liste[i]->getName()
                        << " (en fazla " << liste[i]->getMaxScore() << ")"
                        << std::endl;
                }

                int ogrNo, sira;
                double not_;
                std::cout << "Ogrenci no: ";
                std::cin >> ogrNo;
                std::cout << "Degerlendirme sirasi: ";
                std::cin >> sira;
                std::cout << "Not: ";
                std::cin >> not_;

               
                ders->enterScore(ogrNo, sira, not_);
                std::cout << "Not kaydedildi." << std::endl;
                break;
            }

            case 6: {
                Course* ders = kendiDersiniBul(dept, this);
                ders->finalizeGrades();
                std::cout << "Notlar kesinlestirildi." << std::endl;
                break;
            }

            case 7: {
                Course* ders = kendiDersiniBul(dept, this);
                ders->printGradeList();
                break;
            }

            case 8:
                std::cout << "Oturum kapatildi." << std::endl;
                break;

            default:
                std::cout << "Gecersiz secim!" << std::endl;
            }
        }
        catch (const std::exception& e) {
            std::cout << "Hata: " << e.what() << std::endl;
        }
    }
}