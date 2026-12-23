// Can Karaoğlu / 23.12.2026
#include <iostream>

#include "Exam.h"

using namespace std;

Exam::Exam(double minScore_) : minScore(minScore_)
{
    if (minScore_ == NULL || minScore < 0)
    {
        minScore = 0;
    }
}

double Exam::getMaxScore() const
{
    //?
}

double Exam::contribution(double score) const
{
    return getWeight() * score / 100;
}

bool Exam::isPassing(double score)
{
    return score >= minScore;
}