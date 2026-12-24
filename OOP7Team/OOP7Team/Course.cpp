// Rıdvan Samet Özsu / 24.12.2026
#include "Course.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

Course::Course(int courseID, const string& name, int credits, int capacity, Instructor* instructor, GradingPolicy* policy)
	: courseID(courseID),
	  name(name),
	  credits(credits),
	  capacity(capacity),
	  status(CourseStatus::Open),
	  instructor(instructor),
	  policy(policy) {
	if (credits <= 0) {
		throw invalid_argument("Course credits must be positive");
	}
	if (capacity <= 0) {
		throw invalid_argument("Course capacity must be positive");
	}
	if (instructor == nullptr) {
		throw invalid_argument("Course instructor cannot be null");
	}
}

Course::~Course() {
	for (Assessment* a : assessments) {
		delete a;
	}
	assessments.clear();
}

int Course::getID() const {
	return courseID;
}

const string& Course::getName() const {
	return name;
}

int Course::getCredits() const {
	return credits;
}

int Course::getCapacity() const {
	return capacity;
}

CourseStatus Course::getStatus() const {
	return status;
}

Instructor* Course::getInstructor() const {
	return instructor;
}

const vector<Assessment*>& Course::getAssessments() const {
	return assessments;
}

const vector<Enrollment>& Course::getEnrollments() const {
	return enrollments;
}

GradingPolicy* Course::getPolicy() const {
	return policy;
}

bool Course::isEnrolled(int studentID) const {
	for (const Enrollment& e : enrollments) {
		if (e.getStudent() != nullptr && e.getStudent()->getID() == studentID) {
			return true;
		}
	}
	return false;
}

void Course::addAssessment(Assessment* a) {
	if (status != CourseStatus::Open) {
		throw logic_error("Assessments can only be added while course is Open");
	}
	if (a == nullptr) {
		throw invalid_argument("Assessment cannot be null");
	}

	double totalWeight = 0.0;
	for (const Assessment* item : assessments) {
		if (item != nullptr) {
			totalWeight += item->getWeight();
		}
	}

	if (totalWeight + a->getWeight() > 100.0 + 1e-9) {
		throw logic_error("Total assessment weight cannot exceed 100");
	}

	assessments.push_back(a);
}

void Course::setPolicy(GradingPolicy* p) {
	if (status != CourseStatus::Open) {
		throw logic_error("Grading policy can only be changed while course is Open");
	}
	if (p == nullptr) {
		throw invalid_argument("Grading policy cannot be null");
	}

	policy = p;
}

void Course::enroll(Student* s) {
	if (status != CourseStatus::Open) {
		throw logic_error("Enrollment is only allowed while course is Open");
	}
	if (s == nullptr) {
		throw invalid_argument("Student cannot be null");
	}

	for (const Enrollment& e : enrollments) {
		if (e.getStudent() != nullptr && e.getStudent()->getID() == s->getID()) {
			throw logic_error("Student is already enrolled in this course");
		}
	}

	if (static_cast<int>(enrollments.size()) >= capacity) {
		throw logic_error("Course capacity is full");
	}

	enrollments.push_back(Enrollment(s));
}

void Course::drop(int studentID) {
	if (status != CourseStatus::Open) {
		throw logic_error("Dropping is only allowed while course is Open");
	}

	for (auto it = enrollments.begin(); it != enrollments.end(); ++it) {
		if (it->getStudent() != nullptr && it->getStudent()->getID() == studentID) {
			enrollments.erase(it);
			return;
		}
	}

	throw invalid_argument("Student is not enrolled in this course");
}

void Course::startGrading() {
	if (status != CourseStatus::Open) {
		throw logic_error("Grading can only start from Open status");
	}
	if (policy == nullptr) {
		throw logic_error("Grading policy must be set before starting grading");
	}

	double totalWeight = 0.0;
	for (const Assessment* item : assessments) {
		if (item != nullptr) {
			totalWeight += item->getWeight();
		}
	}

	if (fabs(totalWeight - 100.0) > 1e-9) {
		throw logic_error("Total assessment weight must be exactly 100 to start grading");
	}

	status = CourseStatus::Grading;
}

void Course::enterScore(int studentID, int index, double score) {
	if (status != CourseStatus::Grading) {
		throw logic_error("Scores can only be entered while course is in Grading status");
	}
	if (index < 0 || static_cast<size_t>(index) >= assessments.size()) {
		throw out_of_range("Invalid assessment index");
	}
	if (assessments[index] == nullptr) {
		throw logic_error("Assessment entry is null");
	}

	assessments[index]->validateScore(score);

	for (Enrollment& e : enrollments) {
		if (e.getStudent() != nullptr && e.getStudent()->getID() == studentID) {
			e.setScore(index, score);
			return;
		}
	}

	throw invalid_argument("Student is not enrolled in this course");
}

void Course::finalizeGrades() {
	if (status != CourseStatus::Grading) {
		throw logic_error("Grades can only be finalized from Grading status");
	}
	if (policy == nullptr) {
		throw logic_error("Grading policy is not set");
	}

	for (Enrollment& e : enrollments) {
		double avg = e.calculateAverage(assessments);

		bool passed = true;
		const vector<double>& scores = e.getScores();
		for (size_t i = 0; i < assessments.size(); ++i) {
			double score = (i < scores.size()) ? scores[i] : 0.0;
			if (assessments[i] != nullptr && !assessments[i]->isPassing(score)) {
				passed = false;
				break;
			}
		}

		e.setLetterGrade(policy->letterFor(avg, passed));
	}

	status = CourseStatus::Finalized;
}

void Course::printGradeList() const {
	string statusText = "Acik";
	if (status == CourseStatus::Grading) {
		statusText = "Not Girisi";
	} else if (status == CourseStatus::Finalized) {
		statusText = "Kesinlesti";
	}

	cout << courseID << " " << name << " (" << statusText << ")\n";
	cout << left << setw(8) << "No" << setw(20) << "Ad Soyad";
	for (size_t i = 0; i < assessments.size(); ++i) {
		cout << right << setw(10) << ("Deg " + to_string(i + 1));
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
			cout << right << setw(10) << score;
		}

		if (status == CourseStatus::Finalized) {
			cout << right << setw(11) << e.getAverage() << setw(8) << e.getLetterGrade();
		} else {
			cout << right << setw(11) << "-" << setw(8) << "-";
		}
		cout << "\n";
	}
}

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
