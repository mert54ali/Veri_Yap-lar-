/**
 * @file        BstDugumu.hpp
 * @description İkili arama ağacı düğüm sınıfının başlık dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        29.11.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#ifndef BSTDUGUMU_HPP
#define BSTDUGUMU_HPP

#include "BolenAvlAgaci.hpp"

class BstDugumu {
public:
    int sayi;
    BolenAvlAgaci* bolenAgaci;
    BstDugumu* sol;
    BstDugumu* sag;

    BstDugumu(int deger);
    ~BstDugumu();
};

#endif
