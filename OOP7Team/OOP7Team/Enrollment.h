// Rıdvan Samet Özsu / 23.12.2026
#pragma once
#include "Assessment.h"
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
	Enrollment(Student* student);
	~Enrollment();

	Student* getStudent() const;
	const vector<double>& getScores() const;
	double getAverage() const;
	const string& getLetterGrade() const;

	void setScore(int index, double score);
	double calculateAverage(const vector<Assessment*>& assessments);
	void setLetterGrade(const string& letterGrade);
};
