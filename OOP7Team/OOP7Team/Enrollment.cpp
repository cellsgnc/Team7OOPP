// Rıdvan Samet Özsu / 26.12.2026
#include "Enrollment.h"
#include "Exceptions.h"
#include <cmath>

// öğrenci kaydını oluşturur, başlangıçta ortalama 0 ve harf notu boş olur
Enrollment::Enrollment(Student* student)
    : student(student), average(0.0), letterGrade("") {
    if (student == nullptr) {
        throw StudentNotFoundException("Ogrenci bos (nullptr) olamaz.");
    }
}

// Student* belleğini Department yönettiği için burada delete yapılmaz
Enrollment::~Enrollment() {}

// kayıtlı öğrenciyi döndürür
Student* Enrollment::getStudent() const {
    return student;
}

// öğrencinin notlar vektörünü döndürür
const vector<double>& Enrollment::getScores() const {
    return scores;
}

// hesaplanan ortalamayı döndürür
double Enrollment::getAverage() const {
    return average;
}

// atanan harf notunu döndürür
const string& Enrollment::getLetterGrade() const {
    return letterGrade;
}

// verilen indeksteki değerlendirmeye not yazar, vektör küçükse 0.0 ile genişletir
void Enrollment::setScore(int index, double score) {
    if (index < 0) {
        throw InvalidScoreException("Degerlendirme indeksi negatif olamaz.");
    }
    if (static_cast<size_t>(index) >= scores.size()) {
        scores.resize(static_cast<size_t>(index) + 1, 0.0);
    }
    scores[index] = score;
}

// tüm değerlendirmelerin katkısını toplayıp iki ondalığa yuvarlanmış ortalamayı hesaplar
double Enrollment::calculateAverage(const vector<Assessment*>& assessments) {
    double total = 0.0;

    for (size_t i = 0; i < assessments.size(); ++i) {
        // not girilmemişse 0.0 kabul edilir
        double score = (i < scores.size()) ? scores[i] : 0.0;

        // her değerlendirme kendi contribution hesabını yapar (polymorphism)
        if (assessments[i] != nullptr) {
            total += assessments[i]->contribution(score);
        }
    }

    // bonus puanla 100'ü geçerse en fazla 100 alınır
    if (total > 100.0) {
        total = 100.0;
    }

    // harf notu hesabından önce iki ondalık basamağa yuvarlanır
    average = std::round(total * 100.0) / 100.0;
    return average;
}

// hesaplanan harf notunu kaydeder
void Enrollment::setLetterGrade(const string& letterGrade) {
    this->letterGrade = letterGrade;
}