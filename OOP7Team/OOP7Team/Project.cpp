// Can Karaoğlu / 23.12.2026
#include <iostream>
#include "Project.h"

using namespace std;

Project::Project(string n, double w, double bonusLimit_) : Assessment(n, w)
{
    if (bonusLimit_ < 0)
    {
        bonusLimit = 0;
    }
    else
    {
        bonusLimit = bonusLimit_;
    }
}

double Project::getMaxScore() const
{
    return bonusLimit + 100.0;
}

double Project::contribution(double score) const
{
    return getWeight() * score / 100.0;
}