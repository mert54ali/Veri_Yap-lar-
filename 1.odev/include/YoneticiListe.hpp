/** 
* @file YoneticiListe.hpp
* @description Cift isaretci teknigiyle matris dugumlerini ortalamalarina gore yoneten sinifin baslik dosyasi.
* @course 1. Ogretim A Grubu
* @assignment 1. Odev
* @date 12.11.2026
* @author Mert Ali Ozbek - mert.ozbek2@ogr.sakarya.edu.tr
*/

#ifndef YONETICILISTE_HPP
#define YONETICILISTE_HPP

#include "Matris.hpp"

class YoneticiListe {
public:
    Matris* ilk;

    // Yonetici listeyi bos olarak baslatan kurucu fonksiyonu bildirdim.
    YoneticiListe();
    // Yonetici listedeki tum matrisleri bellekten temizleyen yikici fonksiyonu bildirdim.
    ~YoneticiListe();

    // Cift isaretci kullanarak yeni matrisi ortalamasina gore sirali konuma ekleyen fonksiyonu bildirdim.
    void siraliEkle(Matris* yeniMatris);
    // Cift isaretci kullanarak aktif matrisin hemen onune yeni matris ekleyen fonksiyonu bildirdim.
    void oneEkle(Matris* aktifMatris, Matris* yeniMatris);
    // Aktif matrisin hemen arkasina yeni matris ekleyen fonksiyonu bildirdim.
    void arkayaEkle(Matris* aktifMatris, Matris* yeniMatris);
    // Cift isaretci kullanarak bosalan matrisi listeden cikarip bellekten silen fonksiyonu bildirdim.
    void matrisSil(Matris*& aktifMatris);
    // Listedeki matrisleri guncel ortalamalarina gore kucukten buyuge yeniden siralayan fonksiyonu bildirdim.
    void listeyiSirala();
};

#endif
