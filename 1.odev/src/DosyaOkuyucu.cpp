/** 
* @file DosyaOkuyucu.cpp
* @description Metin dosyasindan matrisleri okuyup kuyruk isaretcili yapilarla listeye ekleyen kaynak dosyasi.
* @course 1. Ogretim A Grubu
* @assignment 1. Odev
* @date 17.11.2026
* @author Mert Ali Ozbek - mert.ozbek2@ogr.sakarya.edu.tr
*/

#include "DosyaOkuyucu.hpp"
#include <fstream>
#include <sstream>

// Kurucu fonksiyonu varsayilan olarak bos tanimladim.
DosyaOkuyucu::DosyaOkuyucu() {}

// Yikici fonksiyonu varsayilan olarak bos tanimladim.
DosyaOkuyucu::~DosyaOkuyucu() {}

// Verilen metin dosyasini satir satir okuyarak matrisleri olusturup yonetici listeye ekliyorum.
YoneticiListe* DosyaOkuyucu::listeOlustur(std::string dosyaYolu) {
    // Okunan matrisleri saklamak icin yeni bir yonetici liste olusturdum.
    YoneticiListe* yonetici = new YoneticiListe();

    // Metin dosyasini okuma modunda actim.
    std::ifstream dosya(dosyaYolu);
    if (!dosya.is_open()) {
        // Dosya acilamazsa bos yonetici listeyi dondurdum.
        return yonetici;
    }

    // Her bir satirin metnini tutacak degiskeni tanimladim.
    std::string satirMetni;
    while (std::getline(dosya, satirMetni)) {
        // Bos satirlari atlayarak bir sonraki satira gectim.
        if (satirMetni.empty()) continue;

        // Satirdaki tam sayilari bosluklara gore ayristirmak icin stringstream kullandim.
        std::stringstream ss(satirMetni);
        int satirSayisi = 0;
        int sutunSayisi = 0;

        // Satirin basindaki satir ve sutun boyutlarini okudum.
        if (!(ss >> satirSayisi >> sutunSayisi)) continue;
        if (satirSayisi <= 0 || sutunSayisi <= 0) continue;

        // Yeni bir matris dugumu olusturdum.
        Matris* yeniMatris = new Matris();

        // Boyutlara gore sayilari okuyarak satirlari ve dugumleri olusturdum.
        for (int i = 0; i < satirSayisi; i++) {
            SatirListesi* yeniSatir = new SatirListesi();
            for (int j = 0; j < sutunSayisi; j++) {
                int sayi = 0;
                ss >> sayi;
                // Sayiyi kuyruk isaretcisi uzerinden O(1) surede satira ekledim.
                yeniSatir->elemanEkle(sayi);
            }
            // Tamamlanan satiri kuyruk isaretcisi uzerinden O(1) surede matrise ekledim.
            yeniMatris->satirEkle(yeniSatir);
        }

        // Olusturulan matrisi ortalamasina gore yonetici listeye sirali olarak yerlestirdim.
        yonetici->siraliEkle(yeniMatris);
    }
    dosya.close();
    return yonetici;
}
