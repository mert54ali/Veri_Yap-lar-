/**
 * @file        AvlDugumu.cpp
 * @description AVL ağacı düğüm sınıfının kaynak dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        25.11.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#include "AvlDugumu.hpp"

// Yeni eklenen düğümü yaprak kabul edip yüksekliğini 0 ile başlatıyorum.
AvlDugumu::AvlDugumu(int deger) {
    veri = deger;
    yukseklik = 0;
    sol = nullptr;
    sag = nullptr;
}
