// Can Karaoğlu / 23.12.2026

// Exam, Project, Homework için soyut sınıftır Course sınıfında kullanılır

#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>

class Assessment
{
private:
    std::string name;
    double weight;

public:
    Assessment(std::string name, double weight);
    virtual ~Assessment() = default;
    double getWeight() const;
    void validateScore(double score) const;
    virtual double getMaxScore() const = 0;
    virtual double contribution(double score) const = 0;
    virtual bool isPassing(double score) const;
    std::string getName() const;
};

#endif