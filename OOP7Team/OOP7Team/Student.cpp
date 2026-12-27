// Talha Yaşar
// Tarih: 27.12.2026
// Student sınıfının fonksiyonları ve öğrenci konsol menüsü.
// Öğrenci burada dersleri görebilir, kredi sınırı içinde derse kaydolabilir, ders bırakabilir 
// ve kayıtlı derslerindeki notlarını takip edebilir.

#include "Student.h"
#include "Course.h"
#include "CourseStatus.h"
#include "Department.h"
#include "Enrollment.h"

#include <limits>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <string>

// Constructor: önce üst sınıf olan User'ın constructor'ını çağırır,
// ardından öğrencinin alabileceği maksimum krediyi kontrol edip atar.
Student::Student(int userID, const std::string& name, const std::string& username, const std::string& password, int maxCredits)
	:User(userID, name, username, password), maxCredits(maxCredits)
{
	// Öğrencinin dönemlik kredi limiti 0 veya negatif olamaz
	if (maxCredits <= 0)
		throw std::invalid_argument("0 ve negatif bir krediye sahip olamazsınız");
}

// Öğrenciye ait ayrıca dinamik bellek tutulmadığı için default destructor yeterli
Student::~Student() = default;

// Öğrencinin dönem içinde alabileceği en yüksek kredi limitini döndürür
int Student::getMaxCredits() const {
	return maxCredits;
}

// Maksimum kredi limitini günceller.
// Geçersiz değer gelirse mevcut maxCredits bozulmadan hata fırlatılır.
void Student::setMaxCredits(int maxCredits) {
	if (maxCredits <= 0) {
		throw std::invalid_argument("0 ve negatif bir krediye sahip olamazsınız");
	}
	this->maxCredits = maxCredits;
}

// Proje isterine göre ekranda göstermek için rol bilgisini "Student" olarak döndürür
std::string Student::getRole() const {
	return "Student";
}

// Öğrencinin numara, isim, rol, kullanıcı adı ve max kredi bilgilerini tek satırda yazdırır
void Student::printProperties() const {
	std::cout << "Öğrenci Numarası: " << getID()
		<< " | İsim: " << getName()
		<< " | Meslek: " << getRole()
		<< " | Kullanıcı İsmi: " << getUsername()
		<< " | Maksimum krediniz: " << maxCredits << "\n";
}

// Öğrencinin giriş yaptıktan sonra kullandığı menü.
// Kullanıcı 5'i seçip çıkana kadar döngü devam eder.
void Student::showMenu(Department& dept) {
 int secim = 0;

 while (secim != 5) {

  std::cout << "\n===== Ogrenci Menusu =====" << std::endl;
  std::cout << "1. Dersleri listele" << std::endl;
  std::cout << "2. Derse kaydol" << std::endl;
  std::cout << "3. Dersi birak" << std::endl;
  std::cout << "4. Derslerimi ve notlarimi goster" << std::endl;
  std::cout << "5. Oturumu kapat" << std::endl;
  std::cout << "Seciminiz: ";
  std::cin >> secim;

  // Kullanıcı sayı yerine harf vb. girerse cin hata moduna geçer.
  // Sonsuz döngü olmasın diye hata bayrağını temizleyip satırın kalanını atlıyoruz.
  if (std::cin.fail()) {
      std::cin.clear();
      std::cin.ignore(1000, '\n');
      std::cout << "Lutfen bir sayi giriniz!" << std::endl;
      secim = 0;
      continue;
  }
  // Department veya Course metotlarından hata fırlatılırsa program çökmesin diye try-catch içinde çalıştırıyoruz
  try {
      switch (secim){
       // 1: Bölümde açılan bütün dersleri ekrana listeler
       case 1: {
          std::vector<Course*> dersler = dept.getCourses();

          // Hiç ders eklenmemişse kullanıcıyı bilgilendir
          if (dersler.size() == 0) {
              std::cout << "Sistemde ders yok." << std::endl;
          }

          // Her dersin bilgilerini kendi printProperties() metoduyla yazdır
          for (int i = 0; i < (int)dersler.size(); i++) {
              dersler[i]->printProperties();
          }
          break;
      }

       // 2: Girilen ders ID'sine göre öğrenciyi derse kaydeder
       case 2: {
         int dersID;
         std::cout << "Ders kimligi: ";
         std::cin >> dersID;

         // Çift kayıt, kredi sınırı, kapasite ve ders durumu kontrolleri enroll içinde yapılır
         dept.enroll(this, dersID);
         // Kayıt başarılı olursa ders bilgisini ve güncel toplam krediyi ekrana yazdır
         Course* ders = dept.findCourse(dersID);
         std::cout << ders->getID() << " " << ders->getName() << " (" << ders->getCredits() << " kredi) dersine kaydoldunuz." << std::endl;
         std::cout << "Toplam kredi: " << dept.totalCredits(getID()) << "/" << maxCredits << std::endl;
         break;
            }

       // 3: Öğrencinin kayıtlı olduğu dersi bırakmasını sağlar
       case 3: {
         int dersID;
         std::cout << "Birakilacak ders kimligi: ";
         std::cin >> dersID;

                // Dersi bulup öğrenciyi kayıtlardan çıkar (ders Open değilse veya kayıtlı değilse hata fırlatır)
                Course* ders = dept.findCourse(dersID);
                ders->drop(getID());

                // Ders bırakıldıktan sonraki güncel toplam krediyi göster
                std::cout << ders->getName() << " dersini biraktiniz." << std::endl;
                std::cout << "Toplam kredi: " << dept.totalCredits(getID())
                    << "/" << maxCredits << std::endl;
                break;
            }

       // 4: Öğrencinin kayıtlı olduğu dersleri, değerlendirme notlarını ve varsa harf notunu gösterir
       case 4: {
           std::vector<Course*> dersler = dept.getCourses();
           // Öğrencinin en az bir derse kayıtlı olup olmadığını takip etmek için
           bool kayitVar = false;

           // Notlar ve ortalama proje kuralına göre iki ondalık basamaklı yazdırılır
           std::cout << std::fixed << std::setprecision(2);

           // Tüm dersleri tek tek dolaş
           for (int i = 0; i < (int)dersler.size(); i++) {
             Course* ders = dersler[i];
             std::vector<Enrollment> kayitlar = ders->getEnrollments();
               // Bu dersteki kayıtlar içinde giriş yapan öğrenciyi ara
               for (int j = 0; j < (int)kayitlar.size(); j++) {
                   if (kayitlar[j].getStudent()->getID() != getID()) {
                       continue;
                   }

                   kayitVar = true;
                   std::cout << "\n" << ders->getID() << " " << ders->getName() << std::endl;
                   std::vector<Assessment*> degerlendirmeler = ders->getAssessments();
                   std::vector<double> notlar = kayitlar[j].getScores();

                   // Her değerlendirmenin notunu ağırlık yüzdesiyle birlikte yazdır
                   for (int k = 0; k < (int)degerlendirmeler.size(); k++) {
                       // Eğer bu değerlendirmeye henüz not girilmediyse 0 kabul edilir
                       double not_ = 0;
                       if (k < (int)notlar.size()) {
                           not_ = notlar[k];
                       }
                       std::cout << "  Degerlendirme " << (k + 1)<< " (%" << degerlendirmeler[k]->getWeight() << "): " << not_ << std::endl;
                   }

                   // Ortalama ve harf notu sadece ders kesinleştiğinde (Finalized) gösterilir.
                   if (ders->getStatus() == CourseStatus::Finalized) {
                       std::cout << "  Ortalama: " << kayitlar[j].getAverage()<< "  Harf: " << kayitlar[j].getLetterGrade()
                           << std::endl;
                   }
                   else {
                       std::cout << "  Notlar henuz kesinlesmedi." << std::endl;
                   }
               }
           }
           // Döngüler bittiği halde hiç kayıt bulunamadıysa bilgi mesajı ver
           if (!kayitVar) {
               std::cout << "Kayitli oldugunuz ders yok." << std::endl;
           }
           break;
       }
       // 5: Menüden çıkış yapar ve oturumu kapatır.
       case 5:
        std::cout << "Oturum kapatildi." << std::endl;
         break;

         // 1-5 dışında bir sayı girilirse uyar. Uymazsa bu çıktı görülür.
         default:
                std::cout << "Gecersiz secim!" << std::endl;
            }
        }
        // Try bloğu içinde fırlatılan tüm standart/özel hataları yakalayıp kullanıcıya göster
        catch (const std::exception& e) {
            std::cout << "Hata: " << e.what() << std::endl;
        }
    }
}
