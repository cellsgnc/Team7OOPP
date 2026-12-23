// Can Karaoğlu / 23.12.2026
#include <iostream>

#include "Assessment.h"

using namespace std;

Assessment::Assessment()
{
    name = "Midterm";
    weight = //?
}

Assessment::~Assessment()
{
    //?
}

double Assessment::getWeight() const
{
    return weight;
}

void Assessment::validateScore(double score);
{

    if (0 < score && score < getMaxscore())
    {
        cout << "Valid score";
    }
    else
    {
        cout << "Invalid score";
    }
}

bool Assessment::isPassing(double score)
{
}

/*

 Assessment
○ Bir dersin notlandırılan bileşenleri için abstract base class.
○ Önemli attribute’lar:
▪ name – değerlendirmenin adı (örneğin Midterm).
▪ weight – değerlendirmenin ortalamadaki yüzdesi (0’dan büyük olmalıdır).
○ Olası method’lar:
▪ getMaxScore() – geçerli en yüksek notu döndürür.
▪ validateScore(score) – not 0 ile getMaxScore() arasında değilse notu reddeder.
▪ contribution(score) – notun ortalamaya kattığı puanı döndürür.
▪ isPassing(score) – notun değerlendirmenin asgari koşulunu sağlayıp sağlamadığını
döndürür (varsayılan olarak true).

*/