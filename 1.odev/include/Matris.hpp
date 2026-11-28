/** 
* @file Matris.hpp
* @description Kuyruk isaretcisi ve boyut onbelleklemesi ile satir listelerini yoneten matris sinifinin baslik dosyasi.
* @course 1. Ogretim A Grubu
* @assignment 1. Odev
* @date 09.11.2026
* @author Mert Ali Ozbek - mert.ozbek2@ogr.sakarya.edu.tr
*/

#ifndef MATRIS_HPP
#define MATRIS_HPP

#include "SatirListesi.hpp"

class Matris {
public:
    SatirListesi* ilkSatir;
    SatirListesi* sonSatir;
    Matris* sonraki;
    double ortalama;
    int satirSayisi;

    // Matris nesnesini varsayilan degerlerle baslatan kurucu fonksiyonu bildirdim.
    Matris();
    // Matrisin tum satir listelerini bellekten temizleyen yikici fonksiyonu bildirdim.
    ~Matris();

    // Kuyruk isaretcisini kullanarak matrisin altina O(1) surede yeni satir ekleyen fonksiyonu bildirdim.
    void satirEkle(SatirListesi* yeniSatir);
    // Ilk satirin onbelleklenmis eleman sayisi uzerinden sutun sayisini donduren fonksiyonu bildirdim.
    int sutunSayisiGetir();
    // Matrisin ortalamasini satirlarin ozyinelemeli toplamlari uzerinden hesaplayan fonksiyonu bildirdim.
    void ortalamaHesapla();
    // Onbelleklenmis boyutlar uzerinden matrisin kare olup olmadigini kontrol eden fonksiyonu bildirdim.
    bool kareMatrisMi();
    // Matrisin icinde hic satir veya eleman kalip kalmadigini kontrol eden fonksiyonu bildirdim.
    bool bosMu();
    // Matristen rastgele bir satiri silip kuyruk isaretcisini guncelleyen fonksiyonu bildirdim.
    void satirSil();
    // Matrisin tum satirlarindan rastgele bir sutunu silen fonksiyonu bildirdim.
    void sutunSil();
    // Kare matrisin ana ve yedek kosegen elemanlarini yer degistiren fonksiyonu bildirdim.
    void degistir();
};

#endif
