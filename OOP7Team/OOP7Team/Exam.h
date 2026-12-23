// Can Karaoğlu / 23.12.2026

// Sınav değerlerinin tutulduğu sınıf (minimum, maximum puanlar)

#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

class Exam : public Assessment
{
private:
    double minScore;

public:
    Exam(std::string n, double w, double minScore_);
    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override;
};

#endif