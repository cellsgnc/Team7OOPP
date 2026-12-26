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

// Dönem içinde açılan bir dersi, kayıtlı öğrencileri, değerlendirmeleri ve not kurallarını yöneten sınıf
class Course
{
private:
	int courseID;                      // dersin benzersiz kimliği
	string name;                       // ders adı
	int credits;                       // ders kredisi
	int capacity;                      // en fazla öğrenci sayısı
	CourseStatus status;               // dersin güncel durumu (Open, Grading, Finalized)
	Instructor* instructor;            // dersi veren öğretim elemanı
	vector<Assessment*> assessments;   // dersin değerlendirmeleri
	vector<Enrollment> enrollments;    // derse kayıtlı öğrenciler ve notları
	GradingPolicy* policy;             // dersin notlandırma politikası
public:
	Course(int courseID, const string& name, int credits, int capacity, Instructor* instructor, GradingPolicy* policy = nullptr);
	~Course();

	// pointer sahipliği olduğu için kopyalama kapalı
	Course(const Course&) = delete;
	Course& operator=(const Course&) = delete;

	// getter fonksiyonları
	int getID() const;
	const string& getName() const;
	int getCredits() const;
	int getCapacity() const;
	CourseStatus getStatus() const;
	Instructor* getInstructor() const;
	const vector<Assessment*>& getAssessments() const;
	const vector<Enrollment>& getEnrollments() const;
	GradingPolicy* getPolicy() const;
	bool hasStudent(int studentID) const;

	// ders yönetimi ve notlandırma işlemleri
	void addAssessment(Assessment* a);
	void setPolicy(GradingPolicy* p);
	void enroll(Student* s);
	void drop(int studentID);
	void startGrading();
	void enterScore(int studentID, int index, double score);
	void finalizeGrades();

	// ekrana yazdırma fonksiyonları
	void printGradeList() const;
	void printStudentGrade(int studentID) const;
	void printProperties() const;
};
