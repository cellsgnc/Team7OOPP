// Can Karaoğlu / 23.12.2026

#ifndef ASSESMENT_H
#define ASSESMENT_H

class Assessment
{
private:
    std::string name;
    double weight;

public:
    Assessment();
    virtual ~Assessment() = default;
    double getWeight() const;
    void validateScore(double score);
    virtual double getMaxScore() const = 0;
    virtual double contribution(double score) const = 0;
    virtual bool isPassing(double score);
};

#endif