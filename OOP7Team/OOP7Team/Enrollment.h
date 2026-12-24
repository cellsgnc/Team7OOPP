// Rýdvan Samet Özsu / 23.12.2026
#pragma once
#include "Student.h"
#include <vector>
#include <string>

using namespace std;

class Enrollment
{
private:
	Student* student;
	vector<double> scores;
	double average;
	string letterGrade;
public:
	void setScore(int, double);//parametreyi kontrol et böyle bi class yok
	double calculateAverage(const vector<Assessment*>&);
	void setLetterGrade(string);
};

