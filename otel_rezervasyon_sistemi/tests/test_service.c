#include "file_manager.h"
#include "hotel_service.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void gecici_dosyalari_temizle(const char *o, const char *m, const char *r) {
    remove(o);
    remove(m);
    remove(r);
}

int main(void) {
    const char *o_yol = "/tmp/test_odalar.txt";
    const char *m_yol = "/tmp/test_musteriler.txt";
    const char *r_yol = "/tmp/test_rezervasyonlar.txt";

    gecici_dosyalari_temizle(o_yol, m_yol, r_yol);
    fm_dosya_yollari_ayarla(o_yol, m_yol, r_yol);
    assert(servis_baslat() == 1);

    /* 1. Oda ekleme ve mukerrer oda no kontrolu */
    int oda1 = 0, oda2 = 0;
    assert(servis_oda_ekle(101, "Cift Kisilik", 2, 2000.0, &oda1) == SONUC_BASARILI);
    assert(servis_oda_ekle(101, "Tek Kisilik", 1, 1000.0, NULL) == SONUC_ODA_NO_MEVCUT);
    assert(servis_oda_ekle(102, "Suit", 3, 4000.0, &oda2) == SONUC_BASARILI);
    assert(servis_oda_durum_guncelle(oda2, ODA_BAKIM) == SONUC_BASARILI);

    /* 2. Musteri ekleme ve dogrulama */
    int m1 = 0, m2 = 0;
    assert(servis_musteri_ekle("Ali Veli", "abc", "12345678901", NULL) == SONUC_GECERSIZ_GIRIS);
    assert(servis_musteri_ekle("Ali Veli", "05321112233", "12345678901", &m1) == SONUC_BASARILI);
    assert(servis_musteri_ekle("Ayse|Demir", "05432223344", "A1234567", &m2) == SONUC_BASARILI);

    Musteri kontrol;
    assert(servis_musteri_bul(m2, &kontrol) == 1);
    assert(strchr(kontrol.ad_soyad, '|') == NULL);

    /* 3. Tarih ve artik yil testi */
    assert(iki_tarih_arasi_gece("2028-02-28", "2028-03-01") == 2); /* artik yil */
    assert(iki_tarih_arasi_gece("2027-02-28", "2027-03-01") == 1); /* normal yil */
    assert(tarih_gecerli_mi("2027-02-29") == 0);
    assert(iki_tarih_arasi_gece("2026-12-28", "2026-12-28") == -1);

    /* 4. Rezervasyon, kapasite, bakim ve tarih cakismasi testleri */
    Rezervasyon r1, r2, r3;
    assert(servis_rezervasyon_yap(m1, oda2, "2026-12-28", "2026-12-30", 2, NULL) == SONUC_ODA_BAKIMDA);
    assert(servis_rezervasyon_yap(m1, oda1, "2026-12-28", "2026-12-30", 4, NULL) == SONUC_KAPASITE_YETERSIZ);
    assert(servis_rezervasyon_yap(m1, oda1, "2026-12-28", "2026-12-31", 2, &r1) == SONUC_BASARILI);
    assert(r1.gece_sayisi == 3);
    assert(fabs(r1.toplam_ucret - 6000.0) < 0.01);

    /* Ayni tarihte cakisma reddedilmeli */
    assert(servis_rezervasyon_yap(m2, oda1, "2026-12-30", "2027-01-02", 1, NULL) == SONUC_TARIH_CAKISMA);

    /* Ardisik rezervasyon (cikis gunu = yeni giris gunu) kabul edilmeli */
    assert(servis_rezervasyon_yap(m2, oda1, "2026-12-31", "2027-01-02", 1, &r2) == SONUC_BASARILI);

    /* 5. Check-in / Check-out ve oda durumu gecisleri */
    assert(servis_check_out(r1.id) == SONUC_DURUM_UYGUN_DEGIL); /* once check-in lazim */
    assert(servis_check_in(r1.id) == SONUC_BASARILI);
    Oda o_check;
    assert(servis_oda_bul(oda1, &o_check) == 1 && strcmp(o_check.durum, ODA_DOLU) == 0);
    assert(servis_rezervasyon_iptal(r1.id) == SONUC_DURUM_UYGUN_DEGIL); /* giris yapmis iptal edilemez */
    assert(servis_check_out(r1.id) == SONUC_BASARILI);
    assert(servis_oda_bul(oda1, &o_check) == 1 && strcmp(o_check.durum, ODA_MUSAIT) == 0);

    /* 6. Iptal edilen rezervasyon tarih araligini tekrar serbest birakmali */
    assert(servis_rezervasyon_iptal(r2.id) == SONUC_BASARILI);
    assert(servis_rezervasyon_iptal(r2.id) == SONUC_DURUM_UYGUN_DEGIL);
    assert(servis_rezervasyon_yap(m1, oda1, "2026-12-31", "2027-01-02", 2, &r3) == SONUC_BASARILI);

    gecici_dosyalari_temizle(o_yol, m_yol, r_yol);
    printf("[BASARILI] Tum servis ve is kurali testleri gecti.\n");
    return 0;
}
