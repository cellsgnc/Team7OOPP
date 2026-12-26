// Talha Yaþar
// Tarih: 26.12.2026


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


Student::Student(int userID, const std::string& name, const std::string& username, const std::string& password, int maxCredits)
	:User(userID, name, username, password), maxCredits(maxCredits)
{
	if (maxCredits <= 0)
		throw std::invalid_argument("0 ve negatif bir krediye sahip olamazsýnýz");
}

Student::~Student() = default;

int Student::getMaxCredits() const {
	return maxCredits;
}

void Student::setMaxCredits(int maxCredits) {
	if (maxCredits <= 0) {
		throw std::invalid_argument("0 ve negatif bir krediye sahip olamazsýnýz");
	}
	this->maxCredits = maxCredits;
}

std::string Student::getRole() const {
	return "Öðrenci";
}

void Student::printProperties() const {
	std::cout << "Öðrenci Numarasý: " << getID()
		<< " | Ýsim: " << getName()
		<< " | Meslek: " << getRole()
		<< " | Kullanýcý Ýsmi: " << getUsername()
		<< " | Maksimum krediniz: " << maxCredits << "\n";
}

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

       
  if (std::cin.fail()) {
      std::cin.clear();
      std::cin.ignore(1000, '\n');
      std::cout << "Lutfen bir sayi giriniz!" << std::endl;
      secim = 0;
      continue;
  }
  try {
      switch (secim)
       case 1: {
          std::vector<Course*> dersler = dept.getCourses();

          if (dersler.size() == 0) {
              std::cout << "Sistemde ders yok." << std::endl;
          }

          for (int i = 0; i < (int)dersler.size(); i++) {
              dersler[i]->printProperties();
          }
          break;
      }
 
       case 2: {
         int dersID;
         std::cout << "Ders kimligi: ";
         std::cin >> dersID;

         dept.enroll(this, dersID);
         Course* ders = dept.findCourse(dersID);
         std::cout << ders->getID() << " " << ders->getName() << " (" << ders->getCredits() << " kredi) dersine kaydoldunuz." << std::endl;
         std::cout << "Toplam kredi: " << dept.totalCredits(getID()) << "/" << maxCredits << std::endl;
         break;
            }

       case 3: {
         int dersID;
         std::cout << "Birakilacak ders kimligi: ";
         std::cin >> dersID;

                Course* ders = dept.findCourse(dersID);  
                ders->drop(getID());

                std::cout << ders->getName() << " dersini biraktiniz." << std::endl;
                std::cout << "Toplam kredi: " << dept.totalCredits(getID())
                    << "/" << maxCredits << std::endl;
                break;
            }

       case 4: {
           std::vector<Course*> dersler = dept.getCourses();
           bool kayitVar = false;

           std::cout << std::fixed << std::setprecision(2);

           for (int i = 0; i < (int)dersler.size(); i++) {
             Course* ders = dersler[i];
             std::vector<Enrollment> kayitlar = ders->getEnrollments();
               for (int j = 0; j < (int)kayitlar.size(); j++) {
                   if (kayitlar[j].getStudent()->getID() != getID()) {
                       continue;
                   }

                   kayitVar = true;
                   std::cout << "\n" << ders->getID() << " " << ders->getName() << std::endl;
                   std::vector<Assessment*> degerlendirmeler = ders->getAssessments();
                   std::vector<double> notlar = kayitlar[j].getScores();

                   for (int k = 0; k < (int)degerlendirmeler.size(); k++) {
                       double not_ = 0;
                       if (k < (int)notlar.size()) {
                           not_ = notlar[k];
                       }
                       std::cout << "  " << degerlendirmeler[k]->getName()
                           << ": " << not_ << std::endl;
                   }

                   if (ders->getStatus() == CourseStatus::Finalized) {
                       std::cout << "  Ortalama: " << kayitlar[j].getAverage()
                           << "  Harf: " << kayitlar[j].getLetterGrade()
                           << std::endl;
                   }
                   else {
                       std::cout << "  Notlar henuz kesinlesmedi." << std::endl;
                   }
               }
           }
           if (!kayitVar) {
               std::cout << "Kayitli oldugunuz ders yok." << std::endl;
           }
           break;
       }
       case 5:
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





