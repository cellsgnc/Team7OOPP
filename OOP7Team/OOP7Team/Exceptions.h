/*
 * Dosya: Exceptions.h
 * Yazar: Celil SİĞİNÇ
 * Tarih: 24.12.2026
 * Aciklama: Ders Kayit ve Not Sistemi icin standart C++ tabanli ozel istisna
 *           (exception) siniflarini tanimlar. Sistemdeki tum is kurali
 *           ihlalleri ve kullanici giris hatalari bu siniflarla yonetilir.
 */

#pragma once

#include <stdexcept>
#include <string>

// Tum sistem istisnalari icin temel sinif
class SystemException : public std::runtime_error {
public:
    explicit SystemException(const std::string& message)
        : std::runtime_error(message) {}
};

// Hatali kullanici adi veya sifre ile giris denemesi
class InvalidLoginException : public SystemException {
public:
    explicit InvalidLoginException(
        const std::string& message = "Hatali kullanici adi veya sifre.")
        : SystemException(message) {}
};

// Aranan kimlige (ID) sahip ders bulunamadiginda firlatilir
class CourseNotFoundException : public SystemException {
public:
    explicit CourseNotFoundException(
        const std::string& message = "Belirtilen kimlige sahip ders bulunamadi.")
        : SystemException(message) {}
};

// Aranan kimlige (ID) sahip ogrenci bulunamadiginda firlatilir
class StudentNotFoundException : public SystemException {
public:
    explicit StudentNotFoundException(
        const std::string& message = "Belirtilen kimlige sahip ogrenci bulunamadi.")
        : SystemException(message) {}
};

// Kural 1: Ders kapasitesi doldugunda firlatilir
class CapacityExceededException : public SystemException {
public:
    explicit CapacityExceededException(
        const std::string& message = "Ders kapasitesi dolu, kayit yapilamaz.")
        : SystemException(message) {}
};

// Kural 1: Ayni ogrenci ayni derse ikinci kez kaydolmaya calistiginda firlatilir
class DuplicateEnrollmentException : public SystemException {
public:
    explicit DuplicateEnrollmentException(
        const std::string& message = "Ogrenci bu derse zaten kayitli.")
        : SystemException(message) {}
};

// Kural 2: Ogrencinin maksimum kredi siniri asildiginda firlatilir
class CreditLimitExceededException : public SystemException {
public:
    explicit CreditLimitExceededException(
        const std::string& message = "Ogrencinin maksimum kredi siniri asildi.")
        : SystemException(message) {}
};

// Kural 3: Degerlendirme agirligi gecersiz veya toplam agirlik kurali bozuldugunda firlatilir
class InvalidWeightException : public SystemException {
public:
    explicit InvalidWeightException(
        const std::string& message = "Gecersiz degerlendirme agirligi (toplam 100 kurali ihlal edildi).")
        : SystemException(message) {}
};

// Kural 4: Ders durumu (Open -> Grading -> Finalized) isleme izin vermediginde firlatilir
class InvalidCourseStatusException : public SystemException {
public:
    explicit InvalidCourseStatusException(
        const std::string& message = "Dersin mevcut durumu bu isleme izin vermiyor.")
        : SystemException(message) {}
};

// Girilen not 0 ile getMaxScore() araligi disinda oldugunda firlatilir
class InvalidScoreException : public SystemException {
public:
    explicit InvalidScoreException(
        const std::string& message = "Girilen not gecerli aralik disinda.")
        : SystemException(message) {}
};

// Dersin notlandirma politikasi tanimlanmamis veya gecersiz oldugunda firlatilir
class InvalidPolicyException : public SystemException {
public:
    explicit InvalidPolicyException(
        const std::string& message = "Ders icin gecerli bir notlandirma politikasi belirlenmemis.")
        : SystemException(message) {}
};

// Ogretim elemani kendi vermedigi bir ders uzerinde islem yapmaya calistiginda firlatilir
class UnauthorizedActionException : public SystemException {
public:
    explicit UnauthorizedActionException(
        const std::string& message = "Bu ders uzerinde islem yapma yetkiniz yok.")
        : SystemException(message) {}
};

// Konsol menulerinde gecersiz secim veya formatta veri girildiginde firlatilir
class InvalidInputException : public SystemException {
public:
    explicit InvalidInputException(
        const std::string& message = "Gecersiz giris yaptiniz. Lutfen tekrar deneyin.")
        : SystemException(message) {}
};
