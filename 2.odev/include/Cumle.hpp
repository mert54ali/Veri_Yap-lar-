/**
 * @file        Cumle.hpp
 * @description Kelime nesnelerini tek yönlü bağlı listede tutan cümle sınıfının başlık dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        02.12.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#ifndef CUMLE_HPP
#define CUMLE_HPP

#include "Kelime.hpp"

class Cumle {
private:
    Kelime* ilkKelime;
    Kelime* sonKelime;

public:
    Cumle();
    ~Cumle();

    void kelimeEkle(Kelime* yeniKelime);
    bool bosMu() const;
    void yazdir() const;
};

#endif
