// Rýdvan Samet Özsu / 23.12.2026


#pragma once
#include "Instructor.h"
#include "GradingPolicy.h"
#include "Assessment.h"
#include "Enrollment.h"
#include "CourseStatus.h"
#include <string>
#include <vector>

using namespace std;

class Course
{
private:
	int courseID;
	string name;
	int credits;
	int capacity;
	CourseStatus status;
	Instructor* Insturctor;
	vector<Assessment> assessments;
	vector<Enrollment> enrollments;
	GradingPolicy* policy;
public:
	int getID() const;
	void addAssessment(Assessment*);
	void setPolicy(GradingPolicy*);
	void enroll(Student*);
	void drop(int);//parametreyi kontrol et böyle bi class yok
	void startGrading();
	void enterScore(int, int, double);//parametreyi kontrol et böyle bi class yok
	void finalizeGrades();
	void printGradeList();
	void printProperties();
};

