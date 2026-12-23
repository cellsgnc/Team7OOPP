// Can Karaoğlu / 23.12.2026
#include <iostream>

#include "Exam.h"

using namespace std;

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

double Exam::getMaxScore() const
{
    return 100;
}

double Exam::contribution(double score) const
{
    return getWeight() * score / 100.0;
}

bool Exam::isPassing(double score) const
{
    return score >= minScore;
}