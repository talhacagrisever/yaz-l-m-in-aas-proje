#include "menu.h"
#include "hotel_service.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void metin_oku(const char *mesaj, char *buf, size_t boyut) {
    printf("%s", mesaj);
    fflush(stdout);
    if (!fgets(buf, (int)boyut, stdin)) {
        buf[0] = '\0';
        return;
    }
    /* Satir tampona sigmadiysa kalan karakterleri temizle */
    if (strchr(buf, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
    metin_temizle(buf);
}

static int tam_sayi_oku(const char *mesaj, int *hedef) {
    char buf[64];
    metin_oku(mesaj, buf, sizeof(buf));
    if (buf[0] == '\0') return 0;
    char *end = NULL;
    long val = strtol(buf, &end, 10);
    if (end == buf || *end != '\0') return 0;
    *hedef = (int)val;
    return 1;
}

static int ondalik_oku(const char *mesaj, double *hedef) {
    char buf[64];
    metin_oku(mesaj, buf, sizeof(buf));
    if (buf[0] == '\0') return 0;
    char *end = NULL;
    double val = strtod(buf, &end);
    if (end == buf || *end != '\0') return 0;
    *hedef = val;
    return 1;
}

static void devam_bekle(void) {
    char tmp[16];
    metin_oku("\nAna menuye donmek icin Enter'a basin...", tmp, sizeof(tmp));
}

static void odalari_yazdir(const Oda *odalar, int adet) {
    printf("\n--------------------------------------------------------------------\n");
    printf("%-4s | %-6s | %-16s | %-8s | %-12s | %-8s\n",
           "ID", "ODA NO", "ODA TIPI", "KAPASITE", "GECELIK (TL)", "DURUM");
    printf("--------------------------------------------------------------------\n");
    if (adet == 0) {
        printf("Kayitli oda bulunmamaktadir.\n");
    } else {
        for (int i = 0; i < adet; i++) {
            printf("%-4d | %-6d | %-16s | %-8d | %-12.2f | %-8s\n",
                   odalar[i].id, odalar[i].oda_no, odalar[i].oda_tipi,
                   odalar[i].kapasite, odalar[i].gecelik_ucret, odalar[i].durum);
        }
    }
    printf("--------------------------------------------------------------------\n");
    printf("Toplam Oda: %d\n", adet);
}

static void musterileri_yazdir(const Musteri *liste, int adet) {
    printf("\n----------------------------------------------------------------\n");
    printf("%-4s | %-24s | %-15s | %-12s\n", "ID", "AD SOYAD", "TELEFON", "KIMLIK NO");
    printf("----------------------------------------------------------------\n");
    if (adet == 0) {
        printf("Kayitli musteri bulunmamaktadir.\n");
    } else {
        for (int i = 0; i < adet; i++) {
            printf("%-4d | %-24s | %-15s | %-12s\n",
                   liste[i].id, liste[i].ad_soyad, liste[i].telefon, liste[i].kimlik_no);
        }
    }
    printf("----------------------------------------------------------------\n");
    printf("Toplam Musteri: %d\n", adet);
}

static const char *musteri_adi_bul(const Musteri *liste, int adet, int musteri_id) {
    for (int i = 0; i < adet; i++) {
        if (liste[i].id == musteri_id) return liste[i].ad_soyad;
    }
    return "Bilinmiyor";
}

static int oda_no_bul(const Oda *liste, int adet, int oda_id) {
    for (int i = 0; i < adet; i++) {
        if (liste[i].id == oda_id) return liste[i].oda_no;
    }
    return -1;
}

static void rezervasyonlari_yazdir(const Rezervasyon *rezler, int rez_adet) {
    int m_adet = 0, o_adet = 0;
    Musteri *musteriler = servis_musterileri_getir(&m_adet);
    Oda *odalar = servis_odalari_getir(&o_adet);

    printf("\n---------------------------------------------------------------------------------------------\n");
    printf("%-4s | %-18s | %-6s | %-10s | %-10s | %-4s | %-4s | %-10s | %-7s\n",
           "ID", "MUSTERI", "ODA", "GIRIS", "CIKIS", "GECE", "KISI", "UCRET (TL)", "DURUM");
    printf("---------------------------------------------------------------------------------------------\n");
    if (rez_adet == 0) {
        printf("Gosterilecek rezervasyon bulunmamaktadir.\n");
    } else {
        for (int i = 0; i < rez_adet; i++) {
            const char *m_ad = musteriler ? musteri_adi_bul(musteriler, m_adet, rezler[i].musteri_id) : "?";
            int o_no = odalar ? oda_no_bul(odalar, o_adet, rezler[i].oda_id) : -1;
            printf("%-4d | %-18.18s | %-6d | %-10s | %-10s | %-4d | %-4d | %-10.2f | %-7s\n",
                   rezler[i].id, m_ad, o_no,
                   rezler[i].giris_tarihi, rezler[i].cikis_tarihi,
                   rezler[i].gece_sayisi, rezler[i].kisi_sayisi,
                   rezler[i].toplam_ucret, rezler[i].durum);
        }
    }
    printf("---------------------------------------------------------------------------------------------\n");
    printf("Toplam Kayit: %d\n", rez_adet);

    free(musteriler);
    free(odalar);
}

static void ekran_oda_ekle(void) {
    printf("\n--- YENI ODA EKLE ---\n");
    int oda_no = 0, kapasite = 0;
    double ucret = 0.0;
    char tip[MAX_TIPI_UZUNLUK];

    if (!tam_sayi_oku("Oda Numarasi (orn. 104): ", &oda_no) || oda_no <= 0) {
        printf("[HATA] Gecerli bir pozitif oda numarasi giriniz.\n");
        return;
    }
    metin_oku("Oda Tipi (Tek/Cift/Aile/Suit): ", tip, sizeof(tip));
    if (tip[0] == '\0') {
        printf("[HATA] Oda tipi bos birakilamaz.\n");
        return;
    }
    if (!tam_sayi_oku("Kapasite (kisi sayisi): ", &kapasite) || kapasite <= 0) {
        printf("[HATA] Kapasite en az 1 olmalidir.\n");
        return;
    }
    if (!ondalik_oku("Gecelik Ucret (TL): ", &ucret) || ucret <= 0.0) {
        printf("[HATA] Gecelik ucret sifirdan buyuk olmalidir.\n");
        return;
    }

    int yeni_id = 0;
    ServisSonuc s = servis_oda_ekle(oda_no, tip, kapasite, ucret, &yeni_id);
    if (s == SONUC_BASARILI) {
        printf("[OK] Oda basariyla eklendi. (ID: %d, Oda No: %d)\n", yeni_id, oda_no);
    } else {
        printf("[HATA] %s\n", servis_sonuc_mesaji(s));
    }
}

static void ekran_odalari_listele(void) {
    int adet = 0;
    Oda *odalar = servis_odalari_getir(&adet);
    if (!odalar) {
        printf("[HATA] Oda dosyasi okunamadi.\n");
        return;
    }
    odalari_yazdir(odalar, adet);
    free(odalar);
}

static void ekran_musteri_ekle(void) {
    printf("\n--- YENI MUSTERI EKLE ---\n");
    char ad[MAX_AD_UZUNLUK];
    char tel[MAX_TELEFON_UZUNLUK];
    char kimlik[MAX_KIMLIK_UZUNLUK];

    metin_oku("Ad Soyad: ", ad, sizeof(ad));
    metin_oku("Telefon (orn. 05321112233): ", tel, sizeof(tel));
    metin_oku("TC / Pasaport No: ", kimlik, sizeof(kimlik));

    int yeni_id = 0;
    ServisSonuc s = servis_musteri_ekle(ad, tel, kimlik, &yeni_id);
    if (s == SONUC_BASARILI) {
        printf("[OK] Musteri kaydedildi. (ID: %d)\n", yeni_id);
    } else {
        printf("[HATA] %s\n", servis_sonuc_mesaji(s));
    }
}

static void ekran_musterileri_listele(void) {
    int adet = 0;
    Musteri *liste = servis_musterileri_getir(&adet);
    if (!liste) {
        printf("[HATA] Musteri dosyasi okunamadi.\n");
        return;
    }
    musterileri_yazdir(liste, adet);
    free(liste);
}

static void ekran_rezervasyon_yap(void) {
    printf("\n--- YENI REZERVASYON OLUSTUR ---\n");

    int m_adet = 0;
    Musteri *musteriler = servis_musterileri_getir(&m_adet);
    if (!musteriler || m_adet == 0) {
        printf("[UYARI] Once en az bir musteri eklemelisiniz.\n");
        free(musteriler);
        return;
    }
    printf("\n[Adim 1/3] Musteri Secimi");
    musterileri_yazdir(musteriler, m_adet);
    free(musteriler);

    int musteri_id = 0;
    if (!tam_sayi_oku("Musteri ID (iptal icin 0): ", &musteri_id) || musteri_id == 0) {
        printf("Islem iptal edildi.\n");
        return;
    }
    Musteri secili_musteri;
    if (!servis_musteri_bul(musteri_id, &secili_musteri)) {
        printf("[HATA] %s\n", servis_sonuc_mesaji(SONUC_MUSTERI_BULUNAMADI));
        return;
    }

    int o_adet = 0;
    Oda *odalar = servis_odalari_getir(&o_adet);
    if (!odalar || o_adet == 0) {
        printf("[UYARI] Once en az bir oda eklemelisiniz.\n");
        free(odalar);
        return;
    }
    printf("\n[Adim 2/3] Oda Secimi");
    odalari_yazdir(odalar, o_adet);
    free(odalar);

    int oda_id = 0;
    if (!tam_sayi_oku("Oda ID (iptal icin 0): ", &oda_id) || oda_id == 0) {
        printf("Islem iptal edildi.\n");
        return;
    }
    Oda secili_oda;
    if (!servis_oda_bul(oda_id, &secili_oda)) {
        printf("[HATA] %s\n", servis_sonuc_mesaji(SONUC_ODA_BULUNAMADI));
        return;
    }

    printf("\n[Adim 3/3] Tarih, Kisi Sayisi ve Onay\n");
    char giris[MAX_TARIH_UZUNLUK];
    char cikis[MAX_TARIH_UZUNLUK];
    metin_oku("Giris Tarihi (YYYY-AA-GG): ", giris, sizeof(giris));
    metin_oku("Cikis Tarihi (YYYY-AA-GG): ", cikis, sizeof(cikis));

    int kisi_sayisi = 0;
    if (!tam_sayi_oku("Kisi Sayisi: ", &kisi_sayisi) || kisi_sayisi <= 0) {
        printf("[HATA] Gecerli bir kisi sayisi giriniz.\n");
        return;
    }

    int gece = 0;
    double toplam = 0.0;
    ServisSonuc fiyat_sonuc = servis_ucret_hesapla(oda_id, giris, cikis, &gece, &toplam);
    if (fiyat_sonuc != SONUC_BASARILI) {
        printf("[HATA] %s\n", servis_sonuc_mesaji(fiyat_sonuc));
        return;
    }

    printf("\n--- REZERVASYON OZETI ---\n");
    printf("Musteri      : %s\n", secili_musteri.ad_soyad);
    printf("Oda          : %d (%s, max %d kisi)\n", secili_oda.oda_no, secili_oda.oda_tipi, secili_oda.kapasite);
    printf("Tarih        : %s -> %s (%d gece)\n", giris, cikis, gece);
    printf("Kisi Sayisi  : %d\n", kisi_sayisi);
    printf("Toplam Ucret : %.2f TL\n", toplam);

    char onay[8];
    metin_oku("Onayliyor musunuz? (E/H): ", onay, sizeof(onay));
    if (onay[0] != 'E' && onay[0] != 'e') {
        printf("Rezervasyon iptal edildi.\n");
        return;
    }

    Rezervasyon olusan;
    ServisSonuc s = servis_rezervasyon_yap(musteri_id, oda_id, giris, cikis, kisi_sayisi, &olusan);
    if (s == SONUC_BASARILI) {
        printf("[OK] Rezervasyon olusturuldu! Kayit ID: %d | Durum: %s\n", olusan.id, olusan.durum);
    } else {
        printf("[HATA] %s\n", servis_sonuc_mesaji(s));
    }
}

static void ekran_rezervasyonlari_listele(void) {
    printf("\n--- REZERVASYON LISTESI ---\n");
    printf("1 - Tum Rezervasyonlar\n");
    printf("2 - Yalnizca Aktif ve Giris Yapilmis Olanlar\n");
    int secim = 1;
    if (!tam_sayi_oku("Secim (1/2): ", &secim)) {
        secim = 1;
    }
    int sadece_aktif = (secim == 2);
    int adet = 0;
    Rezervasyon *liste = servis_rezervasyonlari_getir(&adet, sadece_aktif);
    if (!liste) {
        printf("[HATA] Rezervasyon dosyasi okunamadi.\n");
        return;
    }
    rezervasyonlari_yazdir(liste, adet);
    free(liste);
}

static void ekran_checkin_checkout(void) {
    printf("\n--- CHECK-IN / CHECK-OUT ISLEMI ---\n");
    printf("1 - Check-in Yap (Musteri otele giris yapti)\n");
    printf("2 - Check-out Yap (Musteri otelden ayrildi)\n");
    int tur = 0;
    if (!tam_sayi_oku("Islem seciniz (1/2, iptal 0): ", &tur) || (tur != 1 && tur != 2)) {
        printf("Islem iptal edildi.\n");
        return;
    }

    int adet = 0;
    Rezervasyon *liste = servis_rezervasyonlari_getir(&adet, 1);
    if (!liste || adet == 0) {
        printf("[UYARI] Islem yapilabilecek aktif veya giris yapilmis kayit yok.\n");
        free(liste);
        return;
    }
    rezervasyonlari_yazdir(liste, adet);
    free(liste);

    int rez_id = 0;
    if (!tam_sayi_oku("Rezervasyon ID (iptal icin 0): ", &rez_id) || rez_id == 0) {
        printf("Islem iptal edildi.\n");
        return;
    }

    ServisSonuc s = (tur == 1) ? servis_check_in(rez_id) : servis_check_out(rez_id);
    if (s == SONUC_BASARILI) {
        printf("[OK] %s\n", (tur == 1) ? "Check-in tamamlandi. Oda DOLU olarak isaretlendi."
                                      : "Check-out tamamlandi. Oda tekrar MUSAIT.");
    } else {
        printf("[HATA] %s\n", servis_sonuc_mesaji(s));
    }
}

static void ekran_rezervasyon_iptal(void) {
    printf("\n--- REZERVASYON IPTAL ---\n");
    int adet = 0;
    Rezervasyon *liste = servis_rezervasyonlari_getir(&adet, 1);
    if (!liste || adet == 0) {
        printf("[UYARI] Iptal edilebilecek aktif rezervasyon yok.\n");
        free(liste);
        return;
    }
    rezervasyonlari_yazdir(liste, adet);
    free(liste);

    int rez_id = 0;
    if (!tam_sayi_oku("Iptal edilecek Rezervasyon ID (0 = vazgec): ", &rez_id) || rez_id == 0) {
        printf("Islem iptal edildi.\n");
        return;
    }

    ServisSonuc s = servis_rezervasyon_iptal(rez_id);
    if (s == SONUC_BASARILI) {
        printf("[OK] Rezervasyon iptal edildi (Durum: IPTAL).\n");
    } else {
        printf("[HATA] %s\n", servis_sonuc_mesaji(s));
    }
}

static void ana_menu_yazdir(void) {
    printf("\n######################################################\n");
    printf("#              OTEL REZERVASYON SISTEMI              #\n");
    printf("######################################################\n");
    printf("1 - Oda Ekle\n");
    printf("2 - Odalari Listele\n");
    printf("3 - Musteri Ekle\n");
    printf("4 - Musterileri Listele\n");
    printf("5 - Rezervasyon Yap\n");
    printf("6 - Rezervasyonlari Listele\n");
    printf("7 - Check-in / Check-out Yap\n");
    printf("8 - Rezervasyon Iptal Et\n");
    printf("0 - Sistemden Cikis\n");
}

void menu_calistir(void) {
    if (!servis_baslat()) {
        printf("[HATA] Veri dosyalari olusturulamadi. 'data/' klasorunu kontrol edin.\n");
        return;
    }

    int calisiyor = 1;
    while (calisiyor) {
        ana_menu_yazdir();
        int secim = -1;
        if (!tam_sayi_oku("Seciminiz: ", &secim)) {
            printf("[UYARI] Lutfen menudeki rakamlardan birini giriniz.\n");
            continue;
        }

        switch (secim) {
            case 1: ekran_oda_ekle(); break;
            case 2: ekran_odalari_listele(); break;
            case 3: ekran_musteri_ekle(); break;
            case 4: ekran_musterileri_listele(); break;
            case 5: ekran_rezervasyon_yap(); break;
            case 6: ekran_rezervasyonlari_listele(); break;
            case 7: ekran_checkin_checkout(); break;
            case 8: ekran_rezervasyon_iptal(); break;
            case 0:
                printf("\nTum veriler dosyada saklandi. Iyi gunler!\n");
                calisiyor = 0;
                break;
            default:
                printf("[UYARI] Gecersiz secim! 0 ile 8 arasinda bir deger girin.\n");
                break;
        }

        if (calisiyor) {
            devam_bekle();
        }
    }
}
