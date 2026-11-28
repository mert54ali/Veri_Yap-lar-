/** 
* @file KonsolArayuz.cpp
* @description Konsol cizimlerini, switch-case menu akisini ve kayan pencere sayfalandirmasini iceren kaynak dosyasi.
* @course 1. Ogretim A Grubu
* @assignment 1. Odev
* @date 21.11.2026
* @author Mert Ali Ozbek - mert.ozbek2@ogr.sakarya.edu.tr
*/

#include "KonsolArayuz.hpp"
#include "DosyaOkuyucu.hpp"
#include <iostream>
#include <iomanip>
#include <conio.h>
#include <cstdlib>

using namespace std;

// Kurucu fonksiyonda dosyadan matrisleri okuyup kayan pencere isaretcilerini baslatiyorum.
KonsolArayuz::KonsolArayuz(std::string dosyaYolu) {
    // Dosya okuyucu yardimiyla matrisleri yonetici listeye yukledim.
    DosyaOkuyucu okuyucu;
    this->anaListe = okuyucu.listeOlustur(dosyaYolu);
    // Baslangicta aktif matrisi ve sayfa basini listenin ilk dugumune ayarladim.
    this->aktifMatris = this->anaListe->ilk;
    this->sayfaBasi = this->anaListe->ilk;
    this->sayfaIciKonum = 0;
}

// Yikici fonksiyonda yonetici listeyi silerek ayrilan tum dinamik bellegi serbest birakiyorum.
KonsolArayuz::~KonsolArayuz() {
    // Yonetici liste nesnesini bellekten sildim.
    delete this->anaListe;
    this->anaListe = nullptr;
    this->aktifMatris = nullptr;
    this->sayfaBasi = nullptr;
}

// Ekleme, silme veya yeniden siralama sonrasinda sayfaBasi isaretcisini aktif matrise gore esitliyorum.
void KonsolArayuz::pencereyiEsitle() {
    // Liste bos ise tüm pencere isaretcilerini sifirladim.
    if (this->anaListe == nullptr || this->anaListe->ilk == nullptr) {
        this->aktifMatris = nullptr;
        this->sayfaBasi = nullptr;
        this->sayfaIciKonum = 0;
        return;
    }

    // Aktif matris bos ise listenin ilk dugumunu aktif olarak sectim.
    if (this->aktifMatris == nullptr) {
        this->aktifMatris = this->anaListe->ilk;
    }

    // Listenin basindan aktif matrise kadar ilerleyerek 5'li pencere baslangicini belirledim.
    this->sayfaBasi = this->anaListe->ilk;
    this->sayfaIciKonum = 0;
    Matris* gecici = this->anaListe->ilk;

    while (gecici != nullptr && gecici != this->aktifMatris) {
        gecici = gecici->sonraki;
        this->sayfaIciKonum++;
        // Her 5 dugumde bir sayfaBasi isaretcisini yeni sayfanin ilk dugumune kaydirdim.
        if (this->sayfaIciKonum == 5) {
            this->sayfaBasi = gecici;
            this->sayfaIciKonum = 0;
        }
    }
}

// Kayan pencere isaretcisi (sayfaBasi) uzerinden mevcut sayfadaki en fazla 5 matrisi ekrana ciziyorum.
void KonsolArayuz::anaMenuCiz() {
    // Konsol ekranini temizleyip ana basligi yazdirdim.
    system("cls");
    cout << "--- MATRIS YONETIM SISTEMI ---\n" << endl;

    // Liste bos ise bilgilendirme mesaji gosterdim.
    if (this->anaListe->ilk == nullptr || this->sayfaBasi == nullptr) {
        cout << "Listede gosterilecek matris bulunmamaktadir." << endl;
        cout << "\n[W] Geri - [S] Ileri - [Q] One Ekle - [E] Arkaya Ekle - [F] Icine Gir - [X] Cikis" << endl;
        cout << "Seciminiz: ";
        return;
    }

    // Sayfa basindan baslayarak ekranda gosterilecek en fazla 5 matrisi diziye aldim.
    Matris* ekrandakiler[5];
    int gosterilecekSayi = 0;
    Matris* iter = this->sayfaBasi;
    while (iter != nullptr && gosterilecekSayi < 5) {
        ekrandakiler[gosterilecekSayi] = iter;
        gosterilecekSayi++;
        iter = iter->sonraki;
    }

    // Kutularin ust kenarligini ve secili matris isaretini cizdim.
    for (int i = 0; i < gosterilecekSayi; i++) {
        if (ekrandakiler[i] == this->aktifMatris) cout << " vvvvvvvvvvvvvvvv ";
        else cout << " ---------------- ";
    }
    cout << endl;

    // Matris dugumlerinin kendi bellek adreslerini yazdirdim.
    for (int i = 0; i < gosterilecekSayi; i++) {
        cout << " | " << setw(12) << left << ekrandakiler[i] << " | ";
    }
    cout << endl;

    // Ust ayirici cizgiyi yazdirdim.
    for (int i = 0; i < gosterilecekSayi; i++) {
        cout << " |--------------| ";
    }
    cout << endl;

    // Matrislerin ortalama degerlerini iki ondalik basamakla yazdirdim.
    for (int i = 0; i < gosterilecekSayi; i++) {
        cout << " | " << setw(12) << left << fixed << setprecision(2) << ekrandakiler[i]->ortalama << " | ";
    }
    cout << endl;

    // Alt ayirici cizgiyi yazdirdim.
    for (int i = 0; i < gosterilecekSayi; i++) {
        cout << " |--------------| ";
    }
    cout << endl;

    // Matrislerin gosterdigi bir sonraki dugum adreslerini yazdirdim.
    for (int i = 0; i < gosterilecekSayi; i++) {
        cout << " | " << setw(12) << left << ekrandakiler[i]->sonraki << " | ";
    }
    cout << endl;

    // Kutularin alt kenarligini ve secili matris isaretini cizdim.
    for (int i = 0; i < gosterilecekSayi; i++) {
        if (ekrandakiler[i] == this->aktifMatris) cout << " ^^^^^^^^^^^^^^^^ ";
        else cout << " ---------------- ";
    }
    cout << endl << endl;

    // Kullaniciya ana menu tus seceneklerini gosterdim.
    cout << "\n[W] Geri - [S] Ileri - [Q] One Ekle - [E] Arkaya Ekle - [F] Icine Gir - [X] Cikis" << endl;
    cout << "Seciminiz: ";
}

// Aktif matrisin boyutlarini, ortalamasini ve icindeki sayilari tablo halinde ekrana yazdiriyorum.
void KonsolArayuz::matrisDetayCiz() {
    // Aktif matris bos ise cizim yapmadan donuyorum.
    if (this->aktifMatris == nullptr) return;

    // Onbelleklenmis boyutlari ve ortalamayi tablonun ustunde yazdirdim.
    cout << "Boyut: " << this->aktifMatris->satirSayisi << "x" << this->aktifMatris->sutunSayisiGetir()
         << " | Ortalama: " << fixed << setprecision(2) << this->aktifMatris->ortalama << endl << endl;

    // Satirlari ve dugumleri dolasarak matris elemanlarini hizali sekilde ekrana yazdirdim.
    SatirListesi* aktifSatir = this->aktifMatris->ilkSatir;
    while (aktifSatir != nullptr) {
        Dugum* aktifDugum = aktifSatir->ilk;
        while (aktifDugum != nullptr) {
            cout << setw(4) << aktifDugum->veri << " ";
            aktifDugum = aktifDugum->sonraki;
        }
        cout << endl;
        aktifSatir = aktifSatir->sonraki;
    }
}

// S tusuna basildiginda aktif matrisi ilerletip sayfa sinirinda sayfaBasi isaretcisini kaydiriyorum.
void KonsolArayuz::ileriGit() {
    // Son dugumdeysek veya aktif matris yoksa islem yapmadan donuyorum.
    if (this->aktifMatris == nullptr || this->aktifMatris->sonraki == nullptr) return;

    // Aktif matrisi bir sonraki dugume tasidim.
    this->aktifMatris = this->aktifMatris->sonraki;

    // Sayfanin son elemanindan ileri gecildiyse sayfaBasi isaretcisini yeni sayfanin basina kaydirdim.
    if (this->sayfaIciKonum == 4) {
        this->sayfaBasi = this->aktifMatris;
        this->sayfaIciKonum = 0;
    } else {
        this->sayfaIciKonum++;
    }
}

// W tusuna basildiginda aktif matrisi bir onceki dugume cekip sayfa sinirinda pencereyi geri kaydiriyorum.
void KonsolArayuz::geriGit() {
    // Listenin en basindaysak veya aktif matris yoksa islem yapmadan donuyorum.
    if (this->aktifMatris == nullptr || this->aktifMatris == this->anaListe->ilk) return;

    // Aktif matristen bir onceki dugumu bulmak icin listede ilerledim.
    Matris* onceki = this->anaListe->ilk;
    while (onceki->sonraki != this->aktifMatris && onceki->sonraki != nullptr) {
        onceki = onceki->sonraki;
    }
    this->aktifMatris = onceki;

    // Sayfanin ilk elemanindan geriye gecildiyse sayfaBasi isaretcisini 5 adim geriye cekecek sekilde esitledim.
    if (this->sayfaIciKonum == 0) {
        this->pencereyiEsitle();
    } else {
        this->sayfaIciKonum--;
    }
}

// Q tusuna basildiginda Fisher-Yates ile yeni matris uretip aktif matrisin onune ekliyorum.
void KonsolArayuz::oneMatrisEkle() {
    // Rastgele ureticiden yeni bir matris aldim.
    Matris* yeniMatris = this->uretici.matrisUret();
    // Cift isaretcili oneEkle fonksiyonuyla aktif matrisin onune bagladim.
    this->anaListe->oneEkle(this->aktifMatris, yeniMatris);
    // Liste onceden bossa yeni matrisi aktif matris yaptim.
    if (this->aktifMatris == nullptr) {
        this->aktifMatris = this->anaListe->ilk;
    }
    // Ekleme sonrasi kayan pencere konumunu guncelledim.
    this->pencereyiEsitle();
}

// E tusuna basildiginda Fisher-Yates ile yeni matris uretip aktif matrisin arkasina ekliyorum.
void KonsolArayuz::arkayaMatrisEkle() {
    // Rastgele ureticiden yeni bir matris aldim.
    Matris* yeniMatris = this->uretici.matrisUret();
    // Aktif matrisin hemen sonrasina yeni matrisi bagladim.
    this->anaListe->arkayaEkle(this->aktifMatris, yeniMatris);
    // Liste onceden bossa yeni matrisi aktif matris yaptim.
    if (this->aktifMatris == nullptr) {
        this->aktifMatris = this->anaListe->ilk;
    }
    // Ekleme sonrasi kayan pencere konumunu guncelledim.
    this->pencereyiEsitle();
}

// Alt menude C tusuna basildiginda rastgele bir satir silip matris bosaldiysa listeden kaldiriyorum.
void KonsolArayuz::satirSilIslemi(bool& altMenudeMi) {
    // Aktif matristen rastgele bir satiri sildim.
    this->aktifMatris->satirSil();
    // Matriste hic satir kalmadiysa matrisi yonetici listeden silip ana menuye donuyorum.
    if (this->aktifMatris->bosMu()) {
        this->anaListe->matrisSil(this->aktifMatris);
        this->pencereyiEsitle();
        altMenudeMi = false;
    }
}

// Alt menude Z tusuna basildiginda rastgele bir sutun silip matris bosaldiysa listeden kaldiriyorum.
void KonsolArayuz::sutunSilIslemi(bool& altMenudeMi) {
    // Aktif matristen rastgele bir sutunu sildim.
    this->aktifMatris->sutunSil();
    // Matriste hic eleman kalmadiysa matrisi yonetici listeden silip ana menuye donuyorum.
    if (this->aktifMatris->bosMu()) {
        this->anaListe->matrisSil(this->aktifMatris);
        this->pencereyiEsitle();
        altMenudeMi = false;
    }
}

// Alt menude V tusuna basildiginda kare matris kontrolu yaparak kosegenleri yer degistiriyorum.
void KonsolArayuz::degistirIslemi() {
    // Onbelleklenmis boyutlar uzerinden matris kare degilse hata mesaji yazdirip tus bekliyorum.
    if (!this->aktifMatris->kareMatrisMi()) {
        cout << "\nHata: Kare matris degildir, baska bir islem yapilamaz!" << endl;
        cout << "Devam etmek icin bir tusa basiniz...";
        _getch();
    } else {
        // Matris kare ise kosegen elemanlarini yer degistirdim.
        this->aktifMatris->degistir();
    }
}

// F tusuna basildiginda onbelleklenmis boyutlarla erken kare matris kontrolu yapip alt menuyu aciyorum.
void KonsolArayuz::altMenuyeGir() {
    // Aktif matris veya ilk satiri bos ise islem yapmadan donuyorum.
    if (this->aktifMatris == nullptr || this->aktifMatris->ilkSatir == nullptr) return;

    // Onbelleklenmis satirSayisi ve ilkSatir->elemanSayisi uzerinden kare matris kontrolu yaptim.
    if (!this->aktifMatris->kareMatrisMi()) {
        system("cls");
        cout << "--- MATRIS DETAYI (ALT MENU) ---\n" << endl;
        this->matrisDetayCiz();
        cout << "\nHata: Kare matris degildir, baska bir islem yapilamaz!" << endl;
        _getch();
        return;
    }

    // Kare matris ise switch-case yapisiyla alt menu dongusunu calistirdim.
    bool altMenudeMi = true;
    while (altMenudeMi) {
        system("cls");
        cout << "--- MATRIS DETAYI (ALT MENU) ---\n" << endl;
        this->matrisDetayCiz();
        cout << "\n[C] Satir Sil - [Z] Sutun Sil - [V] Degistir - [X] Ana Menuye Don" << endl;
        cout << "Seciminiz: ";

        char altSecim = _getch();
        switch (altSecim) {
            case 'c':
            case 'C':
                this->satirSilIslemi(altMenudeMi);
                break;
            case 'z':
            case 'Z':
                this->sutunSilIslemi(altMenudeMi);
                break;
            case 'v':
            case 'V':
                this->degistirIslemi();
                break;
            case 'x':
            case 'X':
                altMenudeMi = false;
                break;
            default:
                break;
        }
    }

    // Alt menuden cikildiginda listeyi yeni ortalamalara gore siralayip kayan pencereyi esitledim.
    this->anaListe->listeyiSirala();
    this->pencereyiEsitle();
}

// Ana menu dongusunu switch-case yapisiyla calistirarak kullanici komutlarini yonetiyorum.
void KonsolArayuz::baslat() {
    // Dosyadan hic matris okunamadiysa uyari verip ciktim.
    if (this->anaListe->ilk == nullptr) {
        cout << "Dosyada okunacak matris bulunamadi!" << endl;
        return;
    }

    // Kullanici X tusuna basana kadar ana menuyu calistirdim.
    bool calisiyor = true;
    while (calisiyor) {
        this->anaMenuCiz();
        char secim = _getch();

        switch (secim) {
            case 'w':
            case 'W':
                this->geriGit();
                break;
            case 's':
            case 'S':
                this->ileriGit();
                break;
            case 'q':
            case 'Q':
                this->oneMatrisEkle();
                break;
            case 'e':
            case 'E':
                this->arkayaMatrisEkle();
                break;
            case 'f':
            case 'F':
                this->altMenuyeGir();
                break;
            case 'x':
            case 'X':
                calisiyor = false;
                break;
            default:
                break;
        }
    }
    system("cls");
    cout << "Programdan cikildi." << endl;
}
