/** 
* @file Dugum.cpp
* @description Matris hucrelerini temsil eden dugum sinifinin kaynak dosyasi.
* @course 1. Ogretim A Grubu
* @assignment 1. Odev
* @date 04.11.2026
* @author Mert Ali Ozbek - mert.ozbek2@ogr.sakarya.edu.tr
*/

#include "Dugum.hpp"

// Kurucu fonksiyonda dugumun verisini atayip sonraki isaretcisini bos olarak baslatiyorum.
Dugum::Dugum(int veri) {
    // Gelen tam sayi parametresini dugumun veri alanina kaydettim.
    this->veri = veri;
    // Yeni dugumun sonraki isaretcisini baslangicta nullptr olarak ayarladim.
    this->sonraki = nullptr;
}
