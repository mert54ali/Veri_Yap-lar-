/**
 * @file        Cumle.cpp
 * @description Kelime nesnelerini tek yönlü bağlı listede tutan cümle sınıfının kaynak dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        02.12.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#include <iostream>
#include "Cumle.hpp"

Cumle::Cumle() {
    ilkKelime = nullptr;
    sonKelime = nullptr;
}

// Cümle yok edilirken bağlı listedeki her kelimeyi sırayla siliyorum.
Cumle::~Cumle() {
    Kelime* aktif = ilkKelime;
    while (aktif != nullptr) {
        Kelime* silinecek = aktif;
        aktif = aktif->sonrakiGetir();
        delete silinecek;
    }
    ilkKelime = nullptr;
    sonKelime = nullptr;
}

// Yeni kelimeyi doğrudan kuyruktaki sonKelime düğümünün arkasına bağlıyorum.
void Cumle::kelimeEkle(Kelime* yeniKelime) {
    if (yeniKelime == nullptr) {
        return;
    }

    yeniKelime->sonrakiAyarla(nullptr);

    if (ilkKelime == nullptr) {
        ilkKelime = yeniKelime;
        sonKelime = yeniKelime;
    } else {
        sonKelime->sonrakiAyarla(yeniKelime);
        sonKelime = yeniKelime;
    }
}

bool Cumle::bosMu() const {
    return ilkKelime == nullptr;
}

// Kelimeleri sırayla yazdırıp sadece aralara bir boşluk koyuyorum, sona fazladan boşluk eklemiyorum.
void Cumle::yazdir() const {
    Kelime* aktif = ilkKelime;
    while (aktif != nullptr) {
        aktif->yazdir();
        if (aktif->sonrakiGetir() != nullptr) {
            std::cout << ' ';
        }
        aktif = aktif->sonrakiGetir();
    }
}
