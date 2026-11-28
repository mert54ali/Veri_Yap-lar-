/** 
* @file Dugum.hpp
* @description Matris satirlarindaki her bir tam sayiyi tutan dugum sinifinin baslik dosyasi.
* @course 1. Ogretim A Grubu
* @assignment 1. Odev
* @date 03.11.2026
* @author Mert Ali Ozbek - mert.ozbek2@ogr.sakarya.edu.tr
*/

#ifndef DUGUM_HPP
#define DUGUM_HPP

class Dugum {
public:
    
    int veri;

    Dugum* sonraki;

    // Dugum nesnesini verilen sayi degeriyle baslatan kurucu fonksiyonu bildirdim.
    Dugum(int veri);
};

#endif
