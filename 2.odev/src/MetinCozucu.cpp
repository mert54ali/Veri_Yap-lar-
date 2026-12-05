/**
 * @file        MetinCozucu.cpp
 * @description Data.txt dosyasını okuyup ağaç tabanlı çözümleme ile cümle oluşturan sınıfın kaynak dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        04.12.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#include <fstream>
#include "MetinCozucu.hpp"

// Bellek şişmesin diye temsil sayısını aldıktan hemen sonra satır ağacını temizliyorum.
void MetinCozucu::satiriIsle(SatirAramaAgaci*& aktifAgac, Kelime*& aktifKelime, Cumle& hedefCumle) {
    if (aktifAgac == nullptr) {
        return;
    }

    int temsilSayisi = aktifAgac->temsilSayisiHesapla();
    delete aktifAgac;
    aktifAgac = nullptr;

    // 32 geldiğinde boşluk kabul edip doluysa kelimeyi cümleye aktarıyorum, yoksa harfe çeviriyorum.
    if (temsilSayisi == 32) {
        if (!aktifKelime->bosMu()) {
            hedefCumle.kelimeEkle(aktifKelime);
            aktifKelime = new Kelime();
        }
    } else {
        char harf = static_cast<char>(65 + (temsilSayisi % 26));
        aktifKelime->karakterEkle(harf);
    }
}

// Çok uzun satırlarda taşma olmasın diye dosyayı 64 KB'lık sabit tamponla parça parça okuyup rakamları ayıklıyorum.
bool MetinCozucu::dosyayiCoz(const char* dosyaYolu, Cumle& hedefCumle) {
    if (dosyaYolu == nullptr) {
        return false;
    }

    std::ifstream dosya(dosyaYolu, std::ios::binary);
    if (!dosya.is_open()) {
        return false;
    }

    char tampon[65536];
    SatirAramaAgaci* aktifAgac = nullptr;
    Kelime* aktifKelime = new Kelime();

    int okunanSayi = 0;
    bool sayiOkunuyor = false;

    while (dosya.read(tampon, sizeof(tampon)) || dosya.gcount() > 0) {
        std::streamsize okunanBayt = dosya.gcount();
        for (std::streamsize i = 0; i < okunanBayt; i++) {
            char ch = tampon[i];
            if (ch >= '0' && ch <= '9') {
                okunanSayi = okunanSayi * 10 + (ch - '0');
                sayiOkunuyor = true;
            } else {
                if (sayiOkunuyor) {
                    if (aktifAgac == nullptr) {
                        aktifAgac = new SatirAramaAgaci();
                    }
                    aktifAgac->ekle(okunanSayi);
                    okunanSayi = 0;
                    sayiOkunuyor = false;
                }

                if (ch == '\n' && aktifAgac != nullptr) {
                    satiriIsle(aktifAgac, aktifKelime, hedefCumle);
                }
            }
        }
    }

    // Dosyanın son satırında yeni satır karakteri yoksa bekleyen son sayıyı ve satırı burada işliyorum.
    if (sayiOkunuyor) {
        if (aktifAgac == nullptr) {
            aktifAgac = new SatirAramaAgaci();
        }
        aktifAgac->ekle(okunanSayi);
        okunanSayi = 0;
        sayiOkunuyor = false;
    }

    if (aktifAgac != nullptr) {
        satiriIsle(aktifAgac, aktifKelime, hedefCumle);
    }

    // Elde kalan son kelime doluysa cümleye ekliyorum, boşsa bellek sızıntısı olmasın diye siliyorum.
    if (!aktifKelime->bosMu()) {
        hedefCumle.kelimeEkle(aktifKelime);
    } else {
        delete aktifKelime;
    }
    aktifKelime = nullptr;

    dosya.close();
    return true;
}
