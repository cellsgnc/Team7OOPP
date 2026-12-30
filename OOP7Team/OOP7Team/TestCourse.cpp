// Rıdvan Samet Özsu / 29.12.2026
// Course, Enrollment ve CourseStatus sınıfları için birim test dosyası

#include <iostream>
#include <cmath>
#include <string>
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

int gecen = 0;
int kalan = 0;

void testKontrol(bool kosul, const string& ad) {
	if (kosul) {
		cout << "[GECTI] " << ad << "\n";
		gecen++;
	} else {
		cout << "[KALDI] " << ad << "\n";
		kalan++;
	}
}

template <typename HataTuru, typename Fonksiyon>
void hataKontrol(Fonksiyon fn, const string& ad) {
	try {
		fn();
		cout << "[KALDI] " << ad << " (Beklenen hata firlatilmadi)\n";
		kalan++;
	}
	catch (const HataTuru& e) {
		cout << "[GECTI] " << ad << " (Hata: " << e.what() << ")\n";
		gecen++;
	}
	catch (const exception& e) {
		cout << "[KALDI] " << ad << " (Yanlis hata turu: " << e.what() << ")\n";
		kalan++;
	}
}

int main() {
	cout << "===== 2. Kisi Birim Testleri (CourseStatus, Enrollment, Course) =====\n\n";

	Instructor inst(1, "Ahmet Yilmaz", "ayilmaz", "1234", "Dr.");
	Student s1(1001, "Ali Kaya", "akaya", "12345", 30);
	Student s2(1002, "Ayse Demir", "ademir", "12345", 30);
	Student s3(1003, "Mehmet Can", "mcan", "12345", 30);

	cout << "--- 1. Constructor ve Baslangic Dogrulamalari ---\n";
	hataKontrol<StudentNotFoundException>([&]() { Enrollment e(nullptr); }, "Enrollment(nullptr) reddi");
	hataKontrol<SystemException>([&]() { Course hatali(101, "Test", 0, 2, &inst); }, "Course credits <= 0 reddi");
	hataKontrol<SystemException>([&]() { Course hatali(101, "Test", 4, 0, &inst); }, "Course capacity <= 0 reddi");
	hataKontrol<SystemException>([&]() { Course hatali(101, "Test", 4, 2, nullptr); }, "Course instructor == nullptr reddi");

	Course oop(101, "Nesne Tabanli Programlama I", 4, 2, &inst);
	testKontrol(oop.getID() == 101 && oop.getCredits() == 4 && oop.getStatus() == CourseStatus::Open,
		"Course baslangic degerleri (ID=101, Kredi=4, Durum=Open)");

	cout << "\n--- 2. Politika ve Agirlik (Toplam 100) Kurallari ---\n";
	hataKontrol<InvalidPolicyException>([&]() { oop.startGrading(); }, "Politika olmadan startGrading reddi");
	hataKontrol<InvalidPolicyException>([&]() { oop.setPolicy(nullptr); }, "setPolicy(nullptr) reddi");
	oop.setPolicy(new LetterGrading());
	testKontrol(oop.getPolicy() != nullptr, "LetterGrading politikasi atandi");

	hataKontrol<SystemException>([&]() { oop.addAssessment(nullptr); }, "addAssessment(nullptr) reddi");
	oop.addAssessment(new Exam("Vize", 30, 0));
	oop.addAssessment(new Homework("Odev", 20, 10));

	hataKontrol<InvalidWeightException>([&]() { oop.startGrading(); }, "Toplam agirlik 50 (!= 100) iken startGrading reddi");

	Exam* fazla = new Exam("Fazla", 60, 0);
	hataKontrol<InvalidWeightException>([&]() { oop.addAssessment(fazla); }, "Toplam agirlik > 100 reddi");
	delete fazla;

	oop.addAssessment(new Exam("Final", 50, 40));
	testKontrol(oop.getAssessments().size() == 3, "3 degerlendirme ile toplam agirlik 100 oldu");

	cout << "\n--- 3. Kayit, Cift Kayit, Kapasite ve Drop Kurallari ---\n";
	hataKontrol<StudentNotFoundException>([&]() { oop.enroll(nullptr); }, "enroll(nullptr) reddi");

	oop.enroll(&s1);
	oop.enroll(&s2);
	testKontrol(oop.hasStudent(1001) && oop.hasStudent(1002) && !oop.hasStudent(1003),
		"hasStudent kayitli/kayitsiz ogrenci kontrolu");

	hataKontrol<DuplicateEnrollmentException>([&]() { oop.enroll(&s1); }, "Ayni ogrenci cift kayit reddi");
	hataKontrol<CapacityExceededException>([&]() { oop.enroll(&s3); }, "Kapasite dolu (2/2) kayit reddi");
	hataKontrol<StudentNotFoundException>([&]() { oop.drop(9999); }, "Kayitli olmayan ogrenci drop reddi");

	oop.drop(1002);
	testKontrol(!oop.hasStudent(1002), "drop sonrasi ogrenci kaydi silindi");
	oop.enroll(&s2);
	testKontrol(oop.hasStudent(1002), "Ogrenci tekrar derse kaydedildi");

	cout << "\n--- 4. Durum Gecisi Kurallari (Open -> Grading -> Finalized) ---\n";
	hataKontrol<InvalidCourseStatusException>([&]() { oop.enterScore(1001, 0, 70); }, "Open durumunda enterScore reddi");
	hataKontrol<InvalidCourseStatusException>([&]() { oop.finalizeGrades(); }, "Open durumunda finalizeGrades reddi");

	oop.startGrading();
	testKontrol(oop.getStatus() == CourseStatus::Grading, "startGrading ile Open -> Grading gecisi");

	Exam* gecSinav = new Exam("Gec", 10, 0);
	hataKontrol<InvalidCourseStatusException>([&]() { oop.addAssessment(gecSinav); }, "Grading durumunda addAssessment reddi");
	delete gecSinav;

	GradingPolicy* gecPolitika = new PassFailGrading();
	hataKontrol<InvalidCourseStatusException>([&]() { oop.setPolicy(gecPolitika); }, "Grading durumunda setPolicy reddi");
	delete gecPolitika;

	hataKontrol<InvalidCourseStatusException>([&]() { oop.enroll(&s3); }, "Grading durumunda enroll reddi");
	hataKontrol<InvalidCourseStatusException>([&]() { oop.drop(1001); }, "Grading durumunda drop reddi");

	cout << "\n--- 5. Not Girisi, Dogrulama ve Kesinlestirme ---\n";
	hataKontrol<InvalidScoreException>([&]() { oop.enterScore(1001, -1, 50); }, "Negatif indeks reddi");
	hataKontrol<InvalidScoreException>([&]() { oop.enterScore(1001, 3, 50); }, "Tasan indeks reddi");
	hataKontrol<InvalidScoreException>([&]() { oop.enterScore(1001, 0, 105); }, "Exam 100 ustu not reddi");
	hataKontrol<InvalidScoreException>([&]() { oop.enterScore(1001, 1, 12); }, "Homework maxScore ustu not reddi");
	hataKontrol<InvalidScoreException>([&]() { oop.enterScore(1001, 1, -1); }, "Negatif not reddi");
	hataKontrol<StudentNotFoundException>([&]() { oop.enterScore(9999, 0, 50); }, "Kayitsiz ogrenciye not girisi reddi");

	// Ali: 70*0.30 + 8*2.0 + 60*0.50 = 67.00 -> DC
	oop.enterScore(1001, 0, 70);
	oop.enterScore(1001, 1, 8);
	oop.enterScore(1001, 2, 60);

	// Ayse: 85*0.30 + 10*2.0 + 35*0.50 = 63.00 ama Final < 40 (minScore) -> FF
	oop.enterScore(1002, 0, 85);
	oop.enterScore(1002, 1, 10);
	oop.enterScore(1002, 2, 35);

	oop.finalizeGrades();
	testKontrol(oop.getStatus() == CourseStatus::Finalized, "finalizeGrades ile Grading -> Finalized gecisi");

	hataKontrol<InvalidCourseStatusException>([&]() { oop.enterScore(1001, 0, 90); }, "Finalized durumunda enterScore reddi");
	hataKontrol<InvalidCourseStatusException>([&]() { oop.finalizeGrades(); }, "Finalized durumunda tekrar finalizeGrades reddi");

	const auto& kayitlar = oop.getEnrollments();
	testKontrol(fabs(kayitlar[0].getAverage() - 67.0) < 1e-9 && kayitlar[0].getLetterGrade() == "DC",
		"Ali Kaya ortalama 67.00 ve harf notu DC");
	testKontrol(fabs(kayitlar[1].getAverage() - 63.0) < 1e-9 && kayitlar[1].getLetterGrade() == "FF",
		"Ayse Demir ortalama 63.00 ve Final minScore barajindan FF");

	cout << "\n--- 6. PassFailGrading, Bonus Siniri ve Yazdirma Ciktisi ---\n";
	Course seminer(102, "Proje Semineri", 2, 5, &inst, new PassFailGrading());
	seminer.addAssessment(new Project("Proje", 60, 10));
	seminer.addAssessment(new Exam("Sunum", 40, 0));
	seminer.enroll(&s1);
	seminer.enroll(&s3);
	seminer.startGrading();

	seminer.enterScore(1001, 0, 110);
	seminer.enterScore(1001, 1, 100);
	// s3 icin not girilmedi -> 0.00 sayilmali
	seminer.finalizeGrades();

	const auto& semKayitlar = seminer.getEnrollments();
	testKontrol(fabs(semKayitlar[0].getAverage() - 100.0) < 1e-9 && semKayitlar[0].getLetterGrade() == "YT",
		"Bonuslu ortalama 100.00 ustune cikmadi ve YT aldi");
	testKontrol(fabs(semKayitlar[1].getAverage() - 0.0) < 1e-9 && semKayitlar[1].getLetterGrade() == "YZ",
		"Girilmemis not 0.00 sayildi ve YZ aldi");

	cout << "\n--- Ornek Ders ve Not Listesi Ciktilari ---\n";
	oop.printProperties();
	cout << "\n";
	oop.printStudentGrade(1001);
	cout << "\n";
	oop.printGradeList();
	cout << "\n";
	seminer.printGradeList();

	cout << "\n========================================\n";
	cout << "Gecen test: " << gecen << " | Kalan test: " << kalan << "\n";
	cout << "========================================\n";

	return kalan == 0 ? 0 : 1;
}
