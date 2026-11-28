/** 
* @file DosyaOkuyucu.hpp
* @description Metin dosyasindaki matris verilerini okuyup yonetici listeye aktaran sinifin baslik dosyasi.
* @course 1. Ogretim A Grubu
* @assignment 1. Odev
* @date 16.11.2026
* @author Mert Ali Ozbek - mert.ozbek2@ogr.sakarya.edu.tr
*/

#ifndef DOSYAOKUYUCU_HPP
#define DOSYAOKUYUCU_HPP

#include <string>
#include "YoneticiListe.hpp"

class DosyaOkuyucu {
public:
    // Dosya okuyucu nesnesini baslatan kurucu fonksiyonu bildirdim.
    DosyaOkuyucu();
    // Dosya okuyucu nesnesini sonlandiran yikici fonksiyonu bildirdim.
    ~DosyaOkuyucu();

    // Verilen dosya yolundaki matrisleri okuyarak sirali bir yonetici liste donduren fonksiyonu bildirdim.
    YoneticiListe* listeOlustur(std::string dosyaYolu);
};

#endif
