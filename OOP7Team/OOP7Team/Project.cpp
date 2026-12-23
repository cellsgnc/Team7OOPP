// Can Karaoğlu / 23.12.2026
#include <iostream>
#include "Project.h"

using namespace std;

Project::Project(string n, double w, double bonusLimit_) : Assessment(n, w)
{
    // bonus limit negatif mi diye kontrol ederiz çünkü ekstra pozitif ekleme yapmalıdır
    if (bonusLimit_ < 0)
    {
        bonusLimit = 0;
    }
    else
    {
        bonusLimit = bonusLimit_;
    }
}

// Maximum puanı varsayılan 100ün üstüne girilen bonusları ekleyerek döndürür
double Project::getMaxScore() const
{
    return bonusLimit + 100.0;
}

// Projenin öğrenciye genel puan katkısı ne kadar olacak hesabı yapılır
double Project::contribution(double score) const
{
    return getWeight() * score / 100.0;
}