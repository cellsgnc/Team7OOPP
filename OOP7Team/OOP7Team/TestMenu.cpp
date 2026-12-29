/*
 * Dosya: TestMenu.cpp
 * Yazar: Celil SİĞİNÇ
 * Tarih: 29.12.2026
 * Aciklama: Menu ve Exceptions.h dosyalari icin birim ve uctan uca entegrasyon
 *           test programi. Ana main() ile cakismamasi icin OOP7Team.vcxproj
 *           projesine dahil edilmez; main/deneme dalinda tum siniflar
 *           birlestiginde bagimsiz olarak derlenip calistirilir.
 */

#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Course.h"
#include "CourseStatus.h"
#include "Department.h"
#include "Enrollment.h"
#include "Exam.h"
#include "Exceptions.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "Menu.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"

static int gecenTest = 0;
static int kalanTest = 0;

// Kosulun dogrulugunu kontrol edip sonucu yazdiran yardimci fonksiyon
static void kontrol(bool kosul, const std::string& testAdi) {
    if (kosul) {
        ++gecenTest;
        std::cout << "[GECTI] " << testAdi << "\n";
    }
    else {
        ++kalanTest;
        std::cout << "[KALDI] " << testAdi << "\n";
    }
}

// Metin icinde alt dize (substring) bulunup bulunmadigini kontrol eder
static bool iceriyorMu(const std::string& metin, const std::string& aranan) {
    return metin.find(aranan) != std::string::npos;
}

// Ozel istisna siniflarinin varsayilan/ozel mesaj ve kalitim davranisini test eder
template <typename ExcType>
static void istisnaTesti(const std::string& ozelMesaj, const std::string& testAdi) {
    // 1. Varsayilan mesajla firlatma ve kendi turunde yakalama
    bool kendiTurundeYakalandi = false;
    bool varsayilanMesajDolu = false;
    try {
        throw ExcType();
    }
    catch (const ExcType& ex) {
        kendiTurundeYakalandi = true;
        varsayilanMesajDolu = !std::string(ex.what()).empty();
    }
    catch (...) {
        kendiTurundeYakalandi = false;
    }

    // 2. Ozel mesajla firlatma ve SystemException (taban sinif) uzerinden yakalama
    bool tabanSiniftaYakalandi = false;
    bool ozelMesajEslesiyor = false;
    try {
        throw ExcType(ozelMesaj);
    }
    catch (const SystemException& ex) {
        tabanSiniftaYakalandi = true;
        ozelMesajEslesiyor = (std::string(ex.what()) == ozelMesaj);
    }
    catch (...) {
        tabanSiniftaYakalandi = false;
    }

    // 3. std::runtime_error uzerinden polimorfik yakalama
    bool runtimeErrorOlarakYakalandi = false;
    try {
        throw ExcType(ozelMesaj);
    }
    catch (const std::runtime_error& ex) {
        runtimeErrorOlarakYakalandi = (std::string(ex.what()) == ozelMesaj);
    }
    catch (...) {
        runtimeErrorOlarakYakalandi = false;
    }

    kontrol(
        kendiTurundeYakalandi && varsayilanMesajDolu &&
        tabanSiniftaYakalandi && ozelMesajEslesiyor &&
        runtimeErrorOlarakYakalandi,
        testAdi
    );
}

// Menu::run() fonksiyonunu otomatik girdi ile test etmek icin RAII akis yonlendirici
struct StreamYonlendirici {
    std::istringstream giris;
    std::ostringstream cikis;
    std::streambuf* eskiCin;
    std::streambuf* eskiCout;

    explicit StreamYonlendirici(const std::string& otomatikGirdi)
        : giris(otomatikGirdi),
          eskiCin(std::cin.rdbuf(giris.rdbuf())),
          eskiCout(std::cout.rdbuf(cikis.rdbuf())) {}

    ~StreamYonlendirici() {
        std::cin.rdbuf(eskiCin);
        std::cout.rdbuf(eskiCout);
    }

    std::string alCikti() const {
        return cikis.str();
    }
};

// Entegrasyon testleri icin ornek bolum verisini kurar
static void ornekVeriKur(Department& dept) {
    Instructor* inst1 = new Instructor(2001, "Burak Demir", "bdemir", "1234", "Prof. Dr.");
    Instructor* inst2 = new Instructor(2002, "Kerem Deniz", "kdeniz", "1234", "Dr. Ogr. Uyesi");
    dept.addUser(inst1);
    dept.addUser(inst2);

    Student* stu1 = new Student(1001, "Ali Tas", "atas", "12345", 30);
    Student* stu2 = new Student(1002, "Ayse Yilmaz", "ayilmaz", "12345", 30);
    Student* stu3 = new Student(1003, "Mert Kara", "mkara", "12345", 30);
    Student* stu4 = new Student(1004, "Ceylin Su", "csu", "12345", 20);
    Student* stu5 = new Student(1005, "Ismail Kapi", "ikapi", "12345", 10);
    dept.addUser(stu1);
    dept.addUser(stu2);
    dept.addUser(stu3);
    dept.addUser(stu4);
    dept.addUser(stu5);

    Course* c101 = new Course(101, "Nesne Tabanli Programlama I", 4, 3, inst1);
    c101->setPolicy(new LetterGrading());
    c101->addAssessment(new Exam("Vize", 30.0, 0.0));
    c101->addAssessment(new Homework("Odev", 20.0, 10.0));
    c101->addAssessment(new Exam("Final", 50.0, 40.0));
    dept.addCourse(c101);

    Course* c102 = new Course(102, "Veri Yapilari", 4, 4, inst1);
    c102->setPolicy(new LetterGrading());
    c102->addAssessment(new Exam("Vize", 30.0, 0.0));
    c102->addAssessment(new Project("Donem Projesi", 30.0, 10.0));
    c102->addAssessment(new Exam("Final", 40.0, 35.0));
    dept.addCourse(c102);

    Course* c103 = new Course(103, "Numerical Methods", 3, 5, inst2);
    c103->setPolicy(new LetterGrading());
    c103->addAssessment(new Homework("Odev 1", 15.0, 20.0));
    c103->addAssessment(new Project("Takim Projesi", 35.0, 15.0));
    c103->addAssessment(new Exam("Final", 50.0, 40.0));
    dept.addCourse(c103);

    Course* c104 = new Course(104, "Sayisal Tasarim", 2, 5, inst2);
    c104->setPolicy(new PassFailGrading());
    c104->addAssessment(new Homework("Makale Incelemesi", 25.0, 10.0));
    c104->addAssessment(new Project("Sunum Projesi", 35.0, 5.0));
    c104->addAssessment(new Exam("Final", 40.0, 50.0));
    dept.addCourse(c104);

    dept.enroll(stu1, 101);
    dept.enroll(stu2, 102);
    dept.enroll(stu1, 103);
    dept.enroll(stu3, 104);
    dept.enroll(stu4, 101);
}

// Menu::run() fonksiyonunu verilen girdi dizisiyle calistirip konsol ciktisini dondurur
static std::string menuyuCalistir(Department& dept, const std::string& girdi) {
    Menu menu(dept);
    std::string cikti;
    {
        StreamYonlendirici yonlendirici(girdi);
        menu.run();
        cikti = yonlendirici.alCikti();
    }
    return cikti;
}

int main() {
    std::cout << "===== 4. Kisi Birim ve Entegrasyon Testleri (Menu, Exceptions.h) =====\n\n";

    // ---------------- 1. Exceptions.h Testleri ----------------
    std::cout << "--- 1. Exceptions.h Istisna Hiyerarsisi Testleri ---\n";

    // Temel sinif SystemException -> std::runtime_error -> std::exception
    bool temelYakalandi = false;
    try {
        throw SystemException("Temel sistem hatasi");
    }
    catch (const std::runtime_error& ex) {
        temelYakalandi = (std::string(ex.what()) == "Temel sistem hatasi");
    }
    kontrol(temelYakalandi, "SystemException -> std::runtime_error kalitimi");

    bool stdExceptionYakalandi = false;
    try {
        throw SystemException("Genel hata");
    }
    catch (const std::exception& ex) {
        stdExceptionYakalandi = (std::string(ex.what()) == "Genel hata");
    }
    kontrol(stdExceptionYakalandi, "SystemException -> std::exception polimorfik yakalama");

    // 12 ozel istisna sinifinin tamamini dogrula
    istisnaTesti<InvalidLoginException>("Ozel giris hatasi", "InvalidLoginException");
    istisnaTesti<CourseNotFoundException>("Ozel ders bulunamadi", "CourseNotFoundException");
    istisnaTesti<StudentNotFoundException>("Ozel ogrenci bulunamadi", "StudentNotFoundException");
    istisnaTesti<CapacityExceededException>("Ozel kapasite dolu", "CapacityExceededException");
    istisnaTesti<DuplicateEnrollmentException>("Ozel cift kayit", "DuplicateEnrollmentException");
    istisnaTesti<CreditLimitExceededException>("Ozel kredi asimi", "CreditLimitExceededException");
    istisnaTesti<InvalidWeightException>("Ozel agirlik hatasi", "InvalidWeightException");
    istisnaTesti<InvalidCourseStatusException>("Ozel durum hatasi", "InvalidCourseStatusException");
    istisnaTesti<InvalidScoreException>("Ozel not hatasi", "InvalidScoreException");
    istisnaTesti<InvalidPolicyException>("Ozel politika hatasi", "InvalidPolicyException");
    istisnaTesti<UnauthorizedActionException>("Ozel yetki hatasi", "UnauthorizedActionException");
    istisnaTesti<InvalidInputException>("Ozel girdi hatasi", "InvalidInputException");

    // ---------------- 2. Menu Birim ve Girdi Dogrulama Testleri ----------------
    std::cout << "\n--- 2. Menu Birim ve Girdi Dogrulama Testleri ---\n";

    // 2.1 Bos bolumde cikis ve bos ders listesi
    {
        Department bosBolum("Bos Bolum");

        std::string cikisCiktisi = menuyuCalistir(bosBolum, "3\n");
        kontrol(
            iceriyorMu(cikisCiktisi, "Ana Menu") &&
            iceriyorMu(cikisCiktisi, "Sistemden cikis yapiliyor"),
            "Menu ana menu acilisi ve cikis (secim: 3)"
        );

        std::string bosListeCiktisi = menuyuCalistir(bosBolum, "2\n\n3\n");
        kontrol(
            iceriyorMu(bosListeCiktisi, "Sistemde kayitli ders bulunmamaktadir."),
            "Menu bos bolumde ders listeleme (secim: 2)"
        );
    }

    // 2.2 Dolu bolumde ders listeleme, gecersiz secim, harf girisi ve hatali giris
    {
        Department dept("Bilgisayar Muhendisligi");
        ornekVeriKur(dept);

        std::string listeCiktisi = menuyuCalistir(dept, "2\n\n3\n");
        kontrol(
            iceriyorMu(listeCiktisi, "101 - Nesne Tabanli Programlama I") &&
            iceriyorMu(listeCiktisi, "102 - Veri Yapilari") &&
            iceriyorMu(listeCiktisi, "103 - Numerical Methods") &&
            iceriyorMu(listeCiktisi, "104 - Sayisal Tasarim") &&
            iceriyorMu(listeCiktisi, "Devam etmek icin Enter'a basiniz..."),
            "Menu 4 dersi dogru listeleme ve bekleme"
        );

        std::string aralikDisiCiktisi = menuyuCalistir(dept, "9\n\n3\n");
        kontrol(
            iceriyorMu(aralikDisiCiktisi, "Lutfen 1 ile 3 arasinda bir secim yapiniz.") &&
            iceriyorMu(aralikDisiCiktisi, "Devam etmek icin Enter'a basiniz...") &&
            iceriyorMu(aralikDisiCiktisi, "Sistemden cikis yapiliyor"),
            "Menu aralik disi secim yakalama ve bekleme (secim: 9)"
        );

        std::string harfGirdiCiktisi = menuyuCalistir(dept, "abc\n\n3\n");
        kontrol(
            iceriyorMu(harfGirdiCiktisi, "Gecersiz tam sayi girisi.") &&
            iceriyorMu(harfGirdiCiktisi, "Sistemden cikis yapiliyor"),
            "Menu sayi yerine harf girisinde kurtarma (abc)"
        );

        std::string hataliLoginCiktisi = menuyuCalistir(dept, "1\nyanlis\n0000\n\n3\n");
        kontrol(
            iceriyorMu(hataliLoginCiktisi, "Kullanici adi veya sifre hatali.") &&
            iceriyorMu(hataliLoginCiktisi, "Sistemden cikis yapiliyor"),
            "Menu hatali giris istisnasini yakalama"
        );
    }

    // ---------------- 3. Uctan Uca Entegrasyon Testi ----------------
    std::cout << "\n--- 3. Uctan Uca Entegrasyon Testi (Menu::run + Rol Menuleri) ---\n";

    {
        Department dept("Bilgisayar Muhendisligi");
        ornekVeriKur(dept);

        // Senaryo:
        // 1) Ali Tas (atas/12345): 102'ye kaydolur (11/30), 101'e cift kayit dener (reddedilir), cikar.
        // 2) Ismail Kapi (ikapi/12345, max 10): 101 (4) + 102 (4) alir, 103 (3) dener (11/10 reddedilir), cikar.
        // 3) Burak Demir (bdemir/1234): 101 icin not girisini baslatir, gecersiz odev notu (15) dener (reddedilir),
        //    Ali Tas (70, 8, 60 -> 67.00 DC) ve Ceylin Su (85, 10, 35 -> 63.00 FF) notlarini girer,
        //    kesinlestirir, not listesini gosterir, cikar.
        // 4) Ana menuden cikis yapar (3).
        std::string senaryoGirdisi =
            "1\natas\n12345\n"
            "2\n102\n"
            "2\n101\n"
            "5\n"
            "1\nikapi\n12345\n"
            "2\n101\n"
            "2\n102\n"
            "2\n103\n"
            "5\n"
            "1\nbdemir\n1234\n"
            "4\n101\n"
            "5\n101\n1001\n1\n15\n"
            "5\n101\n1001\n0\n70\n"
            "5\n101\n1001\n1\n8\n"
            "5\n101\n1001\n2\n60\n"
            "5\n101\n1004\n0\n85\n"
            "5\n101\n1004\n1\n10\n"
            "5\n101\n1004\n2\n35\n"
            "6\n101\n"
            "7\n101\n"
            "8\n"
            "3\n";

        std::string senaryoCiktisi = menuyuCalistir(dept, senaryoGirdisi);

        kontrol(iceriyorMu(senaryoCiktisi, "Hos geldiniz, Ali Tas (Student)"), "Polimorfik ogrenci girisi (Ali Tas)");
        kontrol(iceriyorMu(senaryoCiktisi, "Bu derse zaten kayitlisiniz."), "Cift kayit engeli (101)");
        kontrol(iceriyorMu(senaryoCiktisi, "Kredi siniri asiliyor! (11/10)"), "Kredi siniri engeli (Ismail Kapi)");
        kontrol(iceriyorMu(senaryoCiktisi, "Hos geldiniz, Burak Demir (Instructor)"), "Polimorfik ogretim elemani girisi (Burak Demir)");
        kontrol(iceriyorMu(senaryoCiktisi, "Not girisi baslatildi."), "Not girisi baslatma (Open -> Grading)");
        kontrol(iceriyorMu(senaryoCiktisi, "Girilen not gecerli aralik disinda."), "Gecersiz not reddi (Odev: 15/10)");
        kontrol(iceriyorMu(senaryoCiktisi, "Notlar kesinlestirildi."), "Notlarin kesinlestirilmesi (Grading -> Finalized)");
        kontrol(iceriyorMu(senaryoCiktisi, "Sistemden cikis yapiliyor"), "Entegrasyon senaryosu temiz cikis");

        // Model durumunu dogrudan dogrula
        Course* c101 = dept.findCourse(101);
        kontrol(dept.totalCredits(1001) == 11, "Ali Tas toplam kredi == 11");
        kontrol(dept.totalCredits(1005) == 8, "Ismail Kapi toplam kredi == 8 (kredi asimi veriyi bozmadi)");
        kontrol(c101->getStatus() == CourseStatus::Finalized, "101 dersi durumu Finalized");

        const std::vector<Enrollment>& kayitlar = c101->getEnrollments();
        bool aliNotDogru = false;
        bool ceylinNotDogru = false;
        for (size_t i = 0; i < kayitlar.size(); ++i) {
            Student* s = kayitlar[i].getStudent();
            if (s != nullptr && s->getID() == 1001) {
                aliNotDogru = (std::fabs(kayitlar[i].getAverage() - 67.00) < 1e-9) &&
                              (kayitlar[i].getLetterGrade() == "DC");
            }
            if (s != nullptr && s->getID() == 1004) {
                ceylinNotDogru = (std::fabs(kayitlar[i].getAverage() - 63.00) < 1e-9) &&
                                 (kayitlar[i].getLetterGrade() == "FF");
            }
        }
        kontrol(aliNotDogru, "Ali Tas ortalama 67.00 ve harf notu DC");
        kontrol(ceylinNotDogru, "Ceylin Su ortalama 63.00 ve barajdan FF");
    }

    // ---------------- Test Ozeti ----------------
    std::cout << "\n========================================\n";
    std::cout << "Gecen test: " << gecenTest << " | Kalan test: " << kalanTest << "\n";
    std::cout << "========================================\n";

    return (kalanTest == 0) ? 0 : 1;
}
