// Can Karaoğlu / 23.12.2026
#include <iostream>

#include "Exam.h"

using namespace std;

// Exam ataması yapar üst soyut sınıfı çağırır minimum skoru 0 veya üstünde bir değer belirler
Exam::Exam(std::string n, double w, double minScore_) : Assessment(n, w)
{
    if (minScore_ < 0)
    {
        minScore = 0;
    }
    else
    {
        minScore = minScore_;
    }
}

// maksimum değeri döndürür yani 100
double Exam::getMaxScore() const
{
    return 100;
}

// sınavın genel katkısı ne kadar ölçer
double Exam::contribution(double score) const
{
    return getWeight() * score / 100.0;
}

//  Assessmenttaki isPassingi override eder ve sınavda barajı geçemediyse false geçtiyse true döndürür
bool Exam::isPassing(double score) const
{
    return score >= minScore;
}