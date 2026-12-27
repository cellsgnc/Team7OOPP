// Talha Yaşar
// Tarih: 26.12.2026
// Instructor sınıfının fonksiyonları ve öğretim elemanı konsol menüsü.
// Öğretim elemanı burada yalnızca kendi verdiği dersleri yönetir .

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

//  Kullanıcıdan ders ID'si alır, dersi bulur ve bu hocaya ait mi kontrol eder.
// Başka bir hocanın dersinde işlem yapılmasını engellemek için static olarak sadece bu dosyada kullanılır.
static Course* kendiDersiniBul(Department& dept, const Instructor* hoca) {
    int dersID;
    std::cout << "Ders kimligi: ";
    std::cin >> dersID;

    // Ders yoksa findCourse hata fırlatır
    Course* ders = dept.findCourse(dersID);

    // Dersin hocası atanmamışsa veya ID bu hocayla uyuşmuyorsa işleme izin vermez.
    if (ders->getInstructor() == nullptr ||
        ders->getInstructor()->getID() != hoca->getID()) {
        throw std::runtime_error("Bu ders size ait degil!");
    }
    return ders;
}

// User kısmını başlatır ve  unvan boş değilse title alanına kaydeder.
Instructor::Instructor(int userID, const std::string& name,const std::string& username, const std::string& password,const std::string& title)
    : User(userID, name, username, password)
{
    if (title.empty()) {
        throw std::invalid_argument("Unvan bos olamaz.");
    }
    this->title = title;
}

// Öğretim elemanına ait ekstra dinamik bellek olmadığı için gövdesi boş
Instructor::~Instructor() {
}

// Akademik unvanı döndürür.
std::string Instructor::getTitle() const {
    return title;
}

// Akademik unvanı günceller ve boş string girilirse hata fırlatır
void Instructor::setTitle(const std::string& title) {
    if (title.empty()) {
        throw std::invalid_argument("Unvan bos olamaz.");
    }
    this->title = title;
}

// Rol bilgisini Instructor olarak döndürür
std::string Instructor::getRole() const {
    return "Instructor";
}

// Öğretim elemanının ID, unvan + ad soyad ve kullanıcı adı bilgilerini yazdırır.
void Instructor::printProperties() const {
    std::cout << "ID         : " << getID() << std::endl;
    std::cout << "Ad Soyad   : " << title << " " << getName() << std::endl;
    std::cout << "Kullanici  : " << getUsername() << std::endl;
}

// Öğretim elemanı menüsü. Kullanıcı 8'i seçip oturumu kapatana kadar döngü sürer.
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

      // Sayı yerine harf girilirse cin'in hata durumunu sıfırlayıp tampondaki hatalı girişi temizlesini sağlar.
      if (std::cin.fail()) {
       std::cin.clear();
       std::cin.ignore(1000, '\n');
       std::cout << "Lutfen bir sayi giriniz!" << std::endl;
       secim = 0;
            continue;
        }

     // Ders işlemlerinde fırlatılan hataları yakalayıp menünün kapanmamasını sağlar.
     try {
      switch (secim) {
            // Bölümdeki dersleri tarayıp sadece bu öğretim elemanının verdiği dersleri listeler.
            case 1: {
            std::vector<Course*> dersler = dept.getCourses();
             bool dersVar = false;
            for (int i = 0; i < (int)dersler.size(); i++) {
            Instructor* dersinHocasi = dersler[i]->getInstructor();
            // Null kontrolü yaparak ID eşleşmesine bak
            if(dersinHocasi != nullptr && dersinHocasi->getID() == getID()) {
               dersler[i]->printProperties();
               dersVar = true;
         }
      }

        // Hiç dersi yoksa kullanıcıyı bilgilendirme yazısı çıkartır.
        if (!dersVar) {
            std::cout << "Size ait ders yok." << std::endl;
                }
        break;
            }

            //  Seçilen kendi dersine yeni değerlendirme ekler. 
            // Örnek olarak Proje veya Exam ekleyebilir.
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

                // Polymorphism: seçilen türe göre farklı alt sınıf oluşturulup Assessment* pointer'ında tutulur.
                Assessment* yeni = nullptr;

                if (tur == 1) {
                    // Sınav: opsiyonel geçme baraj puanı (minScore) ister.
                    double minNot;
                    std::cout << "Gecmek icin minimum not (yoksa 0): ";
                    std::cin >> minNot;
                    yeni = new Exam(ad, agirlik, minNot);
                }
                else if (tur == 2) {
                    // Ödev: Hangi puan üzerinden değerlendirileceğini (maxScore) ister.
                    double maxNot;
                    std::cout << "Odevin en yuksek notu (orn. 10): ";
                    std::cin >> maxNot;
                    yeni = new Homework(ad, agirlik, maxNot);
                }
                else if (tur == 3) {
                    // Proje: 100 üzerine eklenebilecek bonus sınırını ister.
                    double bonus;
                    std::cout << "Ek puan siniri (orn. 10): ";
                    std::cin >> bonus;
                    yeni = new Project(ad, agirlik, bonus);
                }
                else {
                    throw std::invalid_argument("Gecersiz tur secimi.");
                }

                // Ekleme sırasında ağırlık 100'ü aşarsa veya ders Open değilse addAssessment hata fırlatır.
                // Bu durumda new ile oluşturulan nesne boşta kalmasın (memory leak olmasın) diye delete yapıp hatayı yukarı fırlatıyoruz.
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

            // 3: Seçilen dersin notlandırma politikasını (Harf Notu / YT-YZ) değiştirir
            case 3: {
                Course* ders = kendiDersiniBul(dept, this);

                int tur;
                std::cout << "Politika (1: Harf Notu, 2: Yeterli/Yetersiz): ";
                std::cin >> tur;

                // Strategy pattern: Seçilen politika GradingPolicy* üzerinden atanır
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

                // Politika ataması başarısız olursa  belleği temizleyip hatayı yukarı ilet.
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

            // 4: Dersi Open durumundan Grading durumuna geçirir 
            case 4: {
                Course* ders = kendiDersiniBul(dept, this);
                ders->startGrading();
                std::cout << "Not girisi baslatildi." << std::endl;
                break;
            }

            // 5: Seçilen derste bir öğrencinin belirli bir değerlendirmedeki notunu kaydeder
            case 5: {
                Course* ders = kendiDersiniBul(dept, this);

                // Hocanın hangi sıraya not gireceğini görebilmesi için değerlendirmeleri indeks, ağırlık ve max puanla listele
                std::vector<Assessment*> liste = ders->getAssessments();
                for (int i = 0; i < (int)liste.size(); i++) {
                    std::cout << i << ") Degerlendirme " << (i + 1)<< " (%" << liste[i]->getWeight()<< ", en fazla " << liste[i]->getMaxScore() << ")"<< std::endl;
                }

                int ogrNo, sira;
                double not_;
                std::cout << "Ogrenci no: ";
                std::cin >> ogrNo;
                std::cout << "Degerlendirme sirasi: ";
                std::cin >> sira;
                std::cout << "Not: ";
                std::cin >> not_;

                // Durum (Grading), aralık ve öğrenci kayıt kontrolleri Course::enterScore içinde yapılır
                ders->enterScore(ogrNo, sira, not_);
                std::cout << "Not kaydedildi." << std::endl;
                break;
            }

            // 6: Ortalamaları ve harf notlarını hesaplayıp dersi Finalized durumuna alır.
            case 6: {
                Course* ders = kendiDersiniBul(dept, this);
                ders->finalizeGrades();
                std::cout << "Notlar kesinlestirildi." << std::endl;
                break;
            }

            // 7: Dersteki tüm öğrencilerin notlarını, ortalamalarını ve harf notlarını tablo halinde yazdırır.
            case 7: {
                Course* ders = kendiDersiniBul(dept, this);
                ders->printGradeList();
                break;
            }

            // 8: Menüden çıkış yapar ve oturumu kapatır.
            case 8:
                std::cout << "Oturum kapatildi." << std::endl;
                break;

            // Geçerli aralık (1-8) dışındaki seçimlerde uyar.
            default:
                std::cout << "Gecersiz secim!" << std::endl;
            }
        }
        // Yakalanan hataları kullanıcıya gösterip menüde kalmaya devam etme
        catch (const std::exception& e) {
            std::cout << "Hata: " << e.what() << std::endl;
        }
    }
}
