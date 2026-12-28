// Rıdvan Samet Özsu / 26.12.2026
// Course ve Enrollment sınıflarını denemek için test dosyası

#include <iostream>
#include <cmath>
#include "Course.h"
#include "CourseStatus.h"
#include "Enrollment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Instructor.h"
#include "Student.h"
#include "Exceptions.h"

using namespace std;

int main() {
	Instructor inst(1, "Ahmet Yilmaz", "ayilmaz", "1234", "Dr.");
	Student s1(1001, "Ali Kaya", "akaya", "12345", 30);
	Student s2(1002, "Ayse Demir", "ademir", "12345", 30);
	Student s3(1003, "Mehmet Can", "mcan", "12345", 30);

	// hatalı constructor çağrıları
	try {
		Enrollment e(nullptr);
		cout << "HATA: Enrollment nullptr kabul etti\n";
	}
	catch (const StudentNotFoundException&) {}

	try {
		Course hatali(101, "Test", 0, 2, &inst);
		cout << "HATA: 0 kredi kabul edildi\n";
	}
	catch (const SystemException&) {}

	try {
		Course hatali(101, "Test", 4, 0, &inst);
		cout << "HATA: 0 kapasite kabul edildi\n";
	}
	catch (const SystemException&) {}

	try {
		Course hatali(101, "Test", 4, 2, nullptr);
		cout << "HATA: nullptr hoca kabul edildi\n";
	}
	catch (const SystemException&) {}

	// ders kurulumu
	Course oop(101, "Nesne Tabanli Programlama I", 4, 2, &inst);
	if (oop.getID() != 101 || oop.getCredits() != 4 || oop.getStatus() != CourseStatus::Open) {
		cout << "HATA: ders baslangic degerleri yanlis\n";
	}

	// politika yokken not girişi başlamamalı
	try {
		oop.startGrading();
		cout << "HATA: politika olmadan startGrading calisti\n";
	}
	catch (const InvalidPolicyException&) {}

	try {
		oop.setPolicy(nullptr);
		cout << "HATA: nullptr politika kabul edildi\n";
	}
	catch (const InvalidPolicyException&) {}

	oop.setPolicy(new LetterGrading());

	// değerlendirme ekleme ve ağırlık kontrolü
	try {
		oop.addAssessment(nullptr);
		cout << "HATA: nullptr degerlendirme kabul edildi\n";
	}
	catch (const SystemException&) {}

	oop.addAssessment(new Exam("Vize", 30, 0));
	oop.addAssessment(new Homework("Odev", 20, 10));

	// toplam ağırlık 50 iken startGrading hata vermeli
	try {
		oop.startGrading();
		cout << "HATA: agirlik 100 degilken startGrading calisti\n";
	}
	catch (const InvalidWeightException&) {}

	// toplam ağırlığı 100'ü aşan değerlendirme reddedilmeli
	Exam* fazla = new Exam("Fazla", 60, 0);
	try {
		oop.addAssessment(fazla);
		cout << "HATA: toplam agirlik 100'u asti\n";
	}
	catch (const InvalidWeightException&) {}
	delete fazla;

	oop.addAssessment(new Exam("Final", 50, 40));

	// öğrenci kayıt, çift kayıt, kapasite ve drop
	try {
		oop.enroll(nullptr);
		cout << "HATA: nullptr ogrenci kaydedildi\n";
	}
	catch (const StudentNotFoundException&) {}

	oop.enroll(&s1);
	oop.enroll(&s2);

	if (!oop.hasStudent(1001) || !oop.hasStudent(1002) || oop.hasStudent(1003)) {
		cout << "HATA: hasStudent yanlis dondu\n";
	}

	try {
		oop.enroll(&s1);
		cout << "HATA: ayni ogrenci ikinci kez kaydedildi\n";
	}
	catch (const DuplicateEnrollmentException&) {}

	try {
		oop.enroll(&s3);
		cout << "HATA: kapasite dolu olmasina ragmen kayit yapildi\n";
	}
	catch (const CapacityExceededException&) {}

	try {
		oop.drop(9999);
		cout << "HATA: kayitli olmayan ogrenci drop edildi\n";
	}
	catch (const StudentNotFoundException&) {}

	oop.drop(1002);
	if (oop.hasStudent(1002)) {
		cout << "HATA: drop sonrasi ogrenci hala kayitli\n";
	}
	oop.enroll(&s2);

	// Open durumunda not girişi ve kesinleştirme yapılamamalı
	try {
		oop.enterScore(1001, 0, 70);
		cout << "HATA: Open durumunda not girildi\n";
	}
	catch (const InvalidCourseStatusException&) {}

	try {
		oop.finalizeGrades();
		cout << "HATA: Open durumunda finalizeGrades calisti\n";
	}
	catch (const InvalidCourseStatusException&) {}

	// Open -> Grading geçişi
	oop.startGrading();
	if (oop.getStatus() != CourseStatus::Grading) {
		cout << "HATA: durum Grading olmadi\n";
	}

	// Grading durumunda yapı ve kayıt değişiklikleri kapalı olmalı
	Exam* gecSinav = new Exam("Gec", 10, 0);
	try {
		oop.addAssessment(gecSinav);
		cout << "HATA: Grading durumunda degerlendirme eklendi\n";
	}
	catch (const InvalidCourseStatusException&) {}
	delete gecSinav;

	GradingPolicy* gecPolitika = new PassFailGrading();
	try {
		oop.setPolicy(gecPolitika);
		cout << "HATA: Grading durumunda politika degisti\n";
	}
	catch (const InvalidCourseStatusException&) {}
	delete gecPolitika;

	try {
		oop.enroll(&s3);
		cout << "HATA: Grading durumunda kayit yapildi\n";
	}
	catch (const InvalidCourseStatusException&) {}

	try {
		oop.drop(1001);
		cout << "HATA: Grading durumunda drop yapildi\n";
	}
	catch (const InvalidCourseStatusException&) {}

	// hatalı not girişleri
	try {
		oop.enterScore(1001, -1, 50);
		cout << "HATA: negatif indeks kabul edildi\n";
	}
	catch (const InvalidScoreException&) {}

	try {
		oop.enterScore(1001, 3, 50);
		cout << "HATA: tasan indeks kabul edildi\n";
	}
	catch (const InvalidScoreException&) {}

	try {
		oop.enterScore(1001, 0, 105);
		cout << "HATA: 100 ustu sinav notu kabul edildi\n";
	}
	catch (const InvalidScoreException&) {}

	try {
		oop.enterScore(1001, 1, 12);
		cout << "HATA: odev maxScore ustu not kabul edildi\n";
	}
	catch (const InvalidScoreException&) {}

	try {
		oop.enterScore(1001, 1, -1);
		cout << "HATA: negatif not kabul edildi\n";
	}
	catch (const InvalidScoreException&) {}

	try {
		oop.enterScore(9999, 0, 50);
		cout << "HATA: kayitsiz ogrenciye not girildi\n";
	}
	catch (const StudentNotFoundException&) {}

	// not girişi (Ali: 67.00 -> DC, Ayse: 63.00 ama final < 40 -> FF)
	oop.enterScore(1001, 0, 70);
	oop.enterScore(1001, 1, 8);
	oop.enterScore(1001, 2, 60);

	oop.enterScore(1002, 0, 85);
	oop.enterScore(1002, 1, 10);
	oop.enterScore(1002, 2, 35);

	// Grading -> Finalized geçişi
	oop.finalizeGrades();
	if (oop.getStatus() != CourseStatus::Finalized) {
		cout << "HATA: durum Finalized olmadi\n";
	}

	// Finalized sonrası değişiklik yapılamamalı
	try {
		oop.enterScore(1001, 0, 90);
		cout << "HATA: Finalized durumunda not girildi\n";
	}
	catch (const InvalidCourseStatusException&) {}

	try {
		oop.finalizeGrades();
		cout << "HATA: Finalized durumunda tekrar finalizeGrades calisti\n";
	}
	catch (const InvalidCourseStatusException&) {}

	const auto& kayitlar = oop.getEnrollments();
	if (fabs(kayitlar[0].getAverage() - 67.0) > 1e-9 || kayitlar[0].getLetterGrade() != "DC") {// 21 + 16 + 30 = 67
		cout << "HATA: Ali Kaya not hesabi yanlis\n";
	}
	if (fabs(kayitlar[1].getAverage() - 63.0) > 1e-9 || kayitlar[1].getLetterGrade() != "FF") {// 25.5 + 20 + 17.5 = 63
		cout << "HATA: Ayse Demir baraj/not hesabi yanlis\n";
	}

	// PassFailGrading, bonuslu proje (100 siniri) ve girilmemis not testi
	Course seminer(102, "Proje Semineri", 2, 5, &inst, new PassFailGrading());
	seminer.addAssessment(new Project("Proje", 60, 10));
	seminer.addAssessment(new Exam("Sunum", 40, 0));
	seminer.enroll(&s1);
	seminer.enroll(&s3);
	seminer.startGrading();

	seminer.enterScore(1001, 0, 110);
	seminer.enterScore(1001, 1, 100);
	// s3 icin not girilmedi (0 sayilmali)
	seminer.finalizeGrades();

	const auto& semKayitlar = seminer.getEnrollments();
	if (fabs(semKayitlar[0].getAverage() - 100.0) > 1e-9 || semKayitlar[0].getLetterGrade() != "YT") {
		cout << "HATA: bonuslu ortalama veya YT yanlis\n";
	}
	if (fabs(semKayitlar[1].getAverage() - 0.0) > 1e-9 || semKayitlar[1].getLetterGrade() != "YZ") {
		cout << "HATA: girilmemis not veya YZ yanlis\n";
	}

	// yazdırma fonksiyonları
	oop.printProperties();
	cout << "\n";
	oop.printStudentGrade(1001);
	cout << "\n";
	oop.printGradeList();
	cout << "\n";
	seminer.printGradeList();

	cout << "\nTestler tamamlandi.\n";
	return 0;
}
