/** 
* @file Matris.cpp
* @description Ekrana yazdirma bagimliligi olmadan sadece matris veri yapisini yoneten sinifin kaynak dosyasi.
* @course 1. Ogretim A Grubu
* @assignment 1. Odev
* @date 11.11.2026
* @author Mert Ali Ozbek - mert.ozbek2@ogr.sakarya.edu.tr
*/

#include "Matris.hpp"
#include <cstdlib>

// Kurucu fonksiyonda matrisin satir isaretcilerini, ortalamasini ve satir sayisini sifirliyorum.
Matris::Matris() {
    // Ilk satir isaretcisini bos olarak baslattim.
    this->ilkSatir = nullptr;
    // Son satir kuyruk isaretcisini bos olarak baslattim.
    this->sonSatir = nullptr;
    // Yonetici listedeki sonraki matris isaretcisini bos olarak baslattim.
    this->sonraki = nullptr;
    // Baslangic ortalamasini sifir olarak atadim.
    this->ortalama = 0.0;
    // Onbelleklenmis satir sayisini sifir olarak atadim.
    this->satirSayisi = 0;
}

// Yikici fonksiyonda matrise bagli tum satir listelerini bellekten temizliyorum.
Matris::~Matris() {
    // Ilk satirdan baslayarak tum satirlari dolasmak icin gecici isaretci olusturdum.
    SatirListesi* gecici = this->ilkSatir;
    while (gecici != nullptr) {
        // Silinecek satirin adresini yedekledim.
        SatirListesi* silinecek = gecici;
        // Isaretciyi bir alt satira ilerlettim.
        gecici = gecici->sonraki;
        // Satir listesini bellekten sildim.
        delete silinecek;
    }
    this->ilkSatir = nullptr;
    this->sonSatir = nullptr;
    this->satirSayisi = 0;
}

// Kuyruk isaretcisi (sonSatir) sayesinde dongu kurmadan O(1) surede yeni satir ekliyorum.
void Matris::satirEkle(SatirListesi* yeniSatir) {
    // Eklenecek satir bos ise islem yapmadan donuyorum.
    if (yeniSatir == nullptr) return;

    // Matriste hic satir yoksa ilk ve son satir isaretcilerini yeni satira esitledim.
    if (this->ilkSatir == nullptr) {
        this->ilkSatir = yeniSatir;
        this->sonSatir = yeniSatir;
    } else {
        // Mevcut son satirin altina yeni satiri baglayip sonSatir isaretcisini guncelledim.
        this->sonSatir->sonraki = yeniSatir;
        this->sonSatir = yeniSatir;
    }

    // Onbelleklenmis satir sayisini bir artirdim.
    this->satirSayisi++;
    // Yeni satir eklendikten sonra matrisin ortalamasini guncelledim.
    this->ortalamaHesapla();
}

// Ilk satirda onbelleklenmis eleman sayisini okuyarak matrisin sutun sayisini donduruyorum.
int Matris::sutunSayisiGetir() {
    // Ilk satir mevcutsa eleman sayisini, degilse sifir dondurdum.
    return (this->ilkSatir != nullptr) ? this->ilkSatir->elemanSayisi : 0;
}

// Satirlarin ozyinelemeli toplam metotlarini kullanarak matrisin aritmetik ortalamasini hesapliyorum.
void Matris::ortalamaHesapla() {
    // Toplam degeri ve eleman sayisini sifirladim.
    double toplam = 0.0;
    int elemanAdedi = 0;

    // Tum satirlari dolasarak her satirin toplamini ve onbelleklenmis eleman sayisini ekledim.
    SatirListesi* aktifSatir = this->ilkSatir;
    while (aktifSatir != nullptr) {
        toplam += aktifSatir->satirToplamiBul();
        elemanAdedi += aktifSatir->elemanSayisi;
        aktifSatir = aktifSatir->sonraki;
    }

    // Eleman adedi sifirdan buyukse ortalamayi hesaplayip kaydettim.
    if (elemanAdedi > 0) {
        this->ortalama = toplam / elemanAdedi;
    } else {
        this->ortalama = 0.0;
    }
}

// Onbelleklenmis satir sayisi ile ilk satirin eleman sayisini karsilastirarak kare matris kontrolu yapiyorum.
bool Matris::kareMatrisMi() {
    // Matris bos ise kare matris olmadigini dondurdum.
    if (this->ilkSatir == nullptr || this->satirSayisi <= 0) return false;
    // Satir sayisinin ilk satirdaki eleman sayisina esit olup olmadigini kontrol ettim.
    return (this->satirSayisi == this->ilkSatir->elemanSayisi);
}

// Matrisin icinde hic satir veya sutun elemani kalip kalmadigini kontrol ediyorum.
bool Matris::bosMu() {
    // Ilk satir bos ise veya boyutlar sifirlanmissa matrisin bos oldugunu dondurdum.
    return (this->ilkSatir == nullptr || this->satirSayisi <= 0 || this->ilkSatir->elemanSayisi <= 0);
}

// Matristen rastgele bir satiri silip ilkSatir, sonSatir ve satirSayisi degerlerini guncelliyorum.
void Matris::satirSil() {
    // Matris bos ise silme islemi yapmadan ciktim.
    if (this->bosMu()) return;

    // Silinecek satirin indeksini satir sayisina gore rastgele belirledim.
    int silinecekIndeks = std::rand() % this->satirSayisi;

    // Ilk satir siliniyorsa baslangic isaretcisini bir alt satira kaydirdim.
    if (silinecekIndeks == 0) {
        SatirListesi* silinecek = this->ilkSatir;
        this->ilkSatir = this->ilkSatir->sonraki;
        // Son satir da silindiyse kuyruk isaretcisini bosalttim.
        if (this->ilkSatir == nullptr) {
            this->sonSatir = nullptr;
        }
        delete silinecek;
    } else {
        // Silinecek satirdan bir onceki satiri bulmak icin listede ilerledim.
        SatirListesi* onceki = this->ilkSatir;
        for (int i = 0; i < silinecekIndeks - 1; i++) {
            onceki = onceki->sonraki;
        }
        SatirListesi* silinecek = onceki->sonraki;
        onceki->sonraki = silinecek->sonraki;
        // Silinen satir en son satir ise sonSatir isaretcisini bir ust satira cektim.
        if (silinecek == this->sonSatir) {
            this->sonSatir = onceki;
        }
        delete silinecek;
    }

    // Satir sayisini bir azalttim.
    this->satirSayisi--;

    // Hic satir kalmadiysa tum isaretcileri ve ortalamayi sifirladim.
    if (this->satirSayisi <= 0 || this->ilkSatir == nullptr) {
        this->ilkSatir = nullptr;
        this->sonSatir = nullptr;
        this->satirSayisi = 0;
        this->ortalama = 0.0;
    } else {
        // Kalan elemanlara gore ortalamayi yeniden hesapladim.
        this->ortalamaHesapla();
    }
}

// Matrisin tum satirlarindan rastgele secilen ayni sutun indeksindeki dugumleri siliyorum.
void Matris::sutunSil() {
    // Matris bos ise silme islemi yapmadan ciktim.
    if (this->bosMu()) return;

    // Mevcut sutun sayisina gore rastgele bir sutun indeksi sectim.
    int mevcutSutunSayisi = this->ilkSatir->elemanSayisi;
    int silinecekIndeks = std::rand() % mevcutSutunSayisi;

    // Her satirdan ayni sutun indeksindeki dugumu sildim.
    SatirListesi* aktifSatir = this->ilkSatir;
    while (aktifSatir != nullptr) {
        aktifSatir->sutunSil(silinecekIndeks);
        aktifSatir = aktifSatir->sonraki;
    }

    // Son sutun da silindiyse bos kalan satir listelerini temizleyip isaretcileri sifirladim.
    if (this->ilkSatir == nullptr || this->ilkSatir->elemanSayisi <= 0) {
        SatirListesi* gecici = this->ilkSatir;
        while (gecici != nullptr) {
            SatirListesi* silinecek = gecici;
            gecici = gecici->sonraki;
            delete silinecek;
        }
        this->ilkSatir = nullptr;
        this->sonSatir = nullptr;
        this->satirSayisi = 0;
        this->ortalama = 0.0;
    } else {
        // Kalan elemanlara gore ortalamayi yeniden hesapladim.
        this->ortalamaHesapla();
    }
}

// Kare matris sartini saglayan matrislerde ana ve yedek kosegen elemanlarini yer degistiriyorum.
void Matris::degistir() {
    // Matris kare degilse hicbir degisiklik yapmadan fonksiyondan ciktim.
    if (!this->kareMatrisMi()) return;

    // Her satirda ana kosegen ile yedek kosegen indekslerindeki dugumleri takas ettim.
    int sutunSayisi = this->ilkSatir->elemanSayisi;
    SatirListesi* aktifSatir = this->ilkSatir;
    int satirIndeksi = 0;
    while (aktifSatir != nullptr) {
        aktifSatir->sutunDegistir(satirIndeksi, sutunSayisi - 1 - satirIndeksi);
        aktifSatir = aktifSatir->sonraki;
        satirIndeksi++;
    }

    // Degisim sonrasi matrisin ortalamasini guncelledim.
    this->ortalamaHesapla();
}
