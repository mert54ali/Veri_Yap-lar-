/** 
* @file SatirListesi.cpp
* @description Kuyruk isaretcisi ve ozyinelemeli metotlar iceren satir listesi sinifinin kaynak dosyasi.
* @course 1. Ogretim A Grubu
* @assignment 1. Odev
* @date 07.11.2026
* @author Mert Ali Ozbek - mert.ozbek2@ogr.sakarya.edu.tr
*/

#include "SatirListesi.hpp"

// Kurucu fonksiyonda baslangic, kuyruk ve sonraki isaretcileri ile eleman sayisini sifirliyorum.
SatirListesi::SatirListesi() {
    // Ilk dugum isaretcisini bos olarak atadim.
    this->ilk = nullptr;
    // Son dugum isaretcisini bos olarak atadim.
    this->son = nullptr;
    // Sonraki satir isaretcisini bos olarak atadim.
    this->sonraki = nullptr;
    // Satirdaki eleman sayisini sifir olarak baslattim.
    this->elemanSayisi = 0;
}

// Yikici fonksiyonda ozyinelemeli temizleme metodunu cagirarak tum dugumleri bellekten siliyorum.
SatirListesi::~SatirListesi() {
    // Ilk dugumden baslayarak tum satiri ozyinelemeli olarak temizledim.
    this->temizleOzyinelemeli(this->ilk);
    // Baslangic ve kuyruk isaretcilerini guvenlik icin bosalttim.
    this->ilk = nullptr;
    this->son = nullptr;
    this->elemanSayisi = 0;
}

// Satirdaki dugumleri sondan basa dogru ozyinelemeli olarak bellekten temizliyorum.
void SatirListesi::temizleOzyinelemeli(Dugum* dugum) {
    // Dugum isaretcisi bos ise ozyinelemeyi sonlandirdim.
    if (dugum == nullptr) return;
    // Once bir sonraki dugum icin fonksiyonu ozyinelemeli olarak cagirdim.
    this->temizleOzyinelemeli(dugum->sonraki);
    // Mevcut dugumu dinamik bellekten sildim.
    delete dugum;
}

// Satirdaki dugumlerin veri toplamini ozyinelemeli olarak hesapliyorum.
int SatirListesi::toplamBulOzyinelemeli(Dugum* dugum) {
    // Dugum bos ise toplama islemi icin sifir dondurdum.
    if (dugum == nullptr) return 0;
    // Mevcut dugumun degeri ile kalan dugumlerin toplamini ozyinelemeli olarak topladim.
    return dugum->veri + this->toplamBulOzyinelemeli(dugum->sonraki);
}

// Kuyruk isaretcisini kullanarak dongu kurmadan satirin sonuna yeni dugum ekliyorum.
void SatirListesi::elemanEkle(int veri) {
    // Eklenecek sayi icin yeni bir dugum nesnesi olusturdum.
    Dugum* yeniDugum = new Dugum(veri);

    // Satir bos ise ilk ve son isaretcileri yeni dugume esitledim.
    if (this->ilk == nullptr) {
        this->ilk = yeniDugum;
        this->son = yeniDugum;
    } else {
        // Kuyruk isaretcisinin sonrasina yeni dugumu baglayip kuyrugu guncelledim.
        this->son->sonraki = yeniDugum;
        this->son = yeniDugum;
    }

    // Satirdaki onbelleklenmis eleman sayisini bir artirdim.
    this->elemanSayisi++;
}

// Verilen sutun indeksindeki dugumu koparip kuyruk isaretcisini ve eleman sayisini guncelliyorum.
void SatirListesi::sutunSil(int indeks) {
    // Liste bos ise veya indeks sinirlar disindaysa islem yapmadan donuyorum.
    if (this->ilk == nullptr || indeks < 0 || indeks >= this->elemanSayisi) return;

    // Ilk dugum siliniyorsa baslangic isaretcisini bir sonraki dugume kaydiriyorum.
    if (indeks == 0) {
        Dugum* silinecek = this->ilk;
        this->ilk = this->ilk->sonraki;
        // Satirda hic dugum kalmadiysa kuyruk isaretcisini de bosalttim.
        if (this->ilk == nullptr) {
            this->son = nullptr;
        }
        delete silinecek;
    } else {
        // Silinecek dugumden bir onceki dugume ulasmak icin ilerledim.
        Dugum* onceki = this->ilk;
        for (int i = 0; i < indeks - 1; i++) {
            onceki = onceki->sonraki;
        }
        Dugum* silinecek = onceki->sonraki;
        onceki->sonraki = silinecek->sonraki;
        // Silinen dugum son dugum ise kuyruk isaretcisini bir onceki dugume cektim.
        if (silinecek == this->son) {
            this->son = onceki;
        }
        delete silinecek;
    }

    // Satirdaki eleman sayisini bir azalttim.
    this->elemanSayisi--;
}

// Verilen sutun indeksindeki dugumun adresini bulup donduruyorum.
Dugum* SatirListesi::dugumGetir(int indeks) {
    // Indeks gecersizse bos isaretci dondurdum.
    if (indeks < 0 || indeks >= this->elemanSayisi) return nullptr;

    // Ilk dugumden baslayarak hedef indekse kadar ilerledim.
    Dugum* gecici = this->ilk;
    for (int i = 0; i < indeks && gecici != nullptr; i++) {
        gecici = gecici->sonraki;
    }
    // Hedef dugumun adresini dondurdum.
    return gecici;
}

// Belirtilen iki sutun indeksindeki dugumlerin verilerini yer degistiriyorum.
void SatirListesi::sutunDegistir(int indeks1, int indeks2) {
    // Indeksler ayni ise degisim yapmadan ciktim.
    if (indeks1 == indeks2) return;

    // Ilgili indekslerdeki dugumlerin adreslerini aldim.
    Dugum* dugum1 = this->dugumGetir(indeks1);
    Dugum* dugum2 = this->dugumGetir(indeks2);

    // Her iki dugum de mevcutsa iclerindeki sayilari takas ettim.
    if (dugum1 != nullptr && dugum2 != nullptr) {
        int geciciVeri = dugum1->veri;
        dugum1->veri = dugum2->veri;
        dugum2->veri = geciciVeri;
    }
}

// Satirdaki tum dugumlerin toplamini ozyinelemeli yardimci metot ile hesaplayip donduruyorum.
int SatirListesi::satirToplamiBul() {
    // Ilk dugumden baslayarak ozyinelemeli toplam fonksiyonunu cagirdim.
    return this->toplamBulOzyinelemeli(this->ilk);
}
