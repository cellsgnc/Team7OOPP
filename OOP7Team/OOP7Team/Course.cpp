// Rıdvan Samet Özsu / 29.12.2026
#include "Course.h"
#include "Exceptions.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

// dersi Open durumunda başlatır ve temel parametreleri kontrol eder
Course::Course(int courseID, const string& name, int credits, int capacity, Instructor* instructor, GradingPolicy* policy)
	: courseID(courseID),
	  name(name),
	  credits(credits),
	  capacity(capacity),
	  status(CourseStatus::Open),
	  instructor(instructor),
	  policy(policy) {
	if (credits <= 0) {
		throw SystemException("Ders kredisi pozitif olmalidir.");
	}
	if (capacity <= 0) {
		throw SystemException("Ders kapasitesi pozitif olmalidir.");
	}
	if (instructor == nullptr) {
		throw SystemException("Ogretim elemani bos (nullptr) olamaz.");
	}
}

// dersin sahiplendiği değerlendirme ve politika pointer'larını temizler
Course::~Course() {
	for (Assessment* a : assessments) {
		delete a;
	}
	assessments.clear();
	delete policy;
	policy = nullptr;
}

// dersin kimliğini döndürür
int Course::getID() const {
	return courseID;
}

// dersin adını döndürür
const string& Course::getName() const {
	return name;
}

// dersin kredisini döndürür
int Course::getCredits() const {
	return credits;
}

// dersin kontenjanını döndürür
int Course::getCapacity() const {
	return capacity;
}

// dersin mevcut durumunu döndürür
CourseStatus Course::getStatus() const {
	return status;
}

// dersi veren öğretim elemanını döndürür
Instructor* Course::getInstructor() const {
	return instructor;
}

// değerlendirme listesini döndürür
const vector<Assessment*>& Course::getAssessments() const {
	return assessments;
}

// derse kayıtlı öğrencilerin listesini döndürür
const vector<Enrollment>& Course::getEnrollments() const {
	return enrollments;
}

// dersin notlandırma politikasını döndürür
GradingPolicy* Course::getPolicy() const {
	return policy;
}

// verilen öğrenci ID'si bu derse kayıtlı mı kontrol eder
bool Course::hasStudent(int studentID) const {
	for (const Enrollment& e : enrollments) {
		if (e.getStudent() != nullptr && e.getStudent()->getID() == studentID) {
			return true;
		}
	}
	return false;
}

// derse yeni değerlendirme ekler (sadece Open durumunda ve toplam ağırlık 100'ü geçmeyecekse)
void Course::addAssessment(Assessment* a) {
	if (status != CourseStatus::Open) {
		throw InvalidCourseStatusException("Degerlendirme yalnizca ders Open durumundayken eklenebilir.");
	}
	if (a == nullptr) {
		throw SystemException("Degerlendirme bos (nullptr) olamaz.");
	}

	// mevcut değerlendirmelerin ağırlık toplamını hesapla
	double totalWeight = 0.0;
	for (const Assessment* item : assessments) {
		if (item != nullptr) {
			totalWeight += item->getWeight();
		}
	}

	// yeni değerlendirmeyle toplam 100'ü aşıyorsa ekleme
	if (totalWeight + a->getWeight() > 100.0 + 1e-9) {
		throw InvalidWeightException("Degerlendirmelerin toplam agirligi 100'u asamaz.");
	}

	assessments.push_back(a);
}

// dersin notlandırma politikasını belirler veya değiştirir (sadece Open durumunda)
void Course::setPolicy(GradingPolicy* p) {
	if (status != CourseStatus::Open) {
		throw InvalidCourseStatusException("Notlandirma politikasi yalnizca ders Open durumundayken degistirilebilir.");
	}
	if (p == nullptr) {
		throw InvalidPolicyException("Notlandirma politikasi bos (nullptr) olamaz.");
	}

	// eski politika varsa bellek sızıntısı olmaması için sil
	if (policy != p) {
		delete policy;
		policy = p;
	}
}

// öğrenciyi derse kaydeder (Open, çift kayıt ve kapasite kontrolleriyle)
void Course::enroll(Student* s) {
	if (status != CourseStatus::Open) {
		throw InvalidCourseStatusException("Derse kayit yalnizca ders Open durumundayken yapilabilir.");
	}
	if (s == nullptr) {
		throw StudentNotFoundException("Gecersiz ogrenci (nullptr).");
	}

	// aynı öğrenci ikinci kez kaydedilemez
	for (const Enrollment& e : enrollments) {
		if (e.getStudent() != nullptr && e.getStudent()->getID() == s->getID()) {
			throw DuplicateEnrollmentException("Ogrenci bu derse zaten kayitli.");
		}
	}

	// kapasite doluysa kayıt reddedilir
	if (static_cast<int>(enrollments.size()) >= capacity) {
		throw CapacityExceededException("Ders kapasitesi dolu, kayit yapilamaz.");
	}

	enrollments.push_back(Enrollment(s));
}

// öğrenciyi dersten çıkarır (sadece Open durumunda)
void Course::drop(int studentID) {
	if (status != CourseStatus::Open) {
		throw InvalidCourseStatusException("Dersten cikma yalnizca ders Open durumundayken yapilabilir.");
	}

	for (auto it = enrollments.begin(); it != enrollments.end(); ++it) {
		if (it->getStudent() != nullptr && it->getStudent()->getID() == studentID) {
			enrollments.erase(it);
			return;
		}
	}

	throw StudentNotFoundException("Ogrenci bu derse kayitli degil.");
}

// not girişini başlatır (Open -> Grading); politika atanmış ve toplam ağırlık tam 100 olmalı
void Course::startGrading() {
	if (status != CourseStatus::Open) {
		throw InvalidCourseStatusException("Not girisi yalnizca Open durumundaki derslerde baslatilabilir.");
	}
	if (policy == nullptr) {
		throw InvalidPolicyException("Not girisine baslamadan once notlandirma politikasi belirlenmelidir.");
	}

	double totalWeight = 0.0;
	for (const Assessment* item : assessments) {
		if (item != nullptr) {
			totalWeight += item->getWeight();
		}
	}

	// toplam ağırlık tam 100 değilse not girişine geçilemez
	if (fabs(totalWeight - 100.0) > 1e-9) {
		throw InvalidWeightException("Not girisinin baslayabilmesi icin toplam agirlik tam 100 olmalidir.");
	}

	status = CourseStatus::Grading;
}

// öğrencinin ilgili değerlendirmedeki notunu doğrular ve kaydeder (sadece Grading durumunda)
void Course::enterScore(int studentID, int index, double score) {
	if (status != CourseStatus::Grading) {
		throw InvalidCourseStatusException("Not girisi yalnizca ders Grading durumundayken yapilabilir.");
	}
	if (index < 0 || static_cast<size_t>(index) >= assessments.size()) {
		throw InvalidScoreException("Gecersiz degerlendirme indeksi.");
	}
	if (assessments[index] == nullptr) {
		throw SystemException("Degerlendirme kaydi gecersiz (nullptr).");
	}

	// notun 0 ile getMaxScore() arasında olduğunu değerlendirme sınıfına doğrulat
	try {
		assessments[index]->validateScore(score);
	} catch (const out_of_range&) {
		throw InvalidScoreException("Girilen not gecerli aralik disinda.");
	}

	// öğrenciyi bulup notu kaydet
	for (Enrollment& e : enrollments) {
		if (e.getStudent() != nullptr && e.getStudent()->getID() == studentID) {
			e.setScore(index, score);
			return;
		}
	}

	throw StudentNotFoundException("Ogrenci bu derse kayitli degil.");
}

// tüm öğrencilerin ortalamalarını ve harf notlarını hesaplar (Grading -> Finalized)
void Course::finalizeGrades() {
	if (status != CourseStatus::Grading) {
		throw InvalidCourseStatusException("Notlar yalnizca Grading durumundayken kesinlestirilebilir.");
	}
	if (policy == nullptr) {
		throw InvalidPolicyException("Ders icin notlandirma politikasi belirlenmemis.");
	}

	for (Enrollment& e : enrollments) {
		double avg = e.calculateAverage(assessments);

		// tüm değerlendirmelerin geçme şartı (ör. Exam minScore) kontrol edilir
		bool passed = true;
		const vector<double>& scores = e.getScores();
		for (size_t i = 0; i < assessments.size(); ++i) {
			double score = (i < scores.size()) ? scores[i] : 0.0;
			if (assessments[i] != nullptr && !assessments[i]->isPassing(score)) {
				passed = false;
				break;
			}
		}

		// dersin politikasına göre harf notunu (veya YT/YZ) ata
		e.setLetterGrade(policy->letterFor(avg, passed));
	}

	status = CourseStatus::Finalized;
}

// derse kayıtlı tüm öğrencilerin notlarını, ortalamalarını ve harf notlarını tablo olarak yazdırır
void Course::printGradeList() const {
	string statusText = "Acik";
	if (status == CourseStatus::Grading) {
		statusText = "Not Girisi";
	} else if (status == CourseStatus::Finalized) {
		statusText = "Kesinlesti";
	}

	cout << courseID << " " << name << " (" << statusText << ")\n";
	cout << left << setw(8) << "No" << setw(20) << "Ad Soyad";
	vector<int> colWidths(assessments.size(), 10);
	for (size_t i = 0; i < assessments.size(); ++i) {
		string colName = (assessments[i] != nullptr) ? assessments[i]->getName() : ("Deg " + to_string(i + 1));
		int w = static_cast<int>(colName.size()) + 2;
		if (w > colWidths[i]) {
			colWidths[i] = w;
		}
		cout << right << setw(colWidths[i]) << colName;
	}
	cout << right << setw(11) << "Ortalama" << setw(8) << "Harf" << "\n";

	cout << fixed << setprecision(2);
	for (const Enrollment& e : enrollments) {
		Student* s = e.getStudent();
		if (s == nullptr) {
			continue;
		}

		cout << left << setw(8) << s->getID() << setw(20) << s->getName();
		const vector<double>& scores = e.getScores();
		for (size_t i = 0; i < assessments.size(); ++i) {
			double score = (i < scores.size()) ? scores[i] : 0.0;
			cout << right << setw(colWidths[i]) << score;
		}

		if (status == CourseStatus::Finalized) {
			cout << right << setw(11) << e.getAverage() << setw(8) << e.getLetterGrade();
		} else {
			cout << right << setw(11) << "-" << setw(8) << "-";
		}
		cout << "\n";
	}
}

// tek bir öğrencinin bu dersteki notlarını, ortalamasını ve harf notunu yazdırır
void Course::printStudentGrade(int studentID) const {
	for (const Enrollment& e : enrollments) {
		if (e.getStudent() != nullptr && e.getStudent()->getID() == studentID) {
			string statusText = "Acik";
			if (status == CourseStatus::Grading) {
				statusText = "Not Girisi";
			} else if (status == CourseStatus::Finalized) {
				statusText = "Kesinlesti";
			}

			cout << courseID << " - " << name << " (" << credits << " kredi, " << statusText << ")\n";
			cout << fixed << setprecision(2);

			const vector<double>& scores = e.getScores();
			cout << "  Notlar: ";
			if (assessments.empty()) {
				cout << "-";
			} else {
				for (size_t i = 0; i < assessments.size(); ++i) {
					double score = (i < scores.size()) ? scores[i] : 0.0;
					if (i > 0) {
						cout << " | ";
					}
					string aName = (assessments[i] != nullptr) ? assessments[i]->getName() : ("Deg " + to_string(i + 1));
					cout << aName << ": " << score;
				}
			}

			if (status == CourseStatus::Finalized) {
				cout << " | Ortalama: " << e.getAverage() << " | Harf: " << e.getLetterGrade() << "\n";
			} else {
				cout << " | Ortalama: - | Harf: -\n";
			}
			return;
		}
	}

	throw StudentNotFoundException("Ogrenci bu derse kayitli degil.");
}

// dersin temel bilgilerini (ID, ad, kredi, kontenjan, hoca, durum) tek satırda yazdırır
void Course::printProperties() const {
	string statusText = "Acik";
	if (status == CourseStatus::Grading) {
		statusText = "Not Girisi";
	} else if (status == CourseStatus::Finalized) {
		statusText = "Kesinlesti";
	}

	cout << courseID << " - " << name
	     << " | Kredi: " << credits
	     << " | Kontenjan: " << enrollments.size() << "/" << capacity
	     << " | Ogretim Elemani: "
	     << (instructor != nullptr ? (instructor->getTitle() + " " + instructor->getName()) : "-")
	     << " | Durum: " << statusText << "\n";
}
