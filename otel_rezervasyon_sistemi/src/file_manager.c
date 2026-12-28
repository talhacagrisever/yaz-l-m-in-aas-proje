#include "file_manager.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_YOL_UZUNLUK 256
#define MAX_SATIR_UZUNLUK 512

/* Modul ici tek dosya yonetim durumu (Singleton benzeri tasarim) */
static char g_oda_dosya[MAX_YOL_UZUNLUK] = DEFAULT_ODA_DOSYA;
static char g_musteri_dosya[MAX_YOL_UZUNLUK] = DEFAULT_MUSTERI_DOSYA;
static char g_rez_dosya[MAX_YOL_UZUNLUK] = DEFAULT_REZ_DOSYA;

static void guvenli_kopyala(char *hedef, size_t boyut, const char *kaynak) {
    if (!hedef || boyut == 0 || !kaynak) {
        return;
    }
    snprintf(hedef, boyut, "%s", kaynak);
}

void fm_dosya_yollari_ayarla(const char *oda_yol, const char *musteri_yol, const char *rez_yol) {
    if (oda_yol && oda_yol[0] != '\0') {
        guvenli_kopyala(g_oda_dosya, sizeof(g_oda_dosya), oda_yol);
    }
    if (musteri_yol && musteri_yol[0] != '\0') {
        guvenli_kopyala(g_musteri_dosya, sizeof(g_musteri_dosya), musteri_yol);
    }
    if (rez_yol && rez_yol[0] != '\0') {
        guvenli_kopyala(g_rez_dosya, sizeof(g_rez_dosya), rez_yol);
    }
}

static int dosya_yoksa_olustur(const char *yol) {
    FILE *fp = fopen(yol, "r");
    if (fp) {
        fclose(fp);
        return 1;
    }
    fp = fopen(yol, "w");
    if (!fp) {
        return 0;
    }
    fclose(fp);
    return 1;
}

int fm_dosyalari_hazirla(void) {
    return dosya_yoksa_olustur(g_oda_dosya) &&
           dosya_yoksa_olustur(g_musteri_dosya) &&
           dosya_yoksa_olustur(g_rez_dosya);
}

static int bos_satir_mi(const char *satir) {
    for (size_t i = 0; satir[i] != '\0'; i++) {
        if (satir[i] != ' ' && satir[i] != '\t' &&
            satir[i] != '\n' && satir[i] != '\r') {
            return 0;
        }
    }
    return 1;
}

static int satir_sona_ekle(const char *yol, const char *satir) {
    FILE *fp = fopen(yol, "a");
    if (!fp) {
        return 0;
    }
    int ok = (fprintf(fp, "%s\n", satir) > 0);
    if (fclose(fp) != 0) {
        ok = 0;
    }
    return ok;
}

static int atomik_dosya_degistir(const char *hedef_yol, const char *gecici_yol) {
    remove(hedef_yol);
    return (rename(gecici_yol, hedef_yol) == 0);
}

Oda *fm_odalari_yukle(int *adet) {
    if (adet) *adet = 0;
    FILE *fp = fopen(g_oda_dosya, "r");
    if (!fp) {
        return NULL;
    }

    int kapasite = 16;
    int sayi = 0;
    Oda *dizi = (Oda *)malloc((size_t)kapasite * sizeof(Oda));
    if (!dizi) {
        fclose(fp);
        return NULL;
    }

    char satir[MAX_SATIR_UZUNLUK];
    while (fgets(satir, sizeof(satir), fp)) {
        if (bos_satir_mi(satir)) continue;
        Oda o;
        if (!oda_satirdan_oku(satir, &o)) continue;
        if (sayi == kapasite) {
            kapasite *= 2;
            Oda *yeni = (Oda *)realloc(dizi, (size_t)kapasite * sizeof(Oda));
            if (!yeni) {
                free(dizi);
                fclose(fp);
                return NULL;
            }
            dizi = yeni;
        }
        dizi[sayi++] = o;
    }

    fclose(fp);
    if (adet) *adet = sayi;
    return dizi;
}

Musteri *fm_musterileri_yukle(int *adet) {
    if (adet) *adet = 0;
    FILE *fp = fopen(g_musteri_dosya, "r");
    if (!fp) {
        return NULL;
    }

    int kapasite = 16;
    int sayi = 0;
    Musteri *dizi = (Musteri *)malloc((size_t)kapasite * sizeof(Musteri));
    if (!dizi) {
        fclose(fp);
        return NULL;
    }

    char satir[MAX_SATIR_UZUNLUK];
    while (fgets(satir, sizeof(satir), fp)) {
        if (bos_satir_mi(satir)) continue;
        Musteri m;
        if (!musteri_satirdan_oku(satir, &m)) continue;
        if (sayi == kapasite) {
            kapasite *= 2;
            Musteri *yeni = (Musteri *)realloc(dizi, (size_t)kapasite * sizeof(Musteri));
            if (!yeni) {
                free(dizi);
                fclose(fp);
                return NULL;
            }
            dizi = yeni;
        }
        dizi[sayi++] = m;
    }

    fclose(fp);
    if (adet) *adet = sayi;
    return dizi;
}

Rezervasyon *fm_rezervasyonlari_yukle(int *adet) {
    if (adet) *adet = 0;
    FILE *fp = fopen(g_rez_dosya, "r");
    if (!fp) {
        return NULL;
    }

    int kapasite = 16;
    int sayi = 0;
    Rezervasyon *dizi = (Rezervasyon *)malloc((size_t)kapasite * sizeof(Rezervasyon));
    if (!dizi) {
        fclose(fp);
        return NULL;
    }

    char satir[MAX_SATIR_UZUNLUK];
    while (fgets(satir, sizeof(satir), fp)) {
        if (bos_satir_mi(satir)) continue;
        Rezervasyon r;
        if (!rez_satirdan_oku(satir, &r)) continue;
        if (sayi == kapasite) {
            kapasite *= 2;
            Rezervasyon *yeni = (Rezervasyon *)realloc(dizi, (size_t)kapasite * sizeof(Rezervasyon));
            if (!yeni) {
                free(dizi);
                fclose(fp);
                return NULL;
            }
            dizi = yeni;
        }
        dizi[sayi++] = r;
    }

    fclose(fp);
    if (adet) *adet = sayi;
    return dizi;
}

int fm_odalari_kaydet(const Oda *liste, int adet) {
    char tmp_yol[MAX_YOL_UZUNLUK + 8];
    snprintf(tmp_yol, sizeof(tmp_yol), "%s.tmp", g_oda_dosya);

    FILE *fp = fopen(tmp_yol, "w");
    if (!fp) return 0;

    char satir[MAX_SATIR_UZUNLUK];
    int ok = 1;
    for (int i = 0; i < adet; i++) {
        if (!oda_satira_yaz(&liste[i], satir, sizeof(satir)) ||
            fprintf(fp, "%s\n", satir) < 0) {
            ok = 0;
            break;
        }
    }

    if (fclose(fp) != 0) ok = 0;
    if (!ok) {
        remove(tmp_yol);
        return 0;
    }
    return atomik_dosya_degistir(g_oda_dosya, tmp_yol);
}

int fm_musterileri_kaydet(const Musteri *liste, int adet) {
    char tmp_yol[MAX_YOL_UZUNLUK + 8];
    snprintf(tmp_yol, sizeof(tmp_yol), "%s.tmp", g_musteri_dosya);

    FILE *fp = fopen(tmp_yol, "w");
    if (!fp) return 0;

    char satir[MAX_SATIR_UZUNLUK];
    int ok = 1;
    for (int i = 0; i < adet; i++) {
        if (!musteri_satira_yaz(&liste[i], satir, sizeof(satir)) ||
            fprintf(fp, "%s\n", satir) < 0) {
            ok = 0;
            break;
        }
    }

    if (fclose(fp) != 0) ok = 0;
    if (!ok) {
        remove(tmp_yol);
        return 0;
    }
    return atomik_dosya_degistir(g_musteri_dosya, tmp_yol);
}

int fm_rezervasyonlari_kaydet(const Rezervasyon *liste, int adet) {
    char tmp_yol[MAX_YOL_UZUNLUK + 8];
    snprintf(tmp_yol, sizeof(tmp_yol), "%s.tmp", g_rez_dosya);

    FILE *fp = fopen(tmp_yol, "w");
    if (!fp) return 0;

    char satir[MAX_SATIR_UZUNLUK];
    int ok = 1;
    for (int i = 0; i < adet; i++) {
        if (!rez_satira_yaz(&liste[i], satir, sizeof(satir)) ||
            fprintf(fp, "%s\n", satir) < 0) {
            ok = 0;
            break;
        }
    }

    if (fclose(fp) != 0) ok = 0;
    if (!ok) {
        remove(tmp_yol);
        return 0;
    }
    return atomik_dosya_degistir(g_rez_dosya, tmp_yol);
}

int fm_oda_ekle(const Oda *o) {
    char satir[MAX_SATIR_UZUNLUK];
    if (!oda_satira_yaz(o, satir, sizeof(satir))) return 0;
    return satir_sona_ekle(g_oda_dosya, satir);
}

int fm_musteri_ekle(const Musteri *m) {
    char satir[MAX_SATIR_UZUNLUK];
    if (!musteri_satira_yaz(m, satir, sizeof(satir))) return 0;
    return satir_sona_ekle(g_musteri_dosya, satir);
}

int fm_rezervasyon_ekle(const Rezervasyon *r) {
    char satir[MAX_SATIR_UZUNLUK];
    if (!rez_satira_yaz(r, satir, sizeof(satir))) return 0;
    return satir_sona_ekle(g_rez_dosya, satir);
}

static int dosyadaki_en_buyuk_id(const char *yol) {
    FILE *fp = fopen(yol, "r");
    if (!fp) return 0;

    char satir[MAX_SATIR_UZUNLUK];
    int max_id = 0;
    while (fgets(satir, sizeof(satir), fp)) {
        if (bos_satir_mi(satir)) continue;
        int id = 0;
        if (sscanf(satir, "%d|", &id) == 1 && id > max_id) {
            max_id = id;
        }
    }
    fclose(fp);
    return max_id;
}

int fm_sonraki_oda_id(void) {
    return dosyadaki_en_buyuk_id(g_oda_dosya) + 1;
}

int fm_sonraki_musteri_id(void) {
    return dosyadaki_en_buyuk_id(g_musteri_dosya) + 1;
}

int fm_sonraki_rezervasyon_id(void) {
    return dosyadaki_en_buyuk_id(g_rez_dosya) + 1;
}
