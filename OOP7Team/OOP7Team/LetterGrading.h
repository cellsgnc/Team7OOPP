// Can Karaoğlu / 23.12.2026
#ifndef LETTERGRADING_H
#define LETTERGRADING_H

#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy

{
public:
    std::string letterFor(double average, bool passed) const override;
};

#endif