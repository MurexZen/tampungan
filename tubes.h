#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

typedef struct elemenFilm *adrFilm;
typedef struct elemenStudio *adrStudio;

struct Film {
    int idFilm, durasi;
    string judul, genre;
};

struct Studio {
    int idStudio, kapasitas, harga;
    string namaStudio, jamTayang;
};

struct elemenFilm {
    Film info;
    adrFilm next, prev;
    adrStudio firstStudio;
};

struct elemenStudio {
    Studio info;
    adrStudio next, prev;
};

struct ListFilm {
    adrFilm first, last;
};


void createListFilm(ListFilm &L);
bool isEmptyFilm(ListFilm L);
bool isEmptyStudio(adrFilm p);
adrFilm createElemenFilm(int id, string judul, string genre, int durasi);
adrStudio createElemenStudio(int id, string nama, string jam, int kapasitas, int harga);
void addFilm(ListFilm &L, adrFilm p);
void addStudio(adrFilm &p, adrStudio &q);
adrFilm searchFilm(ListFilm L, int id);
adrStudio searchStudio(adrFilm p, int id);
string getNamaStudio(int id);
adrStudio searchStudio(adrFilm p, int id, string jam);
bool cekBentrok(ListFilm L, int idStudio, string jam, adrStudio kecuali);
bool cekBentrok(ListFilm L, string nama, string jam, int idKecuali);
void searchFilmByJudul(ListFilm L);
void editFilm(ListFilm &L);
void editStudio(ListFilm &L);
void deleteFilm(ListFilm &L);
void deleteStudio(ListFilm &L);
void tampilan();
void tampilan2();
void displayFilm(ListFilm L);
void displayStudioByFilm(ListFilm L);
void statistik(ListFilm L);
int countStudioByFilm(adrFilm p);
void pilih3(ListFilm &L);
void isiDataDummy(ListFilm &L);
void inputFilm(ListFilm &L);
void inputStudio(ListFilm &L);

#endif // TUBES_H_INCLUDED
