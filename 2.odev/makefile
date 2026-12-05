DERLEYICI = g++
BAYRAKLAR = -I ./include -Wall -Wextra

KAYNAKLAR = $(wildcard ./src/*.cpp)
BASLIKLAR = $(wildcard ./include/*.hpp)
NESNELER = $(patsubst ./src/%.cpp, ./lib/%.o, $(KAYNAKLAR))
HEDEF = ./bin/program.exe

.PHONY: all derle bagla calistir temizle

all: derle bagla calistir

derle: $(NESNELER)

./lib/%.o: ./src/%.cpp $(BASLIKLAR)
	$(DERLEYICI) $(BAYRAKLAR) -c $< -o $@

bagla: $(NESNELER)
	$(DERLEYICI) $(NESNELER) -o $(HEDEF)

calistir:
	.\bin\program.exe

temizle:
	del /Q .\lib\*.o .\bin\program.exe
