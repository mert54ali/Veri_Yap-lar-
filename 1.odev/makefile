hepsi: derle calistir

derle:
	g++ -I ./include/ -o ./lib/Dugum.o -c ./src/Dugum.cpp
	g++ -I ./include/ -o ./lib/SatirListesi.o -c ./src/SatirListesi.cpp
	g++ -I ./include/ -o ./lib/Matris.o -c ./src/Matris.cpp
	g++ -I ./include/ -o ./lib/YoneticiListe.o -c ./src/YoneticiListe.cpp
	g++ -I ./include/ -o ./lib/DosyaOkuyucu.o -c ./src/DosyaOkuyucu.cpp
	g++ -I ./include/ -o ./lib/RastgeleUretici.o -c ./src/RastgeleUretici.cpp
	g++ -I ./include/ -o ./lib/KonsolArayuz.o -c ./src/KonsolArayuz.cpp
	g++ -I ./include/ -o ./lib/main.o -c ./src/main.cpp
	g++ -I ./include/ -o ./bin/program ./lib/Dugum.o ./lib/SatirListesi.o ./lib/Matris.o ./lib/YoneticiListe.o ./lib/DosyaOkuyucu.o ./lib/RastgeleUretici.o ./lib/KonsolArayuz.o ./lib/main.o

calistir:
	./bin/program.exe
