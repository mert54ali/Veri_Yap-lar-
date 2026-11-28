/** 
* @file RastgeleUretici.hpp
* @description Fisher-Yates karistirma algoritmasiyla benzersiz iki basamakli sayilardan matris ureten sinifin baslik dosyasi.
* @course 1. Ogretim A Grubu
* @assignment 1. Odev
* @date 18.11.2026
* @author Mert Ali Ozbek - mert.ozbek2@ogr.sakarya.edu.tr
*/

#ifndef RASTGELEURETICI_HPP
#define RASTGELEURETICI_HPP

#include "Matris.hpp"

class RastgeleUretici {
public:
    // Rastgele sayi uretecini sistem saatine gore baslatan kurucu fonksiyonu bildirdim.
    RastgeleUretici();
    // Rastgele uretici nesnesini sonlandiran yikici fonksiyonu bildirdim.
    ~RastgeleUretici();

    // Fisher-Yates karistirma yontemiyle tekrarsiz iki basamakli sayilardan yeni bir matris ureten fonksiyonu bildirdim.
    Matris* matrisUret();
};

#endif
