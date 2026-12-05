/**
 * @file        Karakter.hpp
 * @description Tek yönlü bağlı listede karakter düğümünü temsil eden sınıfın başlık dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        02.12.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#ifndef KARAKTER_HPP
#define KARAKTER_HPP

class Karakter {
private:
    char sembol;
    Karakter* sonraki;

public:
    Karakter(char ch);

    char sembolGetir() const;
    Karakter* sonrakiGetir() const;
    void sonrakiAyarla(Karakter* yeniSonraki);
};

#endif
