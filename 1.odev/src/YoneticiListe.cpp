/**
 * @file YoneticiListe.cpp
 * @description Cift isaretci (pointer-to-pointer) yaklasimiyla matris listesini yoneten sinifin kaynak dosyasi.
 * @course 1. Ogretim A Grubu
 * @assignment 1. Odev
 * @date 14.11.2026
 * @author Mert Ali Ozbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#include "YoneticiListe.hpp"

// Kurucu fonksiyonda yonetici listenin baslangic isaretcisini bos olarak atiyorum.
YoneticiListe::YoneticiListe()
{
    // Ilk matris isaretcisini nullptr olarak baslattim.
    this->ilk = nullptr;
}

// Yikici fonksiyonda yonetici listedeki tum matris dugumlerini bellekten temizliyorum.
YoneticiListe::~YoneticiListe()
{
    // Listeyi bastan sona taramak icin gecici bir isaretci tanimladim.
    Matris *gecici = this->ilk;
    while (gecici != nullptr)
    {
        // Silinecek matrisin adresini yedekledim.
        Matris *silinecek = gecici;
        // Isaretciyi bir sonraki matrise ilerlettim.
        gecici = gecici->sonraki;
        // Matris dugumunu bellekten sildim.
        delete silinecek;
    }
    this->ilk = nullptr;
}

// Cift isaretci teknigiyle basa, araya ve sona sirali ekleme islemini tek akista gerceklestiriyorum.
void YoneticiListe::siraliEkle(Matris *yeniMatris)
{
    // Eklenecek matris bos ise islem yapmadan donuyorum.
    if (yeniMatris == nullptr)
        return;

    // Baslangic isaretcisinin adresini tutan bir cift isaretci tanimladim.
    Matris **dolas = &this->ilk;
    while (*dolas != nullptr && (*dolas)->ortalama <= yeniMatris->ortalama)
    {
        // Yeni matrisin ortalamasindan kucuk veya esit olan dugumlerin sonraki adresine ilerledim.
        dolas = &((*dolas)->sonraki);
    }

    // Yeni matrisi bulunan konuma cift isaretci uzerinden bagladim.
    yeniMatris->sonraki = *dolas;
    *dolas = yeniMatris;
}

// Cift isaretci kullanarak aktif matrisin hemen onune yeni matrisi tek akista bagliyorum.
void YoneticiListe::oneEkle(Matris *aktifMatris, Matris *yeniMatris)
{
    // Yeni matris bos ise islem yapmadan donuyorum.
    if (yeniMatris == nullptr)
        return;

    // Aktif matrisi gosteren isaretcinin adresini bulmak icin cift isaretci kullandim.
    Matris **dolas = &this->ilk;
    while (*dolas != nullptr && *dolas != aktifMatris)
    {
        // Aktif matrise ulasana kadar baglanti isaretcilerinin adresi uzerinden ilerledim.
        dolas = &((*dolas)->sonraki);
    }

    // Yeni matrisi aktif matrisin onune bagladim.
    yeniMatris->sonraki = *dolas;
    *dolas = yeniMatris;
}

// Aktif matrisin hemen sonrasina yeni uretilen matrisi bagliyorum.
void YoneticiListe::arkayaEkle(Matris *aktifMatris, Matris *yeniMatris)
{
    // Yeni matris bos ise islem yapmadan donuyorum.
    if (yeniMatris == nullptr)
        return;

    // Liste bos ise yeni matrisi ilk dugum olarak atadim.
    if (this->ilk == nullptr)
    {
        this->ilk = yeniMatris;
        return;
    }

    // Aktif matris gecerliyse yeni matrisi aktif matrisin hemen sonrasina bagladim.
    if (aktifMatris != nullptr)
    {
        yeniMatris->sonraki = aktifMatris->sonraki;
        aktifMatris->sonraki = yeniMatris;
    }
}

// Cift isaretci kullanarak aktif matrisi listeden cikarip bellekten siliyorum.
void YoneticiListe::matrisSil(Matris *&aktifMatris)
{
    // Liste veya aktif matris bos ise islem yapmadan donuyorum.
    if (this->ilk == nullptr || aktifMatris == nullptr)
        return;

    // Silinecek matrisi gosteren isaretcinin adresini bulmak icin cift isaretci tanimladim.
    Matris **dolas = &this->ilk;
    Matris *onceki = nullptr;
    while (*dolas != nullptr && *dolas != aktifMatris)
    {
        // Son dugum silinirse geri cekilebilmek icin bir onceki dugumu kaydettim.
        onceki = *dolas;
        dolas = &((*dolas)->sonraki);
    }

    // Hedef matris bulunduysa baglantiyi koparip aktif matrisi guvenli bir dugume cekiyorum.
    if (*dolas == aktifMatris)
    {
        Matris *silinecek = *dolas;
        *dolas = silinecek->sonraki;
        if (*dolas != nullptr)
        {
            aktifMatris = *dolas;
        }
        else
        {
            aktifMatris = onceki;
        }
        delete silinecek;
    }
}

// Listedeki tum matris dugumlerini guncel ortalamalarina gore yeniden siraliyorum.
void YoneticiListe::listeyiSirala()
{
    // Listede en fazla bir dugum varsa siralama yapmadan donuyorum.
    if (this->ilk == nullptr || this->ilk->sonraki == nullptr)
        return;

    // Mevcut listeyi gecici isaretciye alip ana liste baslangicini bosalttim.
    Matris *eskiListe = this->ilk;
    this->ilk = nullptr;

    // Her bir matris dugumunu siraliEkle fonksiyonuyla yeni konumuna yerlestirdim.
    while (eskiListe != nullptr)
    {
        Matris *siradaki = eskiListe->sonraki;
        eskiListe->sonraki = nullptr;
        this->siraliEkle(eskiListe);
        eskiListe = siradaki;
    }
}
