/** 
* @file SatirListesi.hpp
* @description Kuyruk isaretcisi ve ozyinelemeli yardimci metotlarla matris satirini yoneten sinifin baslik dosyasi.
* @course 1. Ogretim A Grubu
* @assignment 1. Odev
* @date 05.11.2026
* @author Mert Ali Ozbek - mert.ozbek2@ogr.sakarya.edu.tr
*/

#ifndef SATIRLISTESI_HPP
#define SATIRLISTESI_HPP

#include "Dugum.hpp"

class SatirListesi {
private:
    // Satirdaki dugumleri ozyinelemeli olarak bellekten temizleyen yardimci fonksiyonu bildirdim.
    void temizleOzyinelemeli(Dugum* dugum);
    // Satirdaki dugumlerin veri toplamini ozyinelemeli olarak hesaplayan yardimci fonksiyonu bildirdim.
    int toplamBulOzyinelemeli(Dugum* dugum);

public:
    Dugum* ilk;
    Dugum* son;
    SatirListesi* sonraki;
    int elemanSayisi;

    // Satir listesini bos olarak baslatan kurucu fonksiyonu bildirdim.
    SatirListesi();
    // Satir listesini ozyinelemeli olarak bellekten silen yikici fonksiyonu bildirdim.
    ~SatirListesi();

    // Kuyruk isaretcisini kullanarak satirin sonuna O(1) surede eleman ekleyen fonksiyonu bildirdim.
    void elemanEkle(int veri);
    // Belirtilen sutun indeksindeki dugumu listeden koparip silen fonksiyonu bildirdim.
    void sutunSil(int indeks);
    // Belirtilen iki sutun indeksindeki dugumlerin verilerini yer degistiren fonksiyonu bildirdim.
    void sutunDegistir(int indeks1, int indeks2);
    // Verilen indeksteki dugumun bellek adresini donduren fonksiyonu bildirdim.
    Dugum* dugumGetir(int indeks);
    // Satirdaki tum sayilarin toplamini ozyinelemeli olarak hesaplayip donduren fonksiyonu bildirdim.
    int satirToplamiBul();
};

#endif
