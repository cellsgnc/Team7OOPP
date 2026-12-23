// Can Karaoğlu / 23.12.2026
#include <iostream>
#include "PassFailGrading.h"

using namespace std;

string PassFailGrading::letterFor(average, passed)
{
    if (average >= 60 && passed == true)
    {
        return "YT";
    }
    else
    {
        return "YZ";
    }
}