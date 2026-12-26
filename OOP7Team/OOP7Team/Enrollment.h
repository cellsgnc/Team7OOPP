// Rıdvan Samet Özsu / 23.12.2026
#pragma once
#include "Assessment.h"
#include "Student.h"
#include <vector>
#include <string>

using namespace std;

// Bir öğrencinin bir derse kaydını, notlarını ve dönem sonu sonucunu tutan sınıf
class Enrollment
{
private:
	Student* student;        // derse kayıtlı öğrenci
	vector<double> scores;   // değerlendirme sırasına göre öğrencinin notları
	double average;          // kesinleştiğinde hesaplanan ortalama
	string letterGrade;      // kesinleştiğinde atanan harf notu
public:
	Enrollment(Student* student);
	~Enrollment();

	// getter fonksiyonları
	Student* getStudent() const;
	const vector<double>& getScores() const;
	double getAverage() const;
	const string& getLetterGrade() const;

	// not ekleme, ortalama hesaplama ve harf notu atama
	void setScore(int index, double score);
	double calculateAverage(const vector<Assessment*>& assessments);
	void setLetterGrade(const string& letterGrade);
};
