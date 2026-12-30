// Talha Yaþar
// Tarih: 27.12.2026
// User, Student, Instructor ve Department sýnýflarý için test programý.


#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"

#include <iostream>
#include <stdexcept>
#include <string>

static int gecenTest = 0;
static int kalanTest = 0;

// Verilen koþulun doðru olup olmadýðýný kontrol eder
void kontrol(bool kosul, const std::string& testAdi) {
    if (kosul) {
        gecenTest++;
        std::cout << "[GECTI] " << testAdi << std::endl;
    }
    else {
        kalanTest++;
        std::cout << "[KALDI] " << testAdi << std::endl;
    }
}

// Verilen iþlemin hata (exception) fýrlatýp fýrlatmadýðýný test eder
template <typename Func>
void hataBekle(Func islem, const std::string& testAdi) {
    try {
        islem();
        kalanTest++;
        std::cout << "[KALDI] Hata bekleniyordu ama firlatilmadi -> " << testAdi << std::endl;
    }
    catch (const std::exception& e) {
        gecenTest++;
        std::cout << "[GECTI] " << testAdi << " (Hata: " << e.what() << ")" << std::endl;
    }
}

int main() {
    std::cout << "===== 3. Kisi Birim Testleri (User, Student, Instructor, Department) =====\n\n";

    // 1. Constructor ve setter doðrulama testleri
    std::cout << "--- 1. Constructor ve Setter Dogrulamalari ---\n";
    hataBekle([]() { Student s(0, "Ali", "ali", "123", 30); }, "User ID <= 0 reddi");
    hataBekle([]() { Student s(-5, "Ali", "ali", "123", 30); }, "Negatif User ID reddi");
    hataBekle([]() { Student s(1, "", "ali", "123", 30); }, "Bos isim reddi");
    hataBekle([]() { Student s(1, "Ali", "", "123", 30); }, "Bos kullanici adi reddi");
    hataBekle([]() { Student s(1, "Ali", "ali", "", 30); }, "Bos sifre reddi");
    hataBekle([]() { Student s(1, "Ali", "ali", "123", 0); }, "Student maxCredits <= 0 reddi");
    hataBekle([]() { Instructor i(2, "Veli", "veli", "123", ""); }, "Instructor bos unvan reddi");
    hataBekle([]() { Department d(""); }, "Department bos bolum adi reddi");

    // 2. Bölüm, kullanýcý ve ders kurulumu
    std::cout << "\n--- 2. Kullanici Hiyerarsisi ve Polimorfizm ---\n";
    Department dept("Bilgisayar Muhendisligi");
    kontrol(dept.getName() == "Bilgisayar Muhendisligi", "Department::getName");

    Instructor* hoca1 = new Instructor(2001, "Ahmet Yilmaz", "ayilmaz", "1234", "Prof. Dr.");
    Instructor* hoca2 = new Instructor(2002, "Zeynep Demir", "zdemir", "1234", "Dr.");
    // Kredi aþýmýný rahat test etmek için Ali'nin maxCredits deðerini 10 veriyoruz
    Student* ogr1 = new Student(1001, "Ali Kaya", "akaya", "12345", 10);
    Student* ogr2 = new Student(1002, "Ayse Demir", "ademir", "54321", 30);

    // Setter testleri
    hoca2->setTitle("Doc. Dr.");
    kontrol(hoca2->getTitle() == "Doc. Dr.", "Instructor::setTitle");
    hataBekle([&]() { hoca2->setTitle(""); }, "Instructor::setTitle bos reddi");

    ogr2->setMaxCredits(25);
    kontrol(ogr2->getMaxCredits() == 25, "Student::setMaxCredits");
    hataBekle([&]() { ogr2->setMaxCredits(-10); }, "Student::setMaxCredits negatif reddi");

    dept.addUser(hoca1);
    dept.addUser(hoca2);
    dept.addUser(ogr1);
    dept.addUser(ogr2);

    // Tekrarlý veya null kullanýcý ekleme reddi
    hataBekle([&]() { dept.addUser(nullptr); }, "addUser(nullptr) reddi");
    Student kopyaID(1001, "Baska Biri", "baska", "999", 20);
    hataBekle([&]() { dept.addUser(&kopyaID); }, "Ayni ID ile kullanici ekleme reddi");
    Student kopyaUser(1099, "Baska Biri", "akaya", "999", 20);
    hataBekle([&]() { dept.addUser(&kopyaUser); }, "Ayni username ile kullanici ekleme reddi");

    // Polimorfizm kontrolü: User* üzerinden getRole() ve printProperties()
    kontrol(ogr1->getRole() == "Student", "Student::getRole == Student");
    kontrol(hoca1->getRole() == "Instructor", "Instructor::getRole == Instructor");
    for (const User* u : dept.getUsers()) {
        u->printProperties();
    }

    // Dersleri oluþturup bölüme ekle (101 dersinin kapasitesi test için 1)
    Course* c101 = new Course(101, "Nesne Tabanli Programlama I", 4, 1, hoca1);
    Course* c102 = new Course(102, "Veri Yapilari", 4, 30, hoca1);
    Course* c103 = new Course(103, "Algoritmalar", 4, 30, hoca2);

    dept.addCourse(c101);
    dept.addCourse(c102);
    dept.addCourse(c103);

    // Tekrarlý veya null ders ekleme reddi
    hataBekle([&]() { dept.addCourse(nullptr); }, "addCourse(nullptr) reddi");
    Course kopyaDers(101, "Tekrar Ders", 3, 20, hoca1);
    hataBekle([&]() { dept.addCourse(&kopyaDers); }, "Ayni ID ile ders ekleme reddi");

    // 3. Kullanýcý giriþi (login ve checkAccount) testleri
    std::cout << "\n--- 3. Giris (login / checkAccount) Testleri ---\n";
    kontrol(ogr1->checkAccount("akaya", "12345"), "checkAccount dogru bilgiler");
    kontrol(!ogr1->checkAccount("akaya", "yanlis"), "checkAccount yanlis sifre");

    User* girisOgr = dept.login("akaya", "12345");
    kontrol(girisOgr != nullptr && girisOgr->getID() == 1001, "Ogrenci basarili login");

    User* girisHoca = dept.login("ayilmaz", "1234");
    kontrol(girisHoca != nullptr && girisHoca->getID() == 2001, "Ogretim elemani basarili login");

    hataBekle([&]() { dept.login("akaya", "hatali_sifre"); }, "Yanlis sifre ile login reddi");
    hataBekle([&]() { dept.login("olmayan", "12345"); }, "Olmayan kullanici ile login reddi");

    // 4. Ders ve kullanýcý arama (findCourse, findUser, findByID template) testleri
    std::cout << "\n--- 4. Arama (findCourse / findUser / findByID) Testleri ---\n";
    Course* bulunanDers = dept.findCourse(101);
    kontrol(bulunanDers == c101, "findCourse(101) dogru dersi buldu");
    hataBekle([&]() { dept.findCourse(999); }, "Olmayan ders (999) reddi");

    User* bulunanKullanici = dept.findUser(1002);
    kontrol(bulunanKullanici == ogr2, "findUser(1002) dogru kullaniciyi buldu");
    hataBekle([&]() { dept.findUser(9999); }, "Olmayan kullanici (9999) reddi");

    // Þablon fonksiyonun doðrudan hem User* hem Course* vektörlerinde çalýþtýðýný doðrula
    kontrol(findByID(dept.getCourses(), 102) == c102, "findByID template (Course*)");
    kontrol(findByID(dept.getUsers(), 2001) == hoca1, "findByID template (User*)");
    kontrol(findByID(dept.getCourses(), 555) == nullptr, "findByID bulunamayan ID -> nullptr");

    // 5. Derse kayýt, kredi sýnýrý, çift kayýt ve kapasite testleri
    std::cout << "\n--- 5. Kayit, Kredi Asimi, Cift Kayit ve Kapasite Testleri ---\n";
    kontrol(dept.totalCredits(1001) == 0, "Baslangicta toplam kredi 0");

    // Ali (maxCredits = 10) -> 101 (4 kredi) ve 102 (4 kredi) derslerine kaydoluyor
    dept.enroll(ogr1, 101);
    kontrol(dept.totalCredits(1001) == 4, "Ilk kayit sonrasi toplam kredi 4");

    dept.enroll(ogr1, 102);
    kontrol(dept.totalCredits(1001) == 8, "Ikinci kayit sonrasi toplam kredi 8");

    // Kredi aþýmý testi: 8 + 4 = 12 > 10 -> reddedilmeli ve toplam kredi 8 kalmalý
    hataBekle([&]() { dept.enroll(ogr1, 103); }, "Kredi siniri asimi (12/10) reddi");
    kontrol(dept.totalCredits(1001) == 8, "Kredi asimi sonrasi veri bozulmadi (hala 8)");

    // Çift kayýt testi: Ali zaten 101 dersine kayýtlý -> reddedilmeli
    hataBekle([&]() { dept.enroll(ogr1, 101); }, "Ayni derse cift kayit reddi");
    kontrol(dept.totalCredits(1001) == 8, "Cift kayit sonrasi toplam kredi degismedi");

    // Kapasite testi: 101 dersinin kapasitesi 1 ve Ali kayýtlý -> Ayþe reddedilmeli
    hataBekle([&]() { dept.enroll(ogr2, 101); }, "Kapasite dolu (1/1) kayit reddi");
    kontrol(dept.totalCredits(1002) == 0, "Kapasite reddi sonrasi Ayse'nin kredisi hala 0");

    // Null öðrenci ve olmayan ders kayýt testi
    hataBekle([&]() { dept.enroll(nullptr, 102); }, "enroll(nullptr) reddi");
    hataBekle([&]() { dept.enroll(ogr2, 888); }, "Olmayan derse kayit reddi");

    // Ders býrakma sonrasý kredi düþüþü ve yeni derse kayýt testi
    c102->drop(1001);
    kontrol(dept.totalCredits(1001) == 4, "Ders birakma sonrasi kredi 4'e dustu");
    dept.enroll(ogr1, 103);
    kontrol(dept.totalCredits(1001) == 8, "Ders biraktiktan sonra 103 dersine kayit basarili");

    // Sonuç
    std::cout << "\n===== Test Ozeti =====\n";
    std::cout << "Gecen: " << gecenTest << " | Kalan: " << kalanTest << std::endl;

    return (kalanTest == 0) ? 0 : 1;
}