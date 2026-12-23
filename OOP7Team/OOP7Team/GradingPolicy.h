// Can Karaoğlu / 23.12.2026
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