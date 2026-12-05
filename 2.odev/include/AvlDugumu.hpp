/**
 * @file        AvlDugumu.hpp
 * @description AVL ağacı düğüm sınıfının başlık dosyası
 * @course      1.Öğretim A
 * @assignment  2. Ödev
 * @date        25.11.2026
 * @author      Mert Ali Özbek - mert.ozbek2@ogr.sakarya.edu.tr
 */

#ifndef AVLDUGUMU_HPP
#define AVLDUGUMU_HPP

class AvlDugumu {
public:
    int veri;
    int yukseklik;
    AvlDugumu* sol;
    AvlDugumu* sag;

    AvlDugumu(int deger);
};

#endif
