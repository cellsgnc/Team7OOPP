// Rıdvan Samet Özsu / 26.12.2026
// Course ve Enrollment sınıfları için birim test programı
// Not: Ana main() ile çakışmaması için OOP7Team.vcxproj projesine eklenmez;
//      tüm sınıflar main branch'inde birleştirildiğinde bağımsız derlenip çalıştırılır.

#include <cmath>
#include <iostream>
#include <string>

#include "Assessment.h"
#include "Course.h"
#include "CourseStatus.h"
#include "Enrollment.h"
#include "Exam.h"
#include "Exceptions.h"
#include "GradingPolicy.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"

using namespace std;

static int passedTests = 0;
static int failedTests = 0;

// Koşulun doğruluğunu kontrol eden yardımcı test fonksiyonu
void check(bool condition, const string& testName) {
	if (condition) {
		++passedTests;
	} else {
		++failedTests;
		cout << "[HATA] " << testName << "\n";
	}
}

// Beklenen türde exception fırlatıldığını doğrulayan şablon test fonksiyonu
template <typename ExceptionType, typename Func>
void checkThrows(Func fn, const string& testName) {
	try {
		fn();
		++failedTests;
		cout << "[HATA] Beklenen exception firlatilmadi: " << testName << "\n";
	} catch (const ExceptionType&) {
		++passedTests;
	} catch (const exception& e) {
		++failedTests;
		cout << "[HATA] Yanlis exception turu (" << e.what() << "): " << testName << "\n";
	}
}

int main() {
	Instructor inst(1, "Ahmet Yilmaz", "ayilmaz", "1234", "Dr.");
	Student s1(1001, "Ali Kaya", "akaya", "12345", 30);
	Student s2(1002, "Ayse Demir", "ademir", "12345", 30);
	Student s3(1003, "Mehmet Can", "mcan", "12345", 30);

	// 1. Constructor doğrulamaları
	checkThrows<StudentNotFoundException>([&]() { Enrollment e(nullptr); }, "Enrollment(nullptr)");
	checkThrows<SystemException>([&]() { Course c(101, "Test", 0, 2, &inst); }, "Course credits <= 0");
	checkThrows<SystemException>([&]() { Course c(101, "Test", 4, 0, &inst); }, "Course capacity <= 0");
	checkThrows<SystemException>([&]() { Course c(101, "Test", 4, 2, nullptr); }, "Course instructor == nullptr");

	// 2. Ana ders kurulumu (PDF örneği)
	Course oop(101, "Nesne Tabanli Programlama I", 4, 2, &inst);
	check(oop.getID() == 101, "Course::getID");
	check(oop.getCredits() == 4, "Course::getCredits");
	check(oop.getStatus() == CourseStatus::Open, "Baslangic durumu Open olmali");

	// Politika yokken startGrading reddedilmeli
	checkThrows<InvalidPolicyException>([&]() { oop.startGrading(); }, "Politika olmadan startGrading");

	// Politika atama (Course destructor'da policy'yi delete edeceği için new ile verilir)
	checkThrows<InvalidPolicyException>([&]() { oop.setPolicy(nullptr); }, "setPolicy(nullptr)");
	oop.setPolicy(new LetterGrading());

	// Değerlendirme ekleme ve ağırlık kuralları (Kural 3)
	checkThrows<SystemException>([&]() { oop.addAssessment(nullptr); }, "addAssessment(nullptr)");
	oop.addAssessment(new Exam("Vize", 30, 0));
	oop.addAssessment(new Homework("Odev", 20, 10));

	// Ağırlık toplamı 50 iken startGrading reddedilmeli (tam 100 olmalı)
	checkThrows<InvalidWeightException>([&]() { oop.startGrading(); }, "Agirlik != 100 iken startGrading");

	// Toplam ağırlığı 100'ün üstüne çıkaran değerlendirme reddedilmeli
	Exam* extraExam = new Exam("Fazla", 60, 0);
	checkThrows<InvalidWeightException>([&]() { oop.addAssessment(extraExam); }, "Agirlik > 100 reddedilmeli");
	delete extraExam;

	// Toplam ağırlığı tam 100 yap
	oop.addAssessment(new Exam("Final", 50, 40));

	// 3. Kayıt, çift kayıt, kapasite ve dersten çıkma kuralları (Kural 1)
	checkThrows<StudentNotFoundException>([&]() { oop.enroll(nullptr); }, "enroll(nullptr)");
	oop.enroll(&s1);
	oop.enroll(&s2);
	check(oop.hasStudent(1001) && oop.hasStudent(1002), "Kayitli ogrenciler hasStudent == true");
	check(!oop.hasStudent(1003), "Kayitsiz ogrenci hasStudent == false");

	// Çift kayıt reddedilmeli
	checkThrows<DuplicateEnrollmentException>([&]() { oop.enroll(&s1); }, "Cift kayit engeli");

	// Kapasite (2) doluyken 3. öğrenci reddedilmeli
	checkThrows<CapacityExceededException>([&]() { oop.enroll(&s3); }, "Kapasite asimi engeli");

	// Olmayan öğrenciyi çıkarma reddedilmeli
	checkThrows<StudentNotFoundException>([&]() { oop.drop(9999); }, "Olmayan ogrenci drop");

	// Drop ve tekrar kayıt
	oop.drop(1002);
	check(!oop.hasStudent(1002), "Drop sonrasi hasStudent == false");
	oop.enroll(&s2);
	check(oop.hasStudent(1002), "Tekrar kayit basarili");

	// Open durumunda not girişi ve kesinleştirme yasak (Kural 4)
	checkThrows<InvalidCourseStatusException>([&]() { oop.enterScore(1001, 0, 70); }, "Open durumunda enterScore");
	checkThrows<InvalidCourseStatusException>([&]() { oop.finalizeGrades(); }, "Open durumunda finalizeGrades");

	// 4. Open -> Grading geçişi
	oop.startGrading();
	check(oop.getStatus() == CourseStatus::Grading, "startGrading sonrasi durum Grading");

	// Grading durumunda yapı, politika ve kayıt değişemez (Kural 4)
	Exam* lateExam = new Exam("Gec", 10, 0);
	checkThrows<InvalidCourseStatusException>([&]() { oop.addAssessment(lateExam); }, "Grading durumunda addAssessment");
	delete lateExam;

	GradingPolicy* latePolicy = new PassFailGrading();
	checkThrows<InvalidCourseStatusException>([&]() { oop.setPolicy(latePolicy); }, "Grading durumunda setPolicy");
	delete latePolicy;

	checkThrows<InvalidCourseStatusException>([&]() { oop.enroll(&s3); }, "Grading durumunda enroll");
	checkThrows<InvalidCourseStatusException>([&]() { oop.drop(1001); }, "Grading durumunda drop");
	checkThrows<InvalidCourseStatusException>([&]() { oop.startGrading(); }, "Grading durumunda tekrar startGrading");

	// 5. Not girişi ve aralık doğrulama kontrolleri
	checkThrows<InvalidScoreException>([&]() { oop.enterScore(1001, -1, 50); }, "Negatif assessment index");
	checkThrows<InvalidScoreException>([&]() { oop.enterScore(1001, 3, 50); }, "Tasan assessment index");
	checkThrows<InvalidScoreException>([&]() { oop.enterScore(1001, 0, 105); }, "Exam 100 ustu not");
	checkThrows<InvalidScoreException>([&]() { oop.enterScore(1001, 1, 12); }, "Homework maxScore ustu not");
	checkThrows<InvalidScoreException>([&]() { oop.enterScore(1001, 1, -1); }, "Negatif not");
	checkThrows<StudentNotFoundException>([&]() { oop.enterScore(9999, 0, 50); }, "Kayitsiz ogrenciye not girisi");

	// PDF'teki örnek notlar:
	// Ali Kaya: 70, 8, 60 -> 21 + 16 + 30 = 67.00 -> DC
	oop.enterScore(1001, 0, 70);
	oop.enterScore(1001, 1, 8);
	oop.enterScore(1001, 2, 60);

	// Ayşe Demir: 85, 10, 35 -> 25.5 + 20 + 17.5 = 63.00 -> Final < 40 olduğu için FF
	oop.enterScore(1002, 0, 85);
	oop.enterScore(1002, 1, 10);
	oop.enterScore(1002, 2, 35);

	// 6. Grading -> Finalized geçişi
	oop.finalizeGrades();
	check(oop.getStatus() == CourseStatus::Finalized, "finalizeGrades sonrasi durum Finalized");

	// Finalized durumunda hiçbir işlem yapılamaz (Kural 4)
	checkThrows<InvalidCourseStatusException>([&]() { oop.enterScore(1001, 0, 90); }, "Finalized durumunda enterScore");
	checkThrows<InvalidCourseStatusException>([&]() { oop.finalizeGrades(); }, "Finalized durumunda tekrar finalizeGrades");

	// Hesaplanan ortalama ve harf notlarını doğrula
	const auto& enr = oop.getEnrollments();
	check(fabs(enr[0].getAverage() - 67.00) < 1e-9, "Ali Kaya ortalama 67.00");
	check(enr[0].getLetterGrade() == "DC", "Ali Kaya harf notu DC");
	check(fabs(enr[1].getAverage() - 63.00) < 1e-9, "Ayse Demir ortalama 63.00");
	check(enr[1].getLetterGrade() == "FF", "Ayse Demir minScore barajindan FF");

	// 7. PassFailGrading + Project bonus (>100 -> 100 sınırı) + girilmemiş not = 0 testi
	Course seminer(102, "Proje Semineri", 2, 5, &inst, new PassFailGrading());
	seminer.addAssessment(new Project("Proje", 60, 10));
	seminer.addAssessment(new Exam("Sunum", 40, 0));
	seminer.enroll(&s1);
	seminer.enroll(&s3);
	seminer.startGrading();

	// Ali: Proje 110 (bonuslu) -> 66, Sunum 100 -> 40 => 106 -> 100.00'a sabitlenir, YT
	seminer.enterScore(1001, 0, 110);
	seminer.enterScore(1001, 1, 100);
	// Mehmet: hiç not girilmedi -> 0.00, YZ
	seminer.finalizeGrades();

	const auto& semEnr = seminer.getEnrollments();
	check(fabs(semEnr[0].getAverage() - 100.00) < 1e-9, "Bonuslu ortalama 100.00 ustune cikmamali");
	check(semEnr[0].getLetterGrade() == "YT", "PassFailGrading YT");
	check(fabs(semEnr[1].getAverage() - 0.00) < 1e-9, "Girilmemis not 0.00 sayilmali");
	check(semEnr[1].getLetterGrade() == "YZ", "PassFailGrading YZ");

	// 8. Çıktı fonksiyonlarının testi
	cout << "--- Ders Ozeti ---\n";
	oop.printProperties();
	cout << "\n--- Ogrenci Not Ozeti (Ali Kaya) ---\n";
	oop.printStudentGrade(1001);
	cout << "\n--- Kesinlesmis Not Listesi (Harf Notu) ---\n";
	oop.printGradeList();
	cout << "\n--- Kesinlesmis Not Listesi (YT/YZ) ---\n";
	seminer.printGradeList();

	cout << "\n========================================\n";
	cout << "Basarili test: " << passedTests << " | Basarisiz test: " << failedTests << "\n";
	cout << "========================================\n";

	return failedTests == 0 ? 0 : 1;
}
