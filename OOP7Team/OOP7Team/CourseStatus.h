// Rıdvan Samet Özsu / 23.12.2026
#pragma once

// Dersin yaşam döngüsü durumlarını tutar (sadece ileri gider: Open -> Grading -> Finalized)
enum class CourseStatus {
	Open,      // kayıt, değerlendirme ve politika değişikliğine açık
	Grading,   // not girişi yapılıyor, yapı değiştirilemez
	Finalized  // notlar kesinleşti, artık değişiklik yapılamaz
};
