// Talha Yaşar
// Tarih: 24.12.2026
// User soyut temel sınıfının fonksiyonları.
// Öğrenci ve öğretim elemanlarının ortak bilgileri ve sisteme giriş kontrolü burada tutuluyor.

#include "User.h"

#include <string>
#include <stdexcept>

// İnitializer list ile alanları direkt dolduruyoruz.
// Sonrasında hatalı veya boş bilgiyle kullanıcı oluşturulmasın diye tek tek kontrol ediyoruz.
User::User(int userID, const std::string& name, const std::string& username, const std::string& password)
	:userID(userID), name(name), username(username), password(password)
{
	// ID 0 veya negatif olamaz, pozitif bir sayı olmak zorunda
	if (userID <= 0)
		throw std::invalid_argument("UserID pozitif bir sayı olmak zorunda. Pozitif bir sayı giriniz");
	// Ad soyad boş bırakılırsa hata fırlat
	if (name.empty())
		throw std::invalid_argument("Ad kısmı boş olamaz. Ad kısmını doldurunuz");
	// Giriş yapabilmek için kullanıcı adı boş olamaz.Boş bırakılırsa hata fırlat
	if (username.empty())
		throw std::invalid_argument("Kullanıcı adı kısmı boş olamaz Kullanıcı adı kısmını doldurunuz");
	// Giriş yapabilmek için kullanıcı adı boş olamaz.Boş bırakılırsa hata fırlat
	if (password.empty())
		throw std::invalid_argument("Şifreniz olmadan sisteme giriş sağlamayamazsınız. Şifrenizi giriniz.");

}

// Base class destructor'ı .h dosyasında virtual tanımlandı.
// Ekstra pointer temizliği gerekmediği için default bıraktık.
User::~User() = default;

// Kullanıcının kimlik numarasını döndürür.
int User::getID() const {
	return userID;
}

// Kullanıcının ad soyad bilgisini döndürür.
std::string User::getName() const {
	return name;
}

// Kullanıcının sisteme girişte kullandığı kullanıcı adını döndürür.
std::string User::getUsername() const {
	return username;
}

// Girilen kullanıcı adı ve şifreyi bu nesnedeki bilgilerle karşılaştırır.
// İkisi de birebir eşleşirse true, en az biri yanlışsa false döndürür.
bool User::checkAccount(const std::string& user, const std::string& pass) const {
	return(username == user && password == pass);
}


//Tarih:27.12.2026