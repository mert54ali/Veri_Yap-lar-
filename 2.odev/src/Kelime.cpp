/**
 * @file        Kelime.cpp
 * @description Karakter düğümlerini tek yönlü bağlı listede tutan kelime sınıfının kaynak dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        02.12.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#include <iostream>
#include "Kelime.hpp"

Kelime::Kelime() {
    ilkHarf = nullptr;
    sonHarf = nullptr;
    sonrakiKelime = nullptr;
}

// Kelime silinirken bağlı listedeki tüm harf düğümlerini baştan sona serbest bırakıyorum.
Kelime::~Kelime() {
    Karakter* aktif = ilkHarf;
    while (aktif != nullptr) {
        Karakter* silinecek = aktif;
        aktif = aktif->sonrakiGetir();
        delete silinecek;
    }
    ilkHarf = nullptr;
    sonHarf = nullptr;
    sonrakiKelime = nullptr;
}

// Listeyi her seferinde baştan gezmemek için yeni harfi doğrudan sonHarf arkasına ekliyorum.
void Kelime::karakterEkle(char ch) {
    Karakter* yeniKarakter = new Karakter(ch);
    if (ilkHarf == nullptr) {
        ilkHarf = yeniKarakter;
        sonHarf = yeniKarakter;
    } else {
        sonHarf->sonrakiAyarla(yeniKarakter);
        sonHarf = yeniKarakter;
    }
}

bool Kelime::bosMu() const {
    return ilkHarf == nullptr;
}

Kelime* Kelime::sonrakiGetir() const {
    return sonrakiKelime;
}

void Kelime::sonrakiAyarla(Kelime* yeniSonraki) {
    sonrakiKelime = yeniSonraki;
}

// İlk harften başlayıp son düğüme kadar tüm harfleri art arda ekrana yazıyorum.
void Kelime::yazdir() const {
    Karakter* aktif = ilkHarf;
    while (aktif != nullptr) {
        std::cout << aktif->sembolGetir();
        aktif = aktif->sonrakiGetir();
    }
}
