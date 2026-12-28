#ifndef HOTEL_SERVICE_H
#define HOTEL_SERVICE_H

#include "models.h"

/* Is mantigi katmaninin donus kodlari */
typedef enum {
    SONUC_BASARILI = 0,
    SONUC_DOSYA_HATASI,
    SONUC_GECERSIZ_GIRIS,
    SONUC_ODA_NO_MEVCUT,
    SONUC_ODA_BULUNAMADI,
    SONUC_MUSTERI_BULUNAMADI,
    SONUC_REZ_BULUNAMADI,
    SONUC_ODA_BAKIMDA,
    SONUC_KAPASITE_YETERSIZ,
    SONUC_TARIH_GECERSIZ,
    SONUC_TARIH_CAKISMA,
    SONUC_DURUM_UYGUN_DEGIL,
    SONUC_BELLEK_HATASI
} ServisSonuc;

const char *servis_sonuc_mesaji(ServisSonuc kod);
int servis_baslat(void);

/* Oda islemleri */
ServisSonuc servis_oda_ekle(int oda_no, const char *oda_tipi, int kapasite, double gecelik_ucret, int *olusan_id);
Oda *servis_odalari_getir(int *adet);
int servis_oda_bul(int oda_id, Oda *hedef);
ServisSonuc servis_oda_durum_guncelle(int oda_id, const char *yeni_durum);

/* Musteri islemleri */
ServisSonuc servis_musteri_ekle(const char *ad_soyad, const char *telefon, const char *kimlik_no, int *olusan_id);
Musteri *servis_musterileri_getir(int *adet);
int servis_musteri_bul(int musteri_id, Musteri *hedef);

/* Rezervasyon islemleri */
int servis_oda_tarihte_musait_mi(int oda_id, const char *giris, const char *cikis, int haric_rez_id);
ServisSonuc servis_ucret_hesapla(int oda_id, const char *giris, const char *cikis, int *gece, double *toplam);
ServisSonuc servis_rezervasyon_yap(int musteri_id, int oda_id,
                                   const char *giris, const char *cikis,
                                   int kisi_sayisi, Rezervasyon *olusan);
Rezervasyon *servis_rezervasyonlari_getir(int *adet, int sadece_aktif_ve_giris);
int servis_rezervasyon_bul(int rez_id, Rezervasyon *hedef);

/* Check-in, Check-out ve Iptal */
ServisSonuc servis_check_in(int rez_id);
ServisSonuc servis_check_out(int rez_id);
ServisSonuc servis_rezervasyon_iptal(int rez_id);

#endif /* HOTEL_SERVICE_H */
