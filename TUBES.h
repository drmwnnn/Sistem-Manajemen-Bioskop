#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

typedef struct elmJadwal *adrJadwal;
typedef struct elmFilm *adrFilm;
typedef struct elmTerhapus *adrTerhapus;

struct Jadwal {
    string idJadwal;
    string studio;
    string jam;
    int harga;
};

struct Film {
    string idFilm;
    string judul;
    string genre;
    int durasi;
    int sisaMinggu; 
};

struct elmJadwal {
    Jadwal info;
    adrJadwal next;
};

struct elmFilm {
    Film info;
    adrFilm next;
    adrJadwal firstChild;
};

struct elmTerhapus {
    string judul;
    adrTerhapus next;
};

struct ListFilm {
    adrFilm first;
};

void createList(ListFilm &L);

adrFilm createParent(Film x);
void insertParent(ListFilm &L, adrFilm P);
bool deleteParent(ListFilm &L, string idFilm);
adrFilm findParent(ListFilm L, string idFilm);
void printParent(ListFilm L);

adrJadwal createChild(Jadwal x);
void insertChild(adrFilm P, adrJadwal C);
bool deleteChild(adrFilm P, string idJadwal);
adrJadwal findChild(adrFilm P, string idJadwal);
void printChild(adrFilm P);

void printAll(ListFilm L);

int hitungJadwal(adrFilm P);
adrJadwal cariJadwalTermurah(ListFilm L, adrFilm &filmPemilik);
adrJadwal cariJadwalTermahal(ListFilm L, adrFilm &filmPemilik);

int hargaTertinggiFilm(adrFilm P);
void urutkanFilmByJudul(ListFilm &L, bool ascending = true);
void urutkanFilmByHarga(ListFilm &L, bool mahalKeMurah = true);
int updateMingguTayang(ListFilm &L, int &mingguAktif, int mingguInput, adrTerhapus &daftarTerhapus);
void cetakDanHapusDaftarTerhapus(adrTerhapus &daftarTerhapus);

#endif // TUBES_H_INCLUDED
