/**
 * @file        Kelime.hpp
 * @description Karakter düğümlerini tek yönlü bağlı listede tutan kelime sınıfının başlık dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        02.12.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#ifndef KELIME_HPP
#define KELIME_HPP

#include "Karakter.hpp"

class Kelime {
private:
    Karakter* ilkHarf;
    Karakter* sonHarf;
    Kelime* sonrakiKelime;

public:
    Kelime();
    ~Kelime();

    void karakterEkle(char ch);
    bool bosMu() const;
    Kelime* sonrakiGetir() const;
    void sonrakiAyarla(Kelime* yeniSonraki);
    void yazdir() const;
};

#endif
