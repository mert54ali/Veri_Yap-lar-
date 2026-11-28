/** 
* @file RastgeleUretici.cpp
* @description Fisher-Yates karistirma algoritmasi kullanarak tekrarsiz rastgele matris ureten kaynak dosyasi.
* @course 1. Ogretim A Grubu
* @assignment 1. Odev
* @date 19.11.2026
* @author Mert Ali Ozbek - mert.ozbek2@ogr.sakarya.edu.tr
*/

#include "RastgeleUretici.hpp"
#include <cstdlib>
#include <ctime>

// Kurucu fonksiyonda rastgele sayi uretecini sistem saatine bagli olarak baslatiyorum.
RastgeleUretici::RastgeleUretici() {
    // Her calistirmada farkli dizilimler elde etmek icin zaman degerini tohum olarak verdim.
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

// Yikici fonksiyonu bos olarak tanimladim.
RastgeleUretici::~RastgeleUretici() {}

// Fisher-Yates karistirma algoritmasiyla 10-99 arasi sayilari karistirarak yeni bir matris uretiyorum.
Matris* RastgeleUretici::matrisUret() {
    // Dinamik bellekte yeni bir matris nesnesi olusturdum.
    Matris* yeniMatris = new Matris();

    // Satir ve sutun sayilarini 2 ile 5 arasinda rastgele belirledim.
    int satirSayisi = std::rand() % 4 + 2;
    int sutunSayisi = std::rand() % 4 + 2;

    // 10'dan 99'a kadar olan 90 adet iki basamakli sayiyi tutacak diziyi olusturdum.
    int sayiHavuzu[90];
    for (int i = 0; i < 90; i++) {
        // Dizinin her elemanina sirasiyla iki basamakli sayilari atadim.
        sayiHavuzu[i] = i + 10;
    }

    // Sayilari tekrarsiz secmek icin diziyi Fisher-Yates yontemiyle karistirdim.
    for (int i = 89; i > 0; i--) {
        int rastgeleIndeks = std::rand() % (i + 1);
        int gecici = sayiHavuzu[i];
        sayiHavuzu[i] = sayiHavuzu[rastgeleIndeks];
        sayiHavuzu[rastgeleIndeks] = gecici;
    }

    // Karistirilan dizinin basindan itibaren sayilari sirayla matris hucrelerine yerlestirdim.
    int havuzIndeksi = 0;
    for (int i = 0; i < satirSayisi; i++) {
        // Her yeni satir icin bir satir listesi olusturdum.
        SatirListesi* yeniSatir = new SatirListesi();
        for (int j = 0; j < sutunSayisi; j++) {
            // Dizideki siradaki benzersiz sayiyi satirin sonuna ekledim.
            yeniSatir->elemanEkle(sayiHavuzu[havuzIndeksi]);
            havuzIndeksi++;
        }
        // Olusturulan satiri matrisin sonuna bagladim.
        yeniMatris->satirEkle(yeniSatir);
    }

    return yeniMatris;
}
