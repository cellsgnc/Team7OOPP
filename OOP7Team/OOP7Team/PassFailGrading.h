// Can Karaoğlu / 23.12.2026

// Öğrencinin kalıp kalmadığını hem ortalaması yeterli mi hem de sınavlarda baraj puanı geçmiş mi diye kontrol ederiz

#ifndef PASSFAILGRADING_H
#define PASSFAILGRADING_H

#include "GradingPolicy.h"

class PassFailGrading : public GradingPolicy
{
public:
    std::string letterFor(double average, bool passed) const override;
};

#endif