// Rıdvan Samet Özsu / 24.12.2026
#include "Enrollment.h"
#include <cmath>
#include <stdexcept>

Enrollment::Enrollment(Student* student)
    : student(student), average(0.0), letterGrade("") {
    if (student == nullptr) {
        throw invalid_argument("Student cannot be null");
    }
}

Enrollment::~Enrollment() {}

Student* Enrollment::getStudent() const {
    return student;
}

const vector<double>& Enrollment::getScores() const {
    return scores;
}

double Enrollment::getAverage() const {
    return average;
}

const string& Enrollment::getLetterGrade() const {
    return letterGrade;
}

void Enrollment::setScore(int index, double score) {
    if (index < 0) {
        throw out_of_range("Assessment index cannot be negative");
    }
    if (static_cast<size_t>(index) >= scores.size()) {
        scores.resize(static_cast<size_t>(index) + 1, 0.0);
    }
    scores[index] = score;
}

double Enrollment::calculateAverage(const vector<Assessment*>& assessments) {
    double total = 0.0;

    for (size_t i = 0; i < assessments.size(); ++i) {
        
        double score = (i < scores.size()) ? scores[i] : 0.0;

        if (assessments[i] != nullptr) {
            total += assessments[i]->contribution(score);
        }
    }

    if (total > 100.0) {
        total = 100.0;
    }

    average = std::round(total * 100.0) / 100.0;
    return average;
}

void Enrollment::setLetterGrade(const string& letterGrade) {
    this->letterGrade = letterGrade;
}