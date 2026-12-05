/**
 * @file        BolenAvlAgaci.hpp
 * @description Tam bölenleri tutan AVL ağacı sınıfının başlık dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        25.11.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#ifndef BOLENAVLAGACI_HPP
#define BOLENAVLAGACI_HPP

#include "AvlDugumu.hpp"

class BolenAvlAgaci {
private:
    AvlDugumu* kok;

    int dugumYuksekligi(AvlDugumu* dugum) const;
    int dengeFaktoru(AvlDugumu* dugum) const;
    AvlDugumu* sagaDondur(AvlDugumu* dugum);
    AvlDugumu* solaDondur(AvlDugumu* dugum);
    AvlDugumu* ekleOzyinelemeli(AvlDugumu* dugum, int deger);
    int yaprakSayOzyinelemeli(AvlDugumu* dugum) const;
    void temizleOzyinelemeli(AvlDugumu* dugum);

public:
    BolenAvlAgaci();
    ~BolenAvlAgaci();

    void ekle(int deger);
    void bolenleriYukle(int hedefSayi);
    int yaprakSayisiGetir() const;
};

#endif
