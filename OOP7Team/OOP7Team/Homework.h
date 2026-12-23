// Can Karaoğlu / 23.12.2026
#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

class Homework : public Assessment
{
private:
    double maxScore;

public:
    Homework(double maxScore);
    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif