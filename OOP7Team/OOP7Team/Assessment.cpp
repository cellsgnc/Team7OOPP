// Can Karaoğlu / 23.12.2026
#include <iostream>
#include <stdexcept>

#include "Assessment.h"

using namespace std;

// name weight ataması yapar assessmenta bağlı olan sınıfların kullanacağı constructordur
Assessment::Assessment(string name_, double weight_) : name(name_)
{
    if (weight_ <= 0)
    {
        throw out_of_range("Invalid weight");
    }
    weight = weight_;
}

// weight değerini döndürür
double Assessment::getWeight() const
{
    return weight;
}

// puan negatifse veya alabileceği belirlenmiş maksimum değerin üstündeyse hata verir
void Assessment::validateScore(double score) const
{
    if (0 > score || score > getMaxScore())
    {
        throw out_of_range("Invalid score");
    }
}

// varsayılan olarak true atarız fakat Exam sınıfında isPassing ile override ederiz eğer geçemediyse false olur
bool Assessment::isPassing(double score) const
{
    return true;
}

// hangi sınav olduğunu döndürme fonksiyonu "midterm", "finaller" vs.
string Assessment::getName() const
{
    return name;
}