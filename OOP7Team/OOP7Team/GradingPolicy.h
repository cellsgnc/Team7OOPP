// Can Karaoğlu / 23.12.2026
#ifndef GRADINGPOLICY_H
#define GRADINGPOLICY_H

#include <"Course.h">

class GradingPolicy
{
public:
    virtual std::string letterFor(average, passed) = 0;
    virtual ~GradingPolicy() default;
};

#endif