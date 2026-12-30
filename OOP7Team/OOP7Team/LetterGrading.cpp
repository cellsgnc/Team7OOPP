// Can Karaoğlu / 23.12.2026
#include <iostream>
#include "LetterGrading.h"

using namespace std;

string LetterGrading::letterFor(double average, bool passed) const
{
    // ortalaması kurtarsa bile eğer barajı geçemediği sınavı varsa öğrencinin kalması için bu kontrol yapılır
    if (!passed)
    {
        return "FF";
    }

    if (average >= 90.0)
    {
        return "AA";
    }
    else if (average >= 85.0)
    {
        return "BA";
    }
    else if (average >= 80.0)
    {
        return "BB";
    }
    else if (average >= 75.0)
    {
        return "CB";
    }
    else if (average >= 70.0)
    {
        return "CC";
    }
    else if (average >= 65.0)
    {
        return "DC";
    }
    else if (average >= 60.0)
    {
        return "DD";
    }
    else if (average >= 50.0)
    {
        return "FD";
    }
    else
    {
        return "FF";
    }
}