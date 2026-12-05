/**
 * @file        BolenAvlAgaci.cpp
 * @description Tam bölenleri tutan AVL ağacı sınıfının kaynak dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        27.11.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#include "BolenAvlAgaci.hpp"

BolenAvlAgaci::BolenAvlAgaci() {
    kok = nullptr;
}

// Ağaç yok edilirken sızıntı kalmasın diye bütün düğümleri aşağıdan yukarı siliyorum.
BolenAvlAgaci::~BolenAvlAgaci() {
    temizleOzyinelemeli(kok);
    kok = nullptr;
}

// Yaprak yüksekliği 0 olduğu için boş düğümlerin yüksekliğini -1 döndürüyorum.
int BolenAvlAgaci::dugumYuksekligi(AvlDugumu* dugum) const {
    if (dugum == nullptr) {
        return -1;
    }
    return dugum->yukseklik;
}

int BolenAvlAgaci::dengeFaktoru(AvlDugumu* dugum) const {
    if (dugum == nullptr) {
        return 0;
    }
    return dugumYuksekligi(dugum->sol) - dugumYuksekligi(dugum->sag);
}

// Sol taraf ağır bastığında ağacı sağa döndürüp yükseklikleri güncelliyorum.
AvlDugumu* BolenAvlAgaci::sagaDondur(AvlDugumu* dugum) {
    AvlDugumu* yeniKok = dugum->sol;
    AvlDugumu* geciciAltAgac = yeniKok->sag;

    yeniKok->sag = dugum;
    dugum->sol = geciciAltAgac;

    int dugumSolYuk = dugumYuksekligi(dugum->sol);
    int dugumSagYuk = dugumYuksekligi(dugum->sag);
    dugum->yukseklik = 1 + ((dugumSolYuk > dugumSagYuk) ? dugumSolYuk : dugumSagYuk);

    int yeniKokSolYuk = dugumYuksekligi(yeniKok->sol);
    int yeniKokSagYuk = dugumYuksekligi(yeniKok->sag);
    yeniKok->yukseklik = 1 + ((yeniKokSolYuk > yeniKokSagYuk) ? yeniKokSolYuk : yeniKokSagYuk);

    return yeniKok;
}

// Sağ taraf ağır bastığında ağacı sola döndürüp yükseklikleri güncelliyorum.
AvlDugumu* BolenAvlAgaci::solaDondur(AvlDugumu* dugum) {
    AvlDugumu* yeniKok = dugum->sag;
    AvlDugumu* geciciAltAgac = yeniKok->sol;

    yeniKok->sol = dugum;
    dugum->sag = geciciAltAgac;

    int dugumSolYuk = dugumYuksekligi(dugum->sol);
    int dugumSagYuk = dugumYuksekligi(dugum->sag);
    dugum->yukseklik = 1 + ((dugumSolYuk > dugumSagYuk) ? dugumSolYuk : dugumSagYuk);

    int yeniKokSolYuk = dugumYuksekligi(yeniKok->sol);
    int yeniKokSagYuk = dugumYuksekligi(yeniKok->sag);
    yeniKok->yukseklik = 1 + ((yeniKokSolYuk > yeniKokSagYuk) ? yeniKokSolYuk : yeniKokSagYuk);

    return yeniKok;
}

// Değeri uygun yere ekleyip geri dönerken denge bozulmuşsa AVL dönüşü yapıyorum.
AvlDugumu* BolenAvlAgaci::ekleOzyinelemeli(AvlDugumu* dugum, int deger) {
    if (dugum == nullptr) {
        return new AvlDugumu(deger);
    }

    if (deger < dugum->veri) {
        dugum->sol = ekleOzyinelemeli(dugum->sol, deger);
    } else if (deger > dugum->veri) {
        dugum->sag = ekleOzyinelemeli(dugum->sag, deger);
    } else {
        return dugum;
    }

    int solYuk = dugumYuksekligi(dugum->sol);
    int sagYuk = dugumYuksekligi(dugum->sag);
    dugum->yukseklik = 1 + ((solYuk > sagYuk) ? solYuk : sagYuk);

    int denge = dengeFaktoru(dugum);

    // Sol-sol dengesizliğinde tek sağa döndürme yapıyorum.
    if (denge > 1 && deger < dugum->sol->veri) {
        return sagaDondur(dugum);
    }

    // Sağ-sağ dengesizliğinde tek sola döndürme yapıyorum.
    if (denge < -1 && deger > dugum->sag->veri) {
        return solaDondur(dugum);
    }

    // Sol-sağ dengesizliğinde önce sol çocuğu sola, sonra düğümü sağa döndürüyorum.
    if (denge > 1 && deger > dugum->sol->veri) {
        dugum->sol = solaDondur(dugum->sol);
        return sagaDondur(dugum);
    }

    // Sağ-sol dengesizliğinde önce sağ çocuğu sağa, sonra düğümü sola döndürüyorum.
    if (denge < -1 && deger < dugum->sag->veri) {
        dugum->sag = sagaDondur(dugum->sag);
        return solaDondur(dugum);
    }

    return dugum;
}

// Hem sol hem sağ çocuğu boş olan düğümleri sayarak yaprak adedini buluyorum.
int BolenAvlAgaci::yaprakSayOzyinelemeli(AvlDugumu* dugum) const {
    if (dugum == nullptr) {
        return 0;
    }
    if (dugum->sol == nullptr && dugum->sag == nullptr) {
        return 1;
    }
    return yaprakSayOzyinelemeli(dugum->sol) + yaprakSayOzyinelemeli(dugum->sag);
}

void BolenAvlAgaci::temizleOzyinelemeli(AvlDugumu* dugum) {
    if (dugum != nullptr) {
        temizleOzyinelemeli(dugum->sol);
        temizleOzyinelemeli(dugum->sag);
        delete dugum;
    }
}

void BolenAvlAgaci::ekle(int deger) {
    kok = ekleOzyinelemeli(kok, deger);
}

// Sayının bölenlerini yarısına kadar dönmek yerine kareköküne kadar bakıp iki dizide topluyorum.
void BolenAvlAgaci::bolenleriYukle(int hedefSayi) {
    if (kok != nullptr) {
        temizleOzyinelemeli(kok);
        kok = nullptr;
    }

    if (hedefSayi <= 3) {
        return;
    }

    int kucukBolenler[64];
    int buyukBolenler[64];
    int kucukSayac = 0;
    int buyukSayac = 0;

    for (int i = 2; i * i <= hedefSayi; i++) {
        if (hedefSayi % i == 0) {
            if (kucukSayac < 64) {
                kucukBolenler[kucukSayac++] = i;
            }
            int karsilikBolen = hedefSayi / i;
            if (karsilikBolen != i && buyukSayac < 64) {
                buyukBolenler[buyukSayac++] = karsilikBolen;
            }
        }
    }

    // Büyük bölenler zaten büyükten küçüğe sıralı, küçükleri ise tersten verip büyükten küçüğe ekliyorum.
    for (int i = 0; i < buyukSayac; i++) {
        ekle(buyukBolenler[i]);
    }

    for (int i = kucukSayac - 1; i >= 0; i--) {
        ekle(kucukBolenler[i]);
    }
}

int BolenAvlAgaci::yaprakSayisiGetir() const {
    if (kok == nullptr) {
        return 0;
    }
    return yaprakSayOzyinelemeli(kok);
}
