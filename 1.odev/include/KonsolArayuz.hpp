/** 
* @file KonsolArayuz.hpp
* @description Kayan pencere sayfalandirmasi ve konsol etkilesimlerini yoneten arayuz sinifinin baslik dosyasi.
* @course 1. Ogretim A Grubu
* @assignment 1. Odev
* @date 20.11.2026
* @author Mert Ali Ozbek - mert.ozbek2@ogr.sakarya.edu.tr
*/

#ifndef KONSOLARAYUZ_HPP
#define KONSOLARAYUZ_HPP

#include <string>
#include "YoneticiListe.hpp"
#include "RastgeleUretici.hpp"

class KonsolArayuz {
private:
    
    YoneticiListe* anaListe;
    // Q ve E tuslariyla rastgele matris ureten nesneyi tanimladim.
    RastgeleUretici uretici;
    // Kullanicinin uzerinde bulundugu secili matris isaretcisini tanimladim.
    Matris* aktifMatris;
    // 5'li sayfalandirma penceresinin ilk matrisini gosteren isaretciyi tanimladim.
    Matris* sayfaBasi;
    // Aktif matrisin mevcut 5'li sayfa icindeki konumunu (0-4) tutan degiskeni tanimladim.
    int sayfaIciKonum;

    void anaMenuCiz();
    void matrisDetayCiz();
    
    // S tusuna basildiginda aktif matrisi ve kayan pencereyi ileri tasiyan fonksiyonu bildirdim.
    void ileriGit();
    // W tusuna basildiginda aktif matrisi ve kayan pencereyi geri tasiyan fonksiyonu bildirdim.
    void geriGit();
    // Q tusuna basildiginda aktif matrisin onune rastgele matris ekleyen fonksiyonu bildirdim.
    void oneMatrisEkle();
    // E tusuna basildiginda aktif matrisin arkasina rastgele matris ekleyen fonksiyonu bildirdim.
    void arkayaMatrisEkle();
    // F tusuna basildiginda kare matris kontrolu yapip alt menuyu yoneten fonksiyonu bildirdim.
    void altMenuyeGir();
    // Alt menude C tusuna basildiginda satir silme ve bos matris kontrolu yapan fonksiyonu bildirdim.
    void satirSilIslemi(bool& altMenudeMi);
    // Alt menude Z tusuna basildiginda sutun silme ve bos matris kontrolu yapan fonksiyonu bildirdim.
    void sutunSilIslemi(bool& altMenudeMi);
    // Alt menude V tusuna basildiginda kare matris kontrolu ile kosegen degistiren fonksiyonu bildirdim.
    void degistirIslemi();
    // Ekleme, silme ve siralama sonrasi sayfaBasi isaretcisini aktif matrise gore esitleyen fonksiyonu bildirdim.
    void pencereyiEsitle();

public:
    // Verilen dosya yolundaki matrisleri yukleyerek arayuzu hazirlayan kurucu fonksiyonu bildirdim.
    KonsolArayuz(std::string dosyaYolu);
    // Arayuz kapandiginda yonetici listeyi bellekten temizleyen yikici fonksiyonu bildirdim.
    ~KonsolArayuz();

    void baslat();
};

#endif
