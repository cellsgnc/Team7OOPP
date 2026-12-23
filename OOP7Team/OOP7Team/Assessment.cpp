// Can Karaoğlu / 23.12.2026
#include <iostream>
#include <stdexcept>

#include "Assessment.h"

using namespace std;

Assessment::Assessment(string name_, double weight_) : name(name_)
{
    if (weight_ < 0)
    {
        throw out_of_range("Invalid weight");
    }
    weight = weight_;
}

double Assessment::getWeight() const
{
    return weight;
}

void Assessment::validateScore(double score) const
{
    if (0 > score || score > getMaxScore())
    {
        throw out_of_range("Invalid score");
    }
}

bool Assessment::isPassing(double score) const
{
    return true;
}