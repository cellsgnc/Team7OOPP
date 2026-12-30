// Can Karaoğlu / 23.12.2026
#include <iostream>
#include "Homework.h"

using namespace std;

// Ödev maximum puan ataması belirlenen metottur üst soyut sınıfa isim ve ağırlığı aktarılır
Homework::Homework(std::string n, double w, double maxScore_) : Assessment(n, w), maxScore(maxScore_) {}

// Maximum puan döndürülür
double Homework::getMaxScore() const
{
    return maxScore;
}

// Ödevin genel katkısı kaç puan olacak hesabı yapılır
double Homework::contribution(double score) const
{
    return getWeight() * score / maxScore;
}