/**
 * @file        SatirAramaAgaci.hpp
 * @description Satır verilerini tutan ikili arama ağacı (BST) sınıfının başlık dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        29.11.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#ifndef SATIRARAMAAGACI_HPP
#define SATIRARAMAAGACI_HPP

#include "BstDugumu.hpp"

class SatirAramaAgaci {
private:
    BstDugumu* kok;

    BstDugumu* ekleOzyinelemeli(BstDugumu* dugum, int deger);
    int yukseklikOzyinelemeli(const BstDugumu* dugum) const;
    int enBuyukYaprakOzyinelemeli(const BstDugumu* dugum) const;
    void temizleOzyinelemeli(BstDugumu* dugum);

public:
    SatirAramaAgaci();
    ~SatirAramaAgaci();

    void ekle(int deger);
    int yukseklikGetir() const;
    int enYuksekAvlYaprakSayisi() const;
    int temsilSayisiHesapla() const;
};

#endif
