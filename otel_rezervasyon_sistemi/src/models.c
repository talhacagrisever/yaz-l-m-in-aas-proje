#include "models.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Dosya ayiraci olarak '|' kullandigimiz icin kullanici girdilerinden temizlenir. */
void metin_temizle(char *s) {
    if (!s) {
        return;
    }

    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r' ||
                       s[len - 1] == ' ' || s[len - 1] == '\t')) {
        s[--len] = '\0';
    }

    /* Bastaki bosluklari kirp */
    size_t bas = 0;
    while (s[bas] == ' ' || s[bas] == '\t') {
        bas++;
    }
    if (bas > 0) {
        memmove(s, s + bas, strlen(s + bas) + 1);
    }

    for (size_t i = 0; s[i] != '\0'; i++) {
        if (s[i] == '|') {
            s[i] = '/';
        }
    }
}

int telefon_gecerli_mi(const char *tel) {
    if (!tel || tel[0] == '\0') {
        return 0;
    }
    int rakam = 0;
    for (size_t i = 0; tel[i] != '\0'; i++) {
        unsigned char ch = (unsigned char)tel[i];
        if (isdigit(ch)) {
            rakam++;
        } else if (ch == ' ' || ch == '-' || ch == '+' || ch == '(' || ch == ')') {
            continue;
        } else {
            return 0;
        }
    }
    return (rakam >= 10 && rakam <= 13);
}

int kimlik_gecerli_mi(const char *kimlik) {
    if (!kimlik) {
        return 0;
    }
    size_t len = strlen(kimlik);
    /* TC kimlik (11 hane) veya pasaport no (6-12 alfanumerik) kabul edilir */
    if (len < 6 || len > 12) {
        return 0;
    }
    for (size_t i = 0; i < len; i++) {
        if (!isalnum((unsigned char)kimlik[i])) {
            return 0;
        }
    }
    return 1;
}

static int artik_yil_mi(int yil) {
    return (yil % 4 == 0 && yil % 100 != 0) || (yil % 400 == 0);
}

static int ayin_gun_sayisi(int yil, int ay) {
    static const int gunler[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (ay < 1 || ay > 12) {
        return 0;
    }
    if (ay == 2 && artik_yil_mi(yil)) {
        return 29;
    }
    return gunler[ay - 1];
}

int tarih_ayristir(const char *tarih, int *yil, int *ay, int *gun) {
    if (!tarih || strlen(tarih) != 10) {
        return 0;
    }
    if (tarih[4] != '-' || tarih[7] != '-') {
        return 0;
    }
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (!isdigit((unsigned char)tarih[i])) {
            return 0;
        }
    }

    int y = (tarih[0] - '0') * 1000 + (tarih[1] - '0') * 100 +
            (tarih[2] - '0') * 10 + (tarih[3] - '0');
    int m = (tarih[5] - '0') * 10 + (tarih[6] - '0');
    int d = (tarih[8] - '0') * 10 + (tarih[9] - '0');

    if (y < 2000 || y > 2100) {
        return 0;
    }
    if (m < 1 || m > 12) {
        return 0;
    }
    if (d < 1 || d > ayin_gun_sayisi(y, m)) {
        return 0;
    }

    if (yil) *yil = y;
    if (ay) *ay = m;
    if (gun) *gun = d;
    return 1;
}

int tarih_gecerli_mi(const char *tarih) {
    return tarih_ayristir(tarih, NULL, NULL, NULL);
}

/* Howard Hinnant'in sivil takvim -> gun sayisi formulu (POSIX/Windows bagimsiz) */
long tarih_gun_sayisina_cevir(int yil, int ay, int gun) {
    int y = yil - (ay <= 2 ? 1 : 0);
    int era = (y >= 0 ? y : y - 399) / 400;
    unsigned yoe = (unsigned)(y - era * 400);
    unsigned doy = (153u * (unsigned)(ay + (ay > 2 ? -3 : 9)) + 2u) / 5u + (unsigned)gun - 1u;
    unsigned doe = yoe * 365u + yoe / 4u - yoe / 100u + doy;
    return (long)(era * 146097 + (int)doe - 719468);
}

int iki_tarih_arasi_gece(const char *giris, const char *cikis) {
    int y1, m1, d1, y2, m2, d2;
    if (!tarih_ayristir(giris, &y1, &m1, &d1) ||
        !tarih_ayristir(cikis, &y2, &m2, &d2)) {
        return -1;
    }
    long g1 = tarih_gun_sayisina_cevir(y1, m1, d1);
    long g2 = tarih_gun_sayisina_cevir(y2, m2, d2);
    if (g2 <= g1) {
        return -1;
    }
    return (int)(g2 - g1);
}

/* [g1, c1) ve [g2, c2) yarim acik araliklari: cikis gunu yeni girise izin verir. */
int tarih_araligi_cakisiyor_mu(const char *g1, const char *c1, const char *g2, const char *c2) {
    int y, m, d;
    if (!tarih_ayristir(g1, &y, &m, &d)) return 0;
    long s1 = tarih_gun_sayisina_cevir(y, m, d);

    if (!tarih_ayristir(c1, &y, &m, &d)) return 0;
    long e1 = tarih_gun_sayisina_cevir(y, m, d);

    if (!tarih_ayristir(g2, &y, &m, &d)) return 0;
    long s2 = tarih_gun_sayisina_cevir(y, m, d);

    if (!tarih_ayristir(c2, &y, &m, &d)) return 0;
    long e2 = tarih_gun_sayisina_cevir(y, m, d);

    return (s1 < e2 && s2 < e1);
}

static int sonraki_alan(const char **ptr, char *hedef, size_t hedef_boyut) {
    if (!ptr || !*ptr) {
        return 0;
    }
    const char *p = *ptr;
    size_t i = 0;
    while (*p != '\0' && *p != '|' && *p != '\n' && *p != '\r') {
        if (i + 1 < hedef_boyut) {
            hedef[i++] = *p;
        }
        p++;
    }
    hedef[i] = '\0';
    if (*p == '|') {
        p++;
    }
    *ptr = p;
    return 1;
}

static int tam_sayi_coz(const char *s, int *sonuc) {
    if (!s || s[0] == '\0') {
        return 0;
    }
    char *end = NULL;
    long val = strtol(s, &end, 10);
    if (end == s || *end != '\0') {
        return 0;
    }
    *sonuc = (int)val;
    return 1;
}

static int ondalik_coz(const char *s, double *sonuc) {
    if (!s || s[0] == '\0') {
        return 0;
    }
    char *end = NULL;
    double val = strtod(s, &end);
    if (end == s || *end != '\0') {
        return 0;
    }
    *sonuc = val;
    return 1;
}

int oda_satira_yaz(const Oda *o, char *buf, size_t buf_size) {
    if (!o || !buf || buf_size == 0) {
        return 0;
    }
    int yazilan = snprintf(buf, buf_size, "%d|%d|%s|%d|%.2f|%s",
                           o->id, o->oda_no, o->oda_tipi, o->kapasite,
                           o->gecelik_ucret, o->durum);
    return (yazilan > 0 && (size_t)yazilan < buf_size);
}

int oda_satirdan_oku(const char *satir, Oda *o) {
    if (!satir || !o) {
        return 0;
    }
    memset(o, 0, sizeof(*o));
    char tmp[64];
    const char *p = satir;

    if (!sonraki_alan(&p, tmp, sizeof(tmp)) || !tam_sayi_coz(tmp, &o->id)) return 0;
    if (!sonraki_alan(&p, tmp, sizeof(tmp)) || !tam_sayi_coz(tmp, &o->oda_no)) return 0;
    if (!sonraki_alan(&p, o->oda_tipi, sizeof(o->oda_tipi)) || o->oda_tipi[0] == '\0') return 0;
    if (!sonraki_alan(&p, tmp, sizeof(tmp)) || !tam_sayi_coz(tmp, &o->kapasite)) return 0;
    if (!sonraki_alan(&p, tmp, sizeof(tmp)) || !ondalik_coz(tmp, &o->gecelik_ucret)) return 0;
    if (!sonraki_alan(&p, o->durum, sizeof(o->durum)) || o->durum[0] == '\0') return 0;
    return 1;
}

int musteri_satira_yaz(const Musteri *m, char *buf, size_t buf_size) {
    if (!m || !buf || buf_size == 0) {
        return 0;
    }
    int yazilan = snprintf(buf, buf_size, "%d|%s|%s|%s",
                           m->id, m->ad_soyad, m->telefon, m->kimlik_no);
    return (yazilan > 0 && (size_t)yazilan < buf_size);
}

int musteri_satirdan_oku(const char *satir, Musteri *m) {
    if (!satir || !m) {
        return 0;
    }
    memset(m, 0, sizeof(*m));
    char tmp[64];
    const char *p = satir;

    if (!sonraki_alan(&p, tmp, sizeof(tmp)) || !tam_sayi_coz(tmp, &m->id)) return 0;
    if (!sonraki_alan(&p, m->ad_soyad, sizeof(m->ad_soyad)) || m->ad_soyad[0] == '\0') return 0;
    if (!sonraki_alan(&p, m->telefon, sizeof(m->telefon)) || m->telefon[0] == '\0') return 0;
    if (!sonraki_alan(&p, m->kimlik_no, sizeof(m->kimlik_no)) || m->kimlik_no[0] == '\0') return 0;
    return 1;
}

int rez_satira_yaz(const Rezervasyon *r, char *buf, size_t buf_size) {
    if (!r || !buf || buf_size == 0) {
        return 0;
    }
    int yazilan = snprintf(buf, buf_size, "%d|%d|%d|%s|%s|%d|%d|%.2f|%s",
                           r->id, r->musteri_id, r->oda_id,
                           r->giris_tarihi, r->cikis_tarihi,
                           r->gece_sayisi, r->kisi_sayisi,
                           r->toplam_ucret, r->durum);
    return (yazilan > 0 && (size_t)yazilan < buf_size);
}

int rez_satirdan_oku(const char *satir, Rezervasyon *r) {
    if (!satir || !r) {
        return 0;
    }
    memset(r, 0, sizeof(*r));
    char tmp[64];
    const char *p = satir;

    if (!sonraki_alan(&p, tmp, sizeof(tmp)) || !tam_sayi_coz(tmp, &r->id)) return 0;
    if (!sonraki_alan(&p, tmp, sizeof(tmp)) || !tam_sayi_coz(tmp, &r->musteri_id)) return 0;
    if (!sonraki_alan(&p, tmp, sizeof(tmp)) || !tam_sayi_coz(tmp, &r->oda_id)) return 0;
    if (!sonraki_alan(&p, r->giris_tarihi, sizeof(r->giris_tarihi)) || !tarih_gecerli_mi(r->giris_tarihi)) return 0;
    if (!sonraki_alan(&p, r->cikis_tarihi, sizeof(r->cikis_tarihi)) || !tarih_gecerli_mi(r->cikis_tarihi)) return 0;
    if (!sonraki_alan(&p, tmp, sizeof(tmp)) || !tam_sayi_coz(tmp, &r->gece_sayisi)) return 0;
    if (!sonraki_alan(&p, tmp, sizeof(tmp)) || !tam_sayi_coz(tmp, &r->kisi_sayisi)) return 0;
    if (!sonraki_alan(&p, tmp, sizeof(tmp)) || !ondalik_coz(tmp, &r->toplam_ucret)) return 0;
    if (!sonraki_alan(&p, r->durum, sizeof(r->durum)) || r->durum[0] == '\0') return 0;
    return 1;
}
