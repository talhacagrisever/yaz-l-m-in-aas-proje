#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "models.h"

#define DEFAULT_ODA_DOSYA     "data/odalar.txt"
#define DEFAULT_MUSTERI_DOSYA "data/musteriler.txt"
#define DEFAULT_REZ_DOSYA     "data/rezervasyonlar.txt"

/*
 * Testlerde farkli bir klasor kullanabilmek icin dosya yollari
 * calisma aninda ayarlanabilir. Program icinde tek bir veri
 * erisim noktasi tutulur (Singleton benzeri modul yapisi).
 */
void fm_dosya_yollari_ayarla(const char *oda_yol, const char *musteri_yol, const char *rez_yol);
int fm_dosyalari_hazirla(void);

/* Okuma fonksiyonlari: dinamik dizi doner, cagiran free() etmelidir */
Oda *fm_odalari_yukle(int *adet);
Musteri *fm_musterileri_yukle(int *adet);
Rezervasyon *fm_rezervasyonlari_yukle(int *adet);

/* Guvenli yazma: once gecici dosyaya yazar, sonra rename() ile tasir */
int fm_odalari_kaydet(const Oda *liste, int adet);
int fm_musterileri_kaydet(const Musteri *liste, int adet);
int fm_rezervasyonlari_kaydet(const Rezervasyon *liste, int adet);

/* Sona tek satir ekleme (yeni kayitlar icin) */
int fm_oda_ekle(const Oda *o);
int fm_musteri_ekle(const Musteri *m);
int fm_rezervasyon_ekle(const Rezervasyon *r);

/* Benzersiz ID uretimi */
int fm_sonraki_oda_id(void);
int fm_sonraki_musteri_id(void);
int fm_sonraki_rezervasyon_id(void);

#endif /* FILE_MANAGER_H */
