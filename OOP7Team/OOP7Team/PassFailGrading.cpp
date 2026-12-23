// Can Karaoğlu / 23.12.2026

#include <iostream>

#include "PassFailGrading.h"

using namespace std;

string PassFailGrading::letterFor(double average, bool passed) const
{
    // Öğrencinin hem ortalaması 60 ve üzeri olmalıdır hem sınavlardan geçmiş olmalıdır bu yüzden bu kontrolü yaparız
    if (average >= 60 && passed == true)
    {
        return "YT";
    }
    else
    {
        return "YZ";
    }
}