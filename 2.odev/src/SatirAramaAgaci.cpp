/**
 * @file        SatirAramaAgaci.cpp
 * @description Satır verilerini tutan ikili arama ağacı (BST) sınıfının kaynak dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        29.11.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#include "SatirAramaAgaci.hpp"

SatirAramaAgaci::SatirAramaAgaci() {
    kok = nullptr;
}

SatirAramaAgaci::~SatirAramaAgaci() {
    temizleOzyinelemeli(kok);
    kok = nullptr;
}

// Küçük sayıyı sola, büyüğü sağa ekliyorum; aynı sayı gelirse hiç dokunmuyorum.
BstDugumu* SatirAramaAgaci::ekleOzyinelemeli(BstDugumu* dugum, int deger) {
    if (dugum == nullptr) {
        return new BstDugumu(deger);
    }

    if (deger < dugum->sayi) {
        dugum->sol = ekleOzyinelemeli(dugum->sol, deger);
    } else if (deger > dugum->sayi) {
        dugum->sag = ekleOzyinelemeli(dugum->sag, deger);
    }

    return dugum;
}

// Boş ağacı -1, tek düğümü 0 sayarak sol ve sağ alt ağaçtan yüksek olanı alıyorum.
int SatirAramaAgaci::yukseklikOzyinelemeli(const BstDugumu* dugum) const {
    if (dugum == nullptr) {
        return -1;
    }

    int solYukseklik = yukseklikOzyinelemeli(dugum->sol);
    int sagYukseklik = yukseklikOzyinelemeli(dugum->sag);

    return 1 + ((solYukseklik > sagYukseklik) ? solYukseklik : sagYukseklik);
}

// Ağaçtaki tüm düğümleri gezip en fazla AVL yaprak sayısına sahip olanı buluyorum.
int SatirAramaAgaci::enBuyukYaprakOzyinelemeli(const BstDugumu* dugum) const {
    if (dugum == nullptr) {
        return 0;
    }

    int mevcutYaprak = (dugum->bolenAgaci != nullptr) ? dugum->bolenAgaci->yaprakSayisiGetir() : 0;
    int solEnBuyuk = enBuyukYaprakOzyinelemeli(dugum->sol);
    int sagEnBuyuk = enBuyukYaprakOzyinelemeli(dugum->sag);

    int enBuyuk = mevcutYaprak;
    if (solEnBuyuk > enBuyuk) {
        enBuyuk = solEnBuyuk;
    }
    if (sagEnBuyuk > enBuyuk) {
        enBuyuk = sagEnBuyuk;
    }

    return enBuyuk;
}

// Önce alt çocukları sonra düğümü silerek BST ve içindeki AVL ağaçlarını tamamen temizliyorum.
void SatirAramaAgaci::temizleOzyinelemeli(BstDugumu* dugum) {
    if (dugum != nullptr) {
        temizleOzyinelemeli(dugum->sol);
        temizleOzyinelemeli(dugum->sag);
        delete dugum;
    }
}

void SatirAramaAgaci::ekle(int deger) {
    kok = ekleOzyinelemeli(kok, deger);
}

int SatirAramaAgaci::yukseklikGetir() const {
    return yukseklikOzyinelemeli(kok);
}

int SatirAramaAgaci::enYuksekAvlYaprakSayisi() const {
    if (kok == nullptr) {
        return 0;
    }
    return enBuyukYaprakOzyinelemeli(kok);
}

// Satırın temsil sayısını BST yüksekliği ile en büyük AVL yaprak sayısını toplayarak hesaplıyorum.
int SatirAramaAgaci::temsilSayisiHesapla() const {
    if (kok == nullptr) {
        return 0;
    }
    return yukseklikGetir() + enYuksekAvlYaprakSayisi();
}
