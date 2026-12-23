// Can Karaoğlu / 23.12.2026

// Öğrencinin harf notunu gireriz eğer sınavda baraj puanı geçemediyse kalmıştır
// her bir harf notu aralığı belirlenmiştir 60ın altında FD FF belirlenmiştir

#ifndef LETTERGRADING_H
#define LETTERGRADING_H

#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy

{
public:
    std::string letterFor(double average, bool passed) const override;
};

#endif