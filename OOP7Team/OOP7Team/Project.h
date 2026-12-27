// Can Karaoğlu / 23.12.2026

// Proje değerlerinin tutulduğu sınıf(bonus limit ekleme)

#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

class Project : public Assessment
{
private:
    double bonusLimit;

public:
    Project(std::string n, double w, double bonusLimit_);
    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif