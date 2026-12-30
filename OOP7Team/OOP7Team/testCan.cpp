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

void kontrol(const string &testAdi, bool basarili)
{
    if (basarili)
    {
        cout << "[GECTI] " << testAdi << "\n";
    }
    else
    {
        cout << "[GECMEDI] " << testAdi << "\n";
    }
}

int main()
{
    // 1. Negatif ve sifir weight
    try
    {
        Exam e("Hatali1", -5, 40);
        kontrol("Negatif weight reddedilmeli", false);
    }
    catch (const out_of_range &)
    {
        kontrol("Negatif weight reddedilmeli", true);
    }

    try
    {
        Exam e("Hatali2", 0, 40);
        kontrol("Sifir weight reddedilmeli", false);
    }
    catch (const out_of_range &)
    {
        kontrol("Sifir weight reddedilmeli", true);
    }

    // 2. Exam
    Exam e1("Vize", 40, 50);
    Exam e2("Final", 60, -10);

    kontrol("Exam getWeight", e1.getWeight() == 40);
    kontrol("Exam getMaxScore", e1.getMaxScore() == 100);
    kontrol("Exam contribution", e1.contribution(75) == 30);
    kontrol("Exam isPassing (minScore alti)", !e1.isPassing(49));
    kontrol("Exam isPassing (minScore esit)", e1.isPassing(50));
    kontrol("Exam negatif minScore 0 olmali", e2.isPassing(0));

    try
    {
        e1.validateScore(85);
        kontrol("Exam gecerli score kabul edilmeli", true);
    }
    catch (const out_of_range &)
    {
        kontrol("Exam gecerli score kabul edilmeli", false);
    }

    try
    {
        e1.validateScore(-1);
        kontrol("Exam negatif score reddedilmeli", false);
    }
    catch (const out_of_range &)
    {
        kontrol("Exam negatif score reddedilmeli", true);
    }

    try
    {
        e1.validateScore(101);
        kontrol("Exam 100 ustu score reddedilmeli", false);
    }
    catch (const out_of_range &)
    {
        kontrol("Exam 100 ustu score reddedilmeli", true);
    }

    // 3. Homework
    Homework h1("Odev1", 20, 50);

    kontrol("Homework getMaxScore", h1.getMaxScore() == 50);
    kontrol("Homework contribution", h1.contribution(25) == 10);
    kontrol("Homework isPassing true olmali", h1.isPassing(0));

    try
    {
        h1.validateScore(51);
        kontrol("Homework maxScore ustu score reddedilmeli", false);
    }
    catch (const out_of_range &)
    {
        kontrol("Homework maxScore ustu score reddedilmeli", true);
    }

    // 4. Project
    Project p1("Proje1", 30, 15);
    Project p2("Proje2", 30, -20);

    kontrol("Project getMaxScore (bonuslu)", p1.getMaxScore() == 115);
    kontrol("Project negatif bonusLimit 0 olmali", p2.getMaxScore() == 100);
    kontrol("Project contribution", p1.contribution(100) == 30);
    kontrol("Project isPassing true olmali", p1.isPassing(0));

    try
    {
        p1.validateScore(116);
        kontrol("Project maxScore ustu score reddedilmeli", false);
    }
    catch (const out_of_range &)
    {
        kontrol("Project maxScore ustu score reddedilmeli", true);
    }

    // 5. LetterGrading
    LetterGrading lg;
    kontrol("LetterGrading baraj kaldi", lg.letterFor(95, false) == "FF");
    kontrol("LetterGrading AA", lg.letterFor(90, true) == "AA");
    kontrol("LetterGrading DD", lg.letterFor(60, true) == "DD");
    kontrol("LetterGrading FF", lg.letterFor(49, true) == "FF");

    // 6. PassFailGrading
    PassFailGrading pf;
    kontrol("PassFail 60 + true", pf.letterFor(60, true) == "YT");
    kontrol("PassFail 80 + false", pf.letterFor(80, false) == "YZ");
    kontrol("PassFail 59 + true", pf.letterFor(59, true) == "YZ");

    // 7. Polimorfizm
    Assessment *aPtr = &p1;
    kontrol("Polimorfizm getMaxScore", aPtr->getMaxScore() == 115);
    kontrol("Polimorfizm contribution", aPtr->contribution(100) == 30);
    kontrol("Polimorfizm isPassing", aPtr->isPassing(0));

    GradingPolicy *gPtr = &pf;
    kontrol("Polimorfizm letterFor", gPtr->letterFor(70, true) == "YT");

    cout << "Bitti\n";
    return 0;
}