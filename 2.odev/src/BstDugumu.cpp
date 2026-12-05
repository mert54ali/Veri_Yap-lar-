/**
 * @file        BstDugumu.cpp
 * @description İkili arama ağacı düğüm sınıfının kaynak dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        29.11.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#include "BstDugumu.hpp"

// Her BST düğümü oluşurken kendi sayısının tam bölenlerini tutacak AVL ağacını da kuruyorum.
BstDugumu::BstDugumu(int deger) {
    sayi = deger;
    sol = nullptr;
    sag = nullptr;
    bolenAgaci = new BolenAvlAgaci();
    bolenAgaci->bolenleriYukle(deger);
}

// Düğüm silinirken içindeki bölen ağacını da bellekten temizliyorum.
BstDugumu::~BstDugumu() {
    delete bolenAgaci;
    bolenAgaci = nullptr;
}
