#ifndef MODELS_H
#define MODELS_H

#include <stddef.h>

#define MAX_TIPI_UZUNLUK 24
#define MAX_DURUM_UZUNLUK 16
#define MAX_AD_UZUNLUK 64
#define MAX_TELEFON_UZUNLUK 20
#define MAX_KIMLIK_UZUNLUK 16
#define MAX_TARIH_UZUNLUK 12

/* Odanin fiziksel durumlari */
#define ODA_MUSAIT "MUSAIT"
#define ODA_DOLU   "DOLU"
#define ODA_BAKIM  "BAKIM"

/* Rezervasyon yasam dongusu durumlari */
#define REZ_AKTIF  "AKTIF"
#define REZ_GIRIS  "GIRIS"
#define REZ_CIKIS  "CIKIS"
#define REZ_IPTAL  "IPTAL"

typedef struct {
    int id;
    int oda_no;
    char oda_tipi[MAX_TIPI_UZUNLUK];
    int kapasite;
    double gecelik_ucret;
    char durum[MAX_DURUM_UZUNLUK];
} Oda;

typedef struct {
    int id;
    char ad_soyad[MAX_AD_UZUNLUK];
    char telefon[MAX_TELEFON_UZUNLUK];
    char kimlik_no[MAX_KIMLIK_UZUNLUK];
} Musteri;

typedef struct {
    int id;
    int musteri_id;
    int oda_id;
    char giris_tarihi[MAX_TARIH_UZUNLUK];
    char cikis_tarihi[MAX_TARIH_UZUNLUK];
    int gece_sayisi;
    int kisi_sayisi;
    double toplam_ucret;
    char durum[MAX_DURUM_UZUNLUK];
} Rezervasyon;

/* Metin ve tarih yardimcilari */
void metin_temizle(char *s);
int telefon_gecerli_mi(const char *tel);
int kimlik_gecerli_mi(const char *kimlik);
int tarih_ayristir(const char *tarih, int *yil, int *ay, int *gun);
int tarih_gecerli_mi(const char *tarih);
long tarih_gun_sayisina_cevir(int yil, int ay, int gun);
int iki_tarih_arasi_gece(const char *giris, const char *cikis);
int tarih_araligi_cakisiyor_mu(const char *g1, const char *c1, const char *g2, const char *c2);

/* Dosya satirina cevirme (serialization) ve satirdan okuma (deserialization) */
int oda_satira_yaz(const Oda *o, char *buf, size_t buf_size);
int oda_satirdan_oku(const char *satir, Oda *o);

int musteri_satira_yaz(const Musteri *m, char *buf, size_t buf_size);
int musteri_satirdan_oku(const char *satir, Musteri *m);

int rez_satira_yaz(const Rezervasyon *r, char *buf, size_t buf_size);
int rez_satirdan_oku(const char *satir, Rezervasyon *r);

#endif /* MODELS_H */
