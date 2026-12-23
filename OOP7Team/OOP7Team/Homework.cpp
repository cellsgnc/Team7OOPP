// Can Karaoğlu / 23.12.2026
#include <iostream>
#include "Homework.h"

using namespace std;

Homework::Homework(double maxScore_) : maxScore(maxScore_) {}

double Homework::getMaxScore() const
{
    return maxScore;
}

double Homework::contribution(double score) const
{
    return getWeight() * score / maxScore;
}