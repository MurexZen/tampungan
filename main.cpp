#include "cinema.h"

int main()
{
    int pilih;
    bool selesai = false;

    ListFilm L;
    createListFilm(L);
    isiDataDummy(L);   // hapus baris ini jika ingin mulai dari data kosong

    while (!selesai){
        tampilan();
        cout << "Pilih (1/2/3/4/5/6): ";
        cin >> pilih;
        if (pilih == 1){
            if (isEmptyFilm(L)){
                cout << "Data kosong." << endl;
            } else {
                displayFilm(L);
            }
        } else if (pilih == 2){
            if (isEmptyFilm(L)){
                cout << "Data kosong." << endl;
            } else {
                displayStudioByFilm(L);
            }
        } else if (pilih == 3){
            pilih3(L);
        } else if (pilih == 4){
            if (isEmptyFilm(L)){
                cout << "Data kosong tidak bisa melakukan pencarian." << endl;
            } else {
                searchFilmByJudul(L);
            }
        } else if (pilih == 5){
            if (isEmptyFilm(L)){
                cout << "Data kosong." << endl;
            } else {
                statistik(L);
            }
        } else if (pilih == 6){
            selesai = true;
        } else {
            cout << "Pilihan tidak valid!" << endl;
        }
    }
    return 0;
}
