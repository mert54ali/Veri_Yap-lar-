/** 
* @file main.cpp
* @description Konsol arayuz nesnesini olusturup programi baslatan ana giris dosyasi.
* @course 1. Ogretim A Grubu
* @assignment 1. Odev
* @date 22.11.2026
* @author Mert Ali Ozbek - mert.ozbek2@ogr.sakarya.edu.tr
*/

#include "KonsolArayuz.hpp"

int main() {
    // Matris dosyasini okuyup menuleri yonetecek arayuz nesnesini olusturdum.
    KonsolArayuz arayuz("matrisler.txt");
    
    arayuz.baslat();
    return 0;
}
