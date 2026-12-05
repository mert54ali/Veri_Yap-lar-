/**
 * @file        Karakter.cpp
 * @description Tek yönlü bağlı listede karakter düğümünü temsil eden sınıfın kaynak dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        02.12.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#include "Karakter.hpp"

// Tek bir harfi tutacak düğümü sonraki bağlantısı boş olacak şekilde hazırlıyorum.
Karakter::Karakter(char ch) {
    sembol = ch;
    sonraki = nullptr;
}

char Karakter::sembolGetir() const {
    return sembol;
}

Karakter* Karakter::sonrakiGetir() const {
    return sonraki;
}

void Karakter::sonrakiAyarla(Karakter* yeniSonraki) {
    sonraki = yeniSonraki;
}
