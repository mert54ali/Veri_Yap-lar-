/**
 * @file        main.cpp
 * @description Data.txt dosyasındaki şifreli mesajı ağaç yapılarıyla çözüp ekrana yazdıran ana program
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        04.12.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#include <iostream>
#include "Cumle.hpp"
#include "MetinCozucu.hpp"

int main() {
    Cumle cumle;
    MetinCozucu cozucu;

    // Data.txt dosyasını çözüp elde edilen kelimeleri cümle yapısında topluyorum.
    if (!cozucu.dosyayiCoz("Data.txt", cumle)) {
        std::cout << "Data.txt dosyasi acilamadi!" << std::endl;
        return 1;
    }

    std::cout << "Dosyadaki Mesaj:" << std::endl << std::endl;
    cumle.yazdir();
    std::cout << std::endl;

    // Sonuç ekranda kalsın diye kapanmadan önce kullanıcıdan bir tuş bekliyorum.
    std::cin.get();
    return 0;
}
