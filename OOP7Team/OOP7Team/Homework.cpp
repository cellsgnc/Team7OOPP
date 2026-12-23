// Can Karaoğlu / 23.12.2026
#include <iostream>
#include "Homework.h"

using namespace std;

Homework::Homework(std::string n, double w, double maxScore_) : Assessment(n, w), maxScore(maxScore_) {}

double Homework::getMaxScore() const
{
    return maxScore;
}

double Homework::contribution(double score) const
{
    return getWeight() * score / maxScore;
}