#include "hotel_service.h"
#include "file_manager.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *servis_sonuc_mesaji(ServisSonuc kod) {
    switch (kod) {
        case SONUC_BASARILI:          return "Islem basariyla tamamlandi.";
        case SONUC_DOSYA_HATASI:      return "Dosya okuma/yazma hatasi olustu.";
        case SONUC_GECERSIZ_GIRIS:    return "Girilen bilgiler eksik veya gecersiz.";
        case SONUC_ODA_NO_MEVCUT:     return "Bu oda numarasi sistemde zaten kayitli.";
        case SONUC_ODA_BULUNAMADI:    return "Belirtilen ID ile oda bulunamadi.";
        case SONUC_MUSTERI_BULUNAMADI:return "Belirtilen ID ile musteri bulunamadi.";
        case SONUC_REZ_BULUNAMADI:    return "Belirtilen ID ile rezervasyon bulunamadi.";
        case SONUC_ODA_BAKIMDA:       return "Secilen oda bakimda oldugu icin rezervasyon yapilamaz.";
        case SONUC_KAPASITE_YETERSIZ: return "Kisi sayisi odanin kapasitesini asiyor.";
        case SONUC_TARIH_GECERSIZ:    return "Tarih formati gecersiz (YYYY-AA-GG) veya cikis giristen sonra degil.";
        case SONUC_TARIH_CAKISMA:     return "Secilen oda bu tarih araliginda baska bir rezervasyonla cakisiyor.";
        case SONUC_DURUM_UYGUN_DEGIL: return "Rezervasyonun mevcut durumu bu islem icin uygun degil.";
        case SONUC_BELLEK_HATASI:     return "Bellek ayirma sirasinda hata olustu.";
        default:                      return "Bilinmeyen hata.";
    }
}

int servis_baslat(void) {
    return fm_dosyalari_hazirla();
}

ServisSonuc servis_oda_ekle(int oda_no, const char *oda_tipi, int kapasite, double gecelik_ucret, int *olusan_id) {
    if (oda_no <= 0 || !oda_tipi || kapasite <= 0 || gecelik_ucret <= 0.0) {
        return SONUC_GECERSIZ_GIRIS;
    }

    char temiz_tip[MAX_TIPI_UZUNLUK];
    snprintf(temiz_tip, sizeof(temiz_tip), "%s", oda_tipi);
    metin_temizle(temiz_tip);
    if (temiz_tip[0] == '\0') {
        return SONUC_GECERSIZ_GIRIS;
    }

    int adet = 0;
    Oda *odalar = fm_odalari_yukle(&adet);
    if (!odalar) {
        return SONUC_DOSYA_HATASI;
    }
    for (int i = 0; i < adet; i++) {
        if (odalar[i].oda_no == oda_no) {
            free(odalar);
            return SONUC_ODA_NO_MEVCUT;
        }
    }
    free(odalar);

    Oda yeni;
    memset(&yeni, 0, sizeof(yeni));
    yeni.id = fm_sonraki_oda_id();
    yeni.oda_no = oda_no;
    snprintf(yeni.oda_tipi, sizeof(yeni.oda_tipi), "%s", temiz_tip);
    yeni.kapasite = kapasite;
    yeni.gecelik_ucret = gecelik_ucret;
    snprintf(yeni.durum, sizeof(yeni.durum), "%s", ODA_MUSAIT);

    if (!fm_oda_ekle(&yeni)) {
        return SONUC_DOSYA_HATASI;
    }
    if (olusan_id) {
        *olusan_id = yeni.id;
    }
    return SONUC_BASARILI;
}

Oda *servis_odalari_getir(int *adet) {
    return fm_odalari_yukle(adet);
}

int servis_oda_bul(int oda_id, Oda *hedef) {
    int adet = 0;
    Oda *odalar = fm_odalari_yukle(&adet);
    if (!odalar) {
        return 0;
    }
    int bulundu = 0;
    for (int i = 0; i < adet; i++) {
        if (odalar[i].id == oda_id) {
            if (hedef) *hedef = odalar[i];
            bulundu = 1;
            break;
        }
    }
    free(odalar);
    return bulundu;
}

ServisSonuc servis_oda_durum_guncelle(int oda_id, const char *yeni_durum) {
    if (!yeni_durum) {
        return SONUC_GECERSIZ_GIRIS;
    }
    if (strcmp(yeni_durum, ODA_MUSAIT) != 0 &&
        strcmp(yeni_durum, ODA_DOLU) != 0 &&
        strcmp(yeni_durum, ODA_BAKIM) != 0) {
        return SONUC_GECERSIZ_GIRIS;
    }

    int adet = 0;
    Oda *odalar = fm_odalari_yukle(&adet);
    if (!odalar) {
        return SONUC_DOSYA_HATASI;
    }

    int bulundu = 0;
    for (int i = 0; i < adet; i++) {
        if (odalar[i].id == oda_id) {
            snprintf(odalar[i].durum, sizeof(odalar[i].durum), "%s", yeni_durum);
            bulundu = 1;
            break;
        }
    }

    ServisSonuc sonuc = SONUC_ODA_BULUNAMADI;
    if (bulundu) {
        sonuc = fm_odalari_kaydet(odalar, adet) ? SONUC_BASARILI : SONUC_DOSYA_HATASI;
    }
    free(odalar);
    return sonuc;
}

ServisSonuc servis_musteri_ekle(const char *ad_soyad, const char *telefon, const char *kimlik_no, int *olusan_id) {
    if (!ad_soyad || !telefon || !kimlik_no) {
        return SONUC_GECERSIZ_GIRIS;
    }

    char temiz_ad[MAX_AD_UZUNLUK];
    char temiz_tel[MAX_TELEFON_UZUNLUK];
    char temiz_kimlik[MAX_KIMLIK_UZUNLUK];

    snprintf(temiz_ad, sizeof(temiz_ad), "%s", ad_soyad);
    snprintf(temiz_tel, sizeof(temiz_tel), "%s", telefon);
    snprintf(temiz_kimlik, sizeof(temiz_kimlik), "%s", kimlik_no);

    metin_temizle(temiz_ad);
    metin_temizle(temiz_tel);
    metin_temizle(temiz_kimlik);

    if (strlen(temiz_ad) < 3 || !telefon_gecerli_mi(temiz_tel) || !kimlik_gecerli_mi(temiz_kimlik)) {
        return SONUC_GECERSIZ_GIRIS;
    }

    Musteri yeni;
    memset(&yeni, 0, sizeof(yeni));
    yeni.id = fm_sonraki_musteri_id();
    snprintf(yeni.ad_soyad, sizeof(yeni.ad_soyad), "%s", temiz_ad);
    snprintf(yeni.telefon, sizeof(yeni.telefon), "%s", temiz_tel);
    snprintf(yeni.kimlik_no, sizeof(yeni.kimlik_no), "%s", temiz_kimlik);

    if (!fm_musteri_ekle(&yeni)) {
        return SONUC_DOSYA_HATASI;
    }
    if (olusan_id) {
        *olusan_id = yeni.id;
    }
    return SONUC_BASARILI;
}

Musteri *servis_musterileri_getir(int *adet) {
    return fm_musterileri_yukle(adet);
}

int servis_musteri_bul(int musteri_id, Musteri *hedef) {
    int adet = 0;
    Musteri *liste = fm_musterileri_yukle(&adet);
    if (!liste) {
        return 0;
    }
    int bulundu = 0;
    for (int i = 0; i < adet; i++) {
        if (liste[i].id == musteri_id) {
            if (hedef) *hedef = liste[i];
            bulundu = 1;
            break;
        }
    }
    free(liste);
    return bulundu;
}

int servis_oda_tarihte_musait_mi(int oda_id, const char *giris, const char *cikis, int haric_rez_id) {
    int adet = 0;
    Rezervasyon *liste = fm_rezervasyonlari_yukle(&adet);
    if (!liste) {
        return 0;
    }

    int musait = 1;
    for (int i = 0; i < adet; i++) {
        if (liste[i].id == haric_rez_id) continue;
        if (liste[i].oda_id != oda_id) continue;
        if (strcmp(liste[i].durum, REZ_AKTIF) != 0 &&
            strcmp(liste[i].durum, REZ_GIRIS) != 0) {
            continue;
        }
        if (tarih_araligi_cakisiyor_mu(giris, cikis, liste[i].giris_tarihi, liste[i].cikis_tarihi)) {
            musait = 0;
            break;
        }
    }

    free(liste);
    return musait;
}

ServisSonuc servis_ucret_hesapla(int oda_id, const char *giris, const char *cikis, int *gece, double *toplam) {
    int g = iki_tarih_arasi_gece(giris, cikis);
    if (g <= 0) {
        return SONUC_TARIH_GECERSIZ;
    }
    Oda o;
    if (!servis_oda_bul(oda_id, &o)) {
        return SONUC_ODA_BULUNAMADI;
    }
    if (gece) *gece = g;
    if (toplam) *toplam = (double)g * o.gecelik_ucret;
    return SONUC_BASARILI;
}

ServisSonuc servis_rezervasyon_yap(int musteri_id, int oda_id,
                                   const char *giris, const char *cikis,
                                   int kisi_sayisi, Rezervasyon *olusan) {
    if (!giris || !cikis || kisi_sayisi <= 0) {
        return SONUC_GECERSIZ_GIRIS;
    }

    int gece = iki_tarih_arasi_gece(giris, cikis);
    if (gece <= 0) {
        return SONUC_TARIH_GECERSIZ;
    }

    Musteri m;
    if (!servis_musteri_bul(musteri_id, &m)) {
        return SONUC_MUSTERI_BULUNAMADI;
    }

    Oda o;
    if (!servis_oda_bul(oda_id, &o)) {
        return SONUC_ODA_BULUNAMADI;
    }

    if (strcmp(o.durum, ODA_BAKIM) == 0) {
        return SONUC_ODA_BAKIMDA;
    }
    if (kisi_sayisi > o.kapasite) {
        return SONUC_KAPASITE_YETERSIZ;
    }
    if (!servis_oda_tarihte_musait_mi(oda_id, giris, cikis, -1)) {
        return SONUC_TARIH_CAKISMA;
    }

    Rezervasyon r;
    memset(&r, 0, sizeof(r));
    r.id = fm_sonraki_rezervasyon_id();
    r.musteri_id = musteri_id;
    r.oda_id = oda_id;
    snprintf(r.giris_tarihi, sizeof(r.giris_tarihi), "%s", giris);
    snprintf(r.cikis_tarihi, sizeof(r.cikis_tarihi), "%s", cikis);
    r.gece_sayisi = gece;
    r.kisi_sayisi = kisi_sayisi;
    r.toplam_ucret = (double)gece * o.gecelik_ucret;
    snprintf(r.durum, sizeof(r.durum), "%s", REZ_AKTIF);

    if (!fm_rezervasyon_ekle(&r)) {
        return SONUC_DOSYA_HATASI;
    }
    if (olusan) {
        *olusan = r;
    }
    return SONUC_BASARILI;
}

Rezervasyon *servis_rezervasyonlari_getir(int *adet, int sadece_aktif_ve_giris) {
    int toplam = 0;
    Rezervasyon *tum = fm_rezervasyonlari_yukle(&toplam);
    if (!tum) {
        if (adet) *adet = 0;
        return NULL;
    }
    if (!sadece_aktif_ve_giris) {
        if (adet) *adet = toplam;
        return tum;
    }

    Rezervasyon *filtreli = (Rezervasyon *)malloc((size_t)(toplam > 0 ? toplam : 1) * sizeof(Rezervasyon));
    if (!filtreli) {
        free(tum);
        if (adet) *adet = 0;
        return NULL;
    }
    int k = 0;
    for (int i = 0; i < toplam; i++) {
        if (strcmp(tum[i].durum, REZ_AKTIF) == 0 ||
            strcmp(tum[i].durum, REZ_GIRIS) == 0) {
            filtreli[k++] = tum[i];
        }
    }
    free(tum);
    if (adet) *adet = k;
    return filtreli;
}

int servis_rezervasyon_bul(int rez_id, Rezervasyon *hedef) {
    int adet = 0;
    Rezervasyon *liste = fm_rezervasyonlari_yukle(&adet);
    if (!liste) {
        return 0;
    }
    int bulundu = 0;
    for (int i = 0; i < adet; i++) {
        if (liste[i].id == rez_id) {
            if (hedef) *hedef = liste[i];
            bulundu = 1;
            break;
        }
    }
    free(liste);
    return bulundu;
}

ServisSonuc servis_check_in(int rez_id) {
    int adet = 0;
    Rezervasyon *liste = fm_rezervasyonlari_yukle(&adet);
    if (!liste) {
        return SONUC_DOSYA_HATASI;
    }

    int idx = -1;
    for (int i = 0; i < adet; i++) {
        if (liste[i].id == rez_id) {
            idx = i;
            break;
        }
    }
    if (idx < 0) {
        free(liste);
        return SONUC_REZ_BULUNAMADI;
    }
    if (strcmp(liste[idx].durum, REZ_AKTIF) != 0) {
        free(liste);
        return SONUC_DURUM_UYGUN_DEGIL;
    }

    Oda o;
    if (!servis_oda_bul(liste[idx].oda_id, &o)) {
        free(liste);
        return SONUC_ODA_BULUNAMADI;
    }
    if (strcmp(o.durum, ODA_BAKIM) == 0) {
        free(liste);
        return SONUC_ODA_BAKIMDA;
    }

    snprintf(liste[idx].durum, sizeof(liste[idx].durum), "%s", REZ_GIRIS);
    int oda_id = liste[idx].oda_id;

    if (!fm_rezervasyonlari_kaydet(liste, adet)) {
        free(liste);
        return SONUC_DOSYA_HATASI;
    }
    free(liste);

    ServisSonuc oda_sonuc = servis_oda_durum_guncelle(oda_id, ODA_DOLU);
    return oda_sonuc;
}

ServisSonuc servis_check_out(int rez_id) {
    int adet = 0;
    Rezervasyon *liste = fm_rezervasyonlari_yukle(&adet);
    if (!liste) {
        return SONUC_DOSYA_HATASI;
    }

    int idx = -1;
    for (int i = 0; i < adet; i++) {
        if (liste[i].id == rez_id) {
            idx = i;
            break;
        }
    }
    if (idx < 0) {
        free(liste);
        return SONUC_REZ_BULUNAMADI;
    }
    if (strcmp(liste[idx].durum, REZ_GIRIS) != 0) {
        free(liste);
        return SONUC_DURUM_UYGUN_DEGIL;
    }

    snprintf(liste[idx].durum, sizeof(liste[idx].durum), "%s", REZ_CIKIS);
    int oda_id = liste[idx].oda_id;

    if (!fm_rezervasyonlari_kaydet(liste, adet)) {
        free(liste);
        return SONUC_DOSYA_HATASI;
    }
    free(liste);

    return servis_oda_durum_guncelle(oda_id, ODA_MUSAIT);
}

ServisSonuc servis_rezervasyon_iptal(int rez_id) {
    int adet = 0;
    Rezervasyon *liste = fm_rezervasyonlari_yukle(&adet);
    if (!liste) {
        return SONUC_DOSYA_HATASI;
    }

    int idx = -1;
    for (int i = 0; i < adet; i++) {
        if (liste[i].id == rez_id) {
            idx = i;
            break;
        }
    }
    if (idx < 0) {
        free(liste);
        return SONUC_REZ_BULUNAMADI;
    }
    if (strcmp(liste[idx].durum, REZ_AKTIF) != 0) {
        free(liste);
        return SONUC_DURUM_UYGUN_DEGIL;
    }

    snprintf(liste[idx].durum, sizeof(liste[idx].durum), "%s", REZ_IPTAL);
    int ok = fm_rezervasyonlari_kaydet(liste, adet);
    free(liste);
    return ok ? SONUC_BASARILI : SONUC_DOSYA_HATASI;
}
