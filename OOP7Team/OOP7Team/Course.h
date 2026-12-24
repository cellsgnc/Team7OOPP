// Rıdvan Samet Özsu / 23.12.2026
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
	Instructor* instructor;
	vector<Assessment*> assessments;
	vector<Enrollment> enrollments;
	GradingPolicy* policy;
public:
	Course(int courseID, const string& name, int credits, int capacity, Instructor* instructor, GradingPolicy* policy = nullptr);
	~Course();

	Course(const Course&) = delete;
	Course& operator=(const Course&) = delete;

	int getID() const;
	const string& getName() const;
	int getCredits() const;
	int getCapacity() const;
	CourseStatus getStatus() const;
	Instructor* getInstructor() const;
	const vector<Assessment*>& getAssessments() const;
	const vector<Enrollment>& getEnrollments() const;
	GradingPolicy* getPolicy() const;
	bool isEnrolled(int studentID) const;

	void addAssessment(Assessment* a);
	void setPolicy(GradingPolicy* p);
	void enroll(Student* s);
	void drop(int studentID);
	void startGrading();
	void enterScore(int studentID, int index, double score);
	void finalizeGrades();
	void printGradeList() const;
	void printProperties() const;
};
