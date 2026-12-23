#include <iostream>
#include <stdexcept>
#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "GradingPolicy.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"

using namespace std;

int main()
{
    // 1. Negatif ve sifir weight
    try
    {
        Exam e("Hatali1", -5, 40);
        cout << "HATA: Negatif weight kabul edildi\n";
    }
    catch (const out_of_range&)
    {
    }

    try
    {
        Exam e("Hatali2", 0, 40);
        cout << "HATA: Sifir weight kabul edildi\n";
    }
    catch (const out_of_range&)
    {
    }

    // 2. Exam
    Exam e1("Vize", 40, 50);
    Exam e2("Final", 60, -10);

    if (e1.getWeight() != 40)
    {
        cout << "HATA: Exam getWeight\n";
    }
    if (e1.getMaxScore() != 100)
    {
        cout << "HATA: Exam getMaxScore\n";
    }
    if (e1.contribution(75) != 30)
    {
        cout << "HATA: Exam contribution\n";
    }
    if (e1.isPassing(49))
    {
        cout << "HATA: Exam isPassing (minScore alti)\n";
    }
    if (!e1.isPassing(50))
    {
        cout << "HATA: Exam isPassing (minScore esit)\n";
    }
    if (!e2.isPassing(0))
    {
        cout << "HATA: Exam negatif minScore 0 olmali\n";
    }

    try
    {
        e1.validateScore(85);
    }
    catch (const out_of_range&)
    {
        cout << "HATA: Exam gecerli score reddedildi\n";
    }

    try
    {
        e1.validateScore(-1);
        cout << "HATA: Exam negatif score kabul edildi\n";
    }
    catch (const out_of_range&)
    {
    }

    try
    {
        e1.validateScore(101);
        cout << "HATA: Exam 100 ustu score kabul edildi\n";
    }
    catch (const out_of_range&)
    {
    }

    // 3. Homework
    Homework h1("Odev1", 20, 50);

    if (h1.getMaxScore() != 50)
    {
        cout << "HATA: Homework getMaxScore\n";
    }
    if (h1.contribution(25) != 10)
    {
        cout << "HATA: Homework contribution\n";
    }
    if (!h1.isPassing(0))
    {
        cout << "HATA: Homework isPassing true olmali\n";
    }

    try
    {
        h1.validateScore(51);
        cout << "HATA: Homework maxScore ustu score kabul edildi\n";
    }
    catch (const out_of_range&)
    {
    }

    // 4. Project
    Project p1("Proje1", 30, 15);
    Project p2("Proje2", 30, -20);

    if (p1.getMaxScore() != 115)
    {
        cout << "HATA: Project getMaxScore (bonuslu)\n";
    }
    if (p2.getMaxScore() != 100)
    {
        cout << "HATA: Project negatif bonusLimit 0 olmali\n";
    }
    if (p1.contribution(100) != 30)
    {
        cout << "HATA: Project contribution\n";
    }
    if (!p1.isPassing(0))
    {
        cout << "HATA: Project isPassing true olmali\n";
    }

    try
    {
        p1.validateScore(116);
        cout << "HATA: Project maxScore ustu score kabul edildi\n";
    }
    catch (const out_of_range&)
    {
    }

    // 5. LetterGrading
    LetterGrading lg;
    if (lg.letterFor(95, false) != "FF")
    {
        cout << "HATA: LetterGrading baraj kaldi\n";
    }
    if (lg.letterFor(90, true) != "AA")
    {
        cout << "HATA: LetterGrading AA\n";
    }
    if (lg.letterFor(60, true) != "DD")
    {
        cout << "HATA: LetterGrading DD\n";
    }
    if (lg.letterFor(49, true) != "FF")
    {
        cout << "HATA: LetterGrading FF\n";
    }

    // 6. PassFailGrading
    PassFailGrading pf;
    if (pf.letterFor(60, true) != "YT")
    {
        cout << "HATA: PassFail 60 + true\n";
    }
    if (pf.letterFor(80, false) != "YZ")
    {
        cout << "HATA: PassFail 80 + false\n";
    }
    if (pf.letterFor(59, true) != "YZ")
    {
        cout << "HATA: PassFail 59 + true\n";
    }

    // 7. Polimorfizm
    Assessment* aPtr = &p1;
    if (aPtr->getMaxScore() != 115)
    {
        cout << "HATA: Polimorfizm getMaxScore\n";
    }
    if (aPtr->contribution(100) != 30)
    {
        cout << "HATA: Polimorfizm contribution\n";
    }
    if (!aPtr->isPassing(0))
    {
        cout << "HATA: Polimorfizm isPassing\n";
    }

    GradingPolicy* gPtr = &pf;
    if (gPtr->letterFor(70, true) != "YT")
    {
        cout << "HATA: Polimorfizm letterFor\n";
    }

    cout << "Bitti\n";
    return 0;
}