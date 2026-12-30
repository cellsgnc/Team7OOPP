// Talha Yaşar
// Tarih: 26.12.2026
// Department sınıfının fonksiyonları.
// Bölümdeki tüm kullanıcılar ve dersler burada tutulur: giriş, arama, toplam kredi ve kredi sınırı kontrolüyle derse kayıt işlemleri bu dosya üzerinden yürütülüyor.


#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Course.h"
#include "Enrollment.h"
#include "Exceptions.h"

#include <string>
#include <vector>

// Verilen dersin enrollment listesini tarayarak öğrencinin o derse kayıtlı olup olmadığına bakarız ve kontrol ederiz.

static bool ogrenciKayitliMi(const Course* ders, int ogrenciID) {
    std::vector<Enrollment> kayitlar = ders->getEnrollments();

    for (int i = 0; i < (int)kayitlar.size(); i++) {
        // Burada eşleşen öğrenci ID bulunursa true döndürüp aramayı bitiririz.
        if (kayitlar[i].getStudent()->getID() == ogrenciID) {
            return true;
        }
    }
    // Liste tamamen taranmış olunup,bulunmadığı için false döndürürüz.
    return false;
}

// Constructor: Bölüm adı olmak zorunda eğer boşsa hata fırlattırıp nesne oluşumunu engelleriz.
Department::Department(const std::string& name) {
    if (name.empty()) {
        throw SystemException("Bolum adi bos olamaz.");
    }
    this->name = name;
}

// Destructor: Department composition ilişkisi nedeniyle eklenen Course* ve User*
// pointerlarının sahibi olduğundan, program kapanırken hepsini delete ile temizler.
// Önce dersleri siliyoruz çünkü dersler içinde Instructor*/Student* pointerları tutabiliyor.
Department::~Department() {
    for (int i = 0; i < (int)courses.size(); i++) {
        delete courses[i];
    }
    for (int i = 0; i < (int)users.size(); i++) {
        delete users[i];
    }
}

// Bölüm adını bu fonksiyonda döndürürüz.
std::string Department::getName() const {
    return name;
}

// addUser fonksiyonu bölüme yeni bir kullanıcı yani Student veya Instructor ekler.
// Null pointer ile aynı ID ve aynı kullanıcı adına sahip olma durumlarını kontrol ederiz.
void Department::addUser(User* user) {
    if (user == nullptr) {
        throw SystemException("Bos kullanici eklenemez.");
    }

    // Burada aynı id ve kullanıcı ismi kullanılıp kullanılmadığını kontrol ederiz.
    for (int i = 0; i < (int)users.size(); i++) {
        if (users[i]->getID() == user->getID()) {
            throw SystemException("Bu ID zaten kullaniliyor.");
        }
        if (users[i]->getUsername() == user->getUsername()) {
            throw SystemException("Bu kullanici adi zaten kullaniliyor.");
        }
    }
    //Eğer kontrollerden geçerse listeye aşağıda ekleriz.
    users.push_back(user);//Ekleme
}

// Bölüme yeni bir ders ekler.
// Null pointer ile derse ait ID'nin çakışıp çakışmadığına bakar (Aynı ID durumları)
void Department::addCourse(Course* course) {
    if (course == nullptr) {
        throw SystemException("Bos ders eklenemez.");
    }
    // Tekrar arama döngüsü yazmak yerine Department.h içindeki findByID template'ini kullanıyoruz. Böylece işimizi kolaylaştırmış oluyor.
    if (findByID(courses, course->getID()) != nullptr) {
        throw SystemException("Bu ID'ye sahip ders zaten var.");
    }
    courses.push_back(course);
}

// Dışarıdan listeyi kopyalamadan okuyabilmek için const referans döndürür.
const std::vector<User*>& Department::getUsers() const {
    return users;
}

// Bölümdeki tüm derslerin listesine const referans döndürür.
const std::vector<Course*>& Department::getCourses() const {
    return courses;
}

// Kullanıcı adı ve şifreye göre sistemde eşleşen hesabı arar.
// Eşleşen kullanıcı bulunursa User* döndürür, hiçbiri eşleşmezse hata fırlatırız.
User* Department::login(const std::string& user, const std::string& pass) const {
    for (int i = 0; i < (int)users.size(); i++) {
        if (users[i]->checkAccount(user, pass)) {
            return users[i];
        }
    }
    throw InvalidLoginException("Kullanici adi veya sifre hatali.");
}

// Verilen courseID ile dersi findByID template fonksiyonunu kullanarak arar.
// Ders bulunamazsa exception fırlatırız.
Course* Department::findCourse(int courseID) const {
    Course* ders = findByID(courses, courseID);

    if (ders == nullptr) {
        throw CourseNotFoundException("Ders bulunamadi: " + std::to_string(courseID));
    }
    return ders;
}

// Verilen userID ile kullanıcıyı findByID template fonksiyonunu kullanarak arar.
// Kullanıcı bulunamazsa exception fırlatırız.
User* Department::findUser(int userID) const {
    User* kullanici = findByID(users, userID);

    if (kullanici == nullptr) {
        throw SystemException("Kullanici bulunamadi: " + std::to_string(userID));
    }
    return kullanici;
}

// Öğrenciyi verilen ID'deki derse kaydeder.
// Kayıt öncesi null kontrolü, çift kayıt kontrolü ve maksimum kredi sınırı kontrolü yapılır.
void Department::enroll(Student* s, int courseID) {
    if (s == nullptr) {
        throw StudentNotFoundException("Gecersiz ogrenci.");
    }

    // Dersi bul yoksa hata fırlat
    Course* ders = findCourse(courseID);

    //  Öğrenci aynı derse en fazla bir kez kayıt olabilir bu yüzden bunun burada kontrolü yapılır.
    if (ogrenciKayitliMi(ders, s->getID())) {
        throw DuplicateEnrollmentException("Bu derse zaten kayitlisiniz.");
    }

    // Öğrencinin mevcut kredisi ve yeni dersin kredisi maxCredits'i geçemez bu yüzden burada maxCrediti geçip geçmediği kontrol edilir.
    int mevcutKredi = totalCredits(s->getID());
    int yeniToplam = mevcutKredi + ders->getCredits();

    if (yeniToplam > s->getMaxCredits()) {
        throw CreditLimitExceededException("Kredi siniri asiliyor! (" +std::to_string(yeniToplam) + "/" +std::to_string(s->getMaxCredits()) + ")");
    }

    // Kapasite ve dersin Open durumunda olup olmadığına bakılıp Course::enroll içinde  kontrol edilip kayıt tamamlanır.
    ders->enroll(s);
}

// Öğrencinin bölümde kayıtlı  olduğu tüm derslerin kredi toplamını hesaplayıp döndürür.
int Department::totalCredits(int studentID) const {
    int toplam = 0;
    for (int i = 0; i < (int)courses.size(); i++) {
        // Öğrenci bu dersteyse dersin kredisi toplama eklenir.
        if (ogrenciKayitliMi(courses[i], studentID)) {
            toplam += courses[i]->getCredits();
        }
    }
    return toplam;
}


//Tarih:27.12.2026
