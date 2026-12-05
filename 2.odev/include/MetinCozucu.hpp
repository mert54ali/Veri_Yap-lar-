/**
 * @file        MetinCozucu.hpp
 * @description Data.txt dosyasını okuyup ağaç tabanlı çözümleme ile cümle oluşturan sınıfın başlık dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        04.12.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#ifndef METINCOZUCU_HPP
#define METINCOZUCU_HPP

#include "Cumle.hpp"
#include "Kelime.hpp"
#include "SatirAramaAgaci.hpp"

class MetinCozucu {
private:
    void satiriIsle(SatirAramaAgaci*& aktifAgac, Kelime*& aktifKelime, Cumle& hedefCumle);

public:
    bool dosyayiCoz(const char* dosyaYolu, Cumle& hedefCumle);
};

#endif
