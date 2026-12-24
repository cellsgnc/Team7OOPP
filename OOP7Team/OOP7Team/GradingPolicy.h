// Can Karaoğlu / 23.12.2026

// LetterGrading ve PassFailGrading sınıflarının üst soyut sınıfıdır Course sınıfında kullanılır

#ifndef GRADINGPOLICY_H
#define GRADINGPOLICY_H

#include <string>

class GradingPolicy
{
public:
    virtual std::string letterFor(double average, bool passed) const = 0;
    virtual ~GradingPolicy() = default;
};

#endif