#include "tubes.h"

void createListFilm(ListFilm &L){
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyFilm(ListFilm L){
    return L.first == nullptr;
}

bool isEmptyStudio(adrFilm p){
    return p->firstStudio == nullptr;
}

adrFilm createElemenFilm(int id, string judul, string genre, int durasi){
    adrFilm p = new elemenFilm;
    p->info.idFilm = id;
    p->info.judul = judul;
    p->info.genre = genre;
    p->info.durasi = durasi;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstStudio = nullptr;
    return p;
}

adrStudio createElemenStudio(int id, string nama, string jam, int kapasitas, int harga){
    adrStudio q = new elemenStudio;
    q->info.idStudio = id;
    q->info.namaStudio = nama;
    q->info.jamTayang = jam;
    q->info.kapasitas = kapasitas;
    q->info.harga = harga;
    q->next = nullptr;
    q->prev = nullptr;
    return q;
}

string getNamaStudio(int id){
    if (id == 1) return "Studio1";
    if (id == 2) return "Studio2";
    if (id == 3) return "Studio3";
    if (id == 4) return "Studio4";
    if (id == 5) return "Studio5";
    if (id == 6) return "IMAX";
    if (id == 7) return "GoldClass";
    return "";
}

void addFilm(ListFilm &L, adrFilm p){
    if (isEmptyFilm(L)){
        L.first = p;
        L.last = p;
    } else {
        L.last->next = p;
        p->prev = L.last;
        L.last = p;
    }
}

void addStudio(adrFilm &p, adrStudio &q){
    if (isEmptyStudio(p)){
        p->firstStudio = q;
    } else {
        adrStudio r = p->firstStudio;
        while (r->next != nullptr){
            r = r->next;
        }
        r->next = q;
        q->prev = r;
    }
}

adrFilm searchFilm(ListFilm L, int id){
    adrFilm p = L.first;
    while (p != nullptr){
        if (p->info.idFilm == id){
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

adrStudio searchStudio(adrFilm p, int id, string jam){
    adrStudio q = p->firstStudio;
    while (q != nullptr){
        if (q->info.idStudio == id && q->info.jamTayang == jam){
            return q;
        }
        q = q->next;
    }
    return nullptr;
}

bool cekBentrok(ListFilm L, int idStudio, string jam, adrStudio kecuali){
    adrFilm p = L.first;
    while (p != nullptr){
        adrStudio q = p->firstStudio;
        while (q != nullptr){
            if (q != kecuali && q->info.idStudio == idStudio && q->info.jamTayang == jam){
                return true;
            }
            q = q->next;
        }
        p = p->next;
    }
    return false;
}

void searchFilmByJudul(ListFilm L){
    string kata;
    bool ketemu = false;
    cout << "Judul film yang dicari (lengkap): ";
    cin >> kata;

    adrFilm p = L.first;
    while (p != nullptr){
        if (p->info.judul == kata){
            cout << "[" << p->info.idFilm << "] " << p->info.judul
                 << " | " << p->info.genre << " | " << p->info.durasi << " menit"
                 << " | " << countStudioByFilm(p) << " studio" << endl;
            ketemu = true;
        }
        p = p->next;
    }
    if (!ketemu){
        cout << "Film tidak ditemukan." << endl;
    }
}

void editFilm(ListFilm &L){
    int id;
    cout << "Masukkan ID Film yang ingin diedit: ";
    cin >> id;
    adrFilm p = searchFilm(L, id);

    if (p == nullptr){
        cout << "Film tidak ditemukan." << endl;
        return;
    }
    cout << "Judul baru (tanpa spasi) : ";
    cin >> p->info.judul;
    cout << "Genre baru : ";
    cin >> p->info.genre;
    cout << "Durasi baru (menit): ";
    cin >> p->info.durasi;
    cout << "Film berhasil diedit." << endl;
}

void editStudio(ListFilm &L){
    int idFilm;
    cout << "Masukkan ID Film: ";
    cin >> idFilm;
    adrFilm p = searchFilm(L, idFilm);

    if (p == nullptr){
        cout << "Film tidak ditemukan." << endl;
        return;
    }

    int idStudioLama;
    string jamLama;
    cout << "Masukkan ID Studio yang ingin diedit (1-7): ";
    cin >> idStudioLama;
    cout << "Masukkan Jam Tayang saat ini (contoh 19:30): ";
    cin >> jamLama;

    adrStudio q = searchStudio(p, idStudioLama, jamLama);
    if (q == nullptr){
        cout << "Studio dengan jam tersebut tidak ditemukan pada film ini." << endl;
        return;
    }

    int idStudioBaru;
    string jamBaru;
    cout << "Daftar ID Studio: 1=Studio1, 2=Studio2, 3=Studio3, 4=Studio4, 5=Studio5, 6=IMAX, 7=GoldClass" << endl;
    cout << "ID Studio baru (1-7): ";
    cin >> idStudioBaru;
    if (idStudioBaru < 1 || idStudioBaru > 7){
        cout << "ID Studio tidak valid (harus 1-7)." << endl;
        return;
    }

    cout << "Jam tayang baru (contoh 19:30): ";
    cin >> jamBaru;
    if (cekBentrok(L, idStudioBaru, jamBaru, q)){
        cout << "Jadwal bentrok, studio dan jam tersebut sudah dipakai." << endl;
        return;
    }

    q->info.idStudio = idStudioBaru;
    q->info.namaStudio = getNamaStudio(idStudioBaru);
    q->info.jamTayang = jamBaru;
    cout << "Kapasitas baru     : ";
    cin >> q->info.kapasitas;
    cout << "Harga tiket baru   : ";
    cin >> q->info.harga;
    cout << "Studio berhasil diedit." << endl;
}

void deleteFilm(ListFilm &L){
    int id;
    cout << "ID Film yang ingin dihapus: ";
    cin >> id;
    adrFilm p = searchFilm(L, id);

    if (isEmptyFilm(L)){
        cout << "List kosong, tidak ada film yang bisa dihapus." << endl;
        return;
    }
    if (p == nullptr){
        cout << "Film tidak ditemukan." << endl;
        return;
    }

    while (p->firstStudio != nullptr){
        adrStudio q = p->firstStudio;
        p->firstStudio = q->next;
        delete q;
    }

    if (p == L.first){
        L.first = p->next;
        if (L.first != nullptr){
            L.first->prev = nullptr;
        } else {
            L.last = nullptr;
        }
    } else if (p == L.last){
        L.last = p->prev;
        L.last->next = nullptr;
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }
    delete p;
    cout << "Film beserta seluruh studionya berhasil dihapus." << endl;
}

void deleteStudio(ListFilm &L){
    int idFilm;
    cout << "ID Film: ";
    cin >> idFilm;
    adrFilm p = searchFilm(L, idFilm);

    if (p == nullptr){
        cout << "Film tidak ditemukan." << endl;
        return;
    }

    int idStudio;
    string jam;
    cout << "ID Studio yang ingin dihapus (1-7): ";
    cin >> idStudio;
    cout << "Jam Tayang yang ingin dihapus (contoh 19:30): ";
    cin >> jam;

    adrStudio q = searchStudio(p, idStudio, jam);
    if (q == nullptr){
        cout << "Studio dengan jam tersebut tidak ditemukan pada film ini." << endl;
        return;
    }

    if (q == p->firstStudio){          // node pertama
        p->firstStudio = q->next;
        if (p->firstStudio != nullptr){
            p->firstStudio->prev = nullptr;
        }
    } else {                           // node tengah / akhir
        q->prev->next = q->next;
        if (q->next != nullptr){
            q->next->prev = q->prev;
        }
    }
    delete q;
    cout << "Studio berhasil dihapus." << endl;
}

//Display
void tampilan(){
    cout << "========================================================" << endl;
    cout << "|             CINEMA MOVIE SCHEDULING SYSTEM           |" << endl;
    cout << "========================================================" << endl;
    cout << "| 1. Tampilkan Film                                    |" << endl;
    cout << "| 2. Tampilkan Studio Berdasarkan Film                 |" << endl;
    cout << "| 3. Update Film dan Studio                            |" << endl;
    cout << "| 4. Cari Film                                         |" << endl;
    cout << "| 5. Statistik                                         |" << endl;
    cout << "| 6. Keluar                                            |" << endl;
    cout << "========================================================" << endl;
}

void tampilan2(){
    cout << "========================================================" << endl;
    cout << "|                UPDATE FILM & STUDIO                  |" << endl;
    cout << "========================================================" << endl;
    cout << "| 1. Tambah Film                                       |" << endl;
    cout << "| 2. Tambah Studio ke Film                             |" << endl;
    cout << "| 3. Edit Film                                         |" << endl;
    cout << "| 4. Edit Studio                                       |" << endl;
    cout << "| 5. Hapus Film                                        |" << endl;
    cout << "| 6. Hapus Studio                                      |" << endl;
    cout << "| 7. Kembali ke Menu Utama                             |" << endl;
    cout << "========================================================" << endl;
}

void displayFilm(ListFilm L){
    adrFilm p = L.first;

    cout << "==========================================================================" << endl;
    cout << "|" << setw(5) << left << "ID" << "|" << setw(25) << left << "Judul" << "|"
         << setw(15) << left << "Genre" << "|" << setw(10) << left << "Durasi" << "|"
         << setw(12) << left << "Jml Studio" << "|" << endl;
    cout << "==========================================================================" << endl;
    while (p != nullptr){
        cout << "|" << setw(5) << left << p->info.idFilm << "|"
             << setw(25) << left << p->info.judul << "|"
             << setw(15) << left << p->info.genre << "|"
             << setw(10) << left << p->info.durasi << "|"
             << setw(12) << left << countStudioByFilm(p) << "|" << endl;
        p = p->next;
    }
    cout << "==========================================================================" << endl;
}

void displayStudioByFilm(ListFilm L){
    int id;
    cout << "Masukkan ID Film: ";
    cin >> id;
    adrFilm p = searchFilm(L, id);

    if (p == nullptr){
        cout << "Film tidak ditemukan." << endl;
        return;
    }
    cout << "Film: " << p->info.judul << endl;
    if (isEmptyStudio(p)){
        cout << "Film ini belum memiliki studio." << endl;
        return;
    }

    adrStudio q = p->firstStudio;
    cout << "==========================================================================" << endl;
    cout << "|" << setw(5) << left << "ID" << "|" << setw(20) << left << "Studio" << "|"
         << setw(10) << left << "Jam" << "|" << setw(12) << left << "Kapasitas" << "|"
         << setw(12) << left << "Harga" << "|" << endl;
    cout << "==========================================================================" << endl;
    while (q != nullptr){
        cout << "|" << setw(5) << left << q->info.idStudio << "|"
             << setw(20) << left << q->info.namaStudio << "|"
             << setw(10) << left << q->info.jamTayang << "|"
             << setw(12) << left << q->info.kapasitas << "|"
             << setw(12) << left << q->info.harga << "|" << endl;
        q = q->next;
    }
    cout << "==========================================================================" << endl;
}

int countStudioByFilm(adrFilm p){
    int n = 0;
    adrStudio q = p->firstStudio;
    while (q != nullptr){
        n++;
        q = q->next;
    }
    return n;
}

void statistik(ListFilm L){
    int n = 0;
    adrFilm p = L.first;
    while (p != nullptr){
        n++;
        p = p->next;
    }
    cout << "Jumlah film: " << n << endl;
    p = L.first;
    while (p != nullptr){
        cout << " - " << p->info.judul << ": " << countStudioByFilm(p) << " studio" << endl;
        p = p->next;
    }
}

//Pilihan
//Pilihan
void pilih3(ListFilm &L){
    int pilih;
    bool kembali = false;

    while (!kembali){
        tampilan2();
        cout << "Pilih (1/2/3/4/5/6/7): ";
        cin >> pilih;

        if (pilih == 1){
            inputFilm(L);
        } else if (pilih >= 2 && pilih <= 6 && isEmptyFilm(L)){
            cout << "Film masih kosong." << endl;
        } else if (pilih == 2){
            inputStudio(L);
        } else if (pilih == 3){
            editFilm(L);
        } else if (pilih == 4){
            editStudio(L);
        } else if (pilih == 5){
            deleteFilm(L);
        } else if (pilih == 6){
            deleteStudio(L);
        } else if (pilih == 7){
            kembali = true;
        } else {
            cout << "Pilihan tidak valid!" << endl;
        }
    }
}

//Data Dummy
void isiDataDummy(ListFilm &L){
    adrFilm p;
    adrStudio q;

    p = createElemenFilm(1, "Spider-Man", "Action", 148);
    addFilm(L, p);
    q = createElemenStudio(1, "Studio1", "12:00", 100, 45000); addStudio(p, q);
    q = createElemenStudio(2, "Studio2", "15:30", 80, 50000);  addStudio(p, q);
    q = createElemenStudio(6, "IMAX", "19:00", 120, 75000);    addStudio(p, q);

    p = createElemenFilm(2, "Agak_Laen", "Komedi", 119);
    addFilm(L, p);
    q = createElemenStudio(1, "Studio1", "15:00", 100, 40000); addStudio(p, q);
    q = createElemenStudio(3, "Studio3", "18:30", 90, 40000);  addStudio(p, q);
    q = createElemenStudio(3, "Studio3", "21:00", 90, 45000);  addStudio(p, q);

    p = createElemenFilm(3, "Frozen_II", "Animasi", 103);
    addFilm(L, p);
    q = createElemenStudio(2, "Studio2", "11:00", 80, 40000);  addStudio(p, q);
    q = createElemenStudio(4, "Studio4", "13:30", 60, 40000);  addStudio(p, q);

    p = createElemenFilm(4, "Dilan_1990", "Romantis", 110);
    addFilm(L, p);
    q = createElemenStudio(1, "Studio1", "17:30", 100, 45000); addStudio(p, q);
    q = createElemenStudio(4, "Studio4", "19:45", 60, 45000);  addStudio(p, q);

    p = createElemenFilm(5, "Pengabdi_Setan", "Horor", 119);
    addFilm(L, p);
    q = createElemenStudio(2, "Studio2", "20:00", 80, 50000);     addStudio(p, q);
    q = createElemenStudio(7, "GoldClass", "21:30", 40, 120000);  addStudio(p, q);
    q = createElemenStudio(3, "Studio3", "23:00", 90, 50000);     addStudio(p, q);

    // film tanpa studio (untuk menguji kondisi child kosong)
    p = createElemenFilm(6, "Interstellar", "Sci-Fi", 169);
    addFilm(L, p);
}

//Input User
void inputFilm(ListFilm &L){
    string judul, genre;
    int id;
    cout << "ID Film: ";
    cin >> id;

    if (id <= 0){
        cout << "ID harus lebih dari 0." << endl;
        return;
    }
    if (searchFilm(L, id) != nullptr){
        cout << "ID film sudah digunakan." << endl;
        return;
    }
    cout << "Judul Film (tanpa spasi, pakai _): ";
    cin >> judul;
    cout << "Genre: ";
    cin >> genre;
    int durasi;
    cout << "Durasi (menit): ";
    cin >> durasi;

    addFilm(L, createElemenFilm(id, judul, genre, durasi));
    cout << "Film berhasil ditambahkan." << endl;
}

void inputStudio(ListFilm &L){
    int idFilm;
    cout << "Masukkan ID Film: ";
    cin >> idFilm;
    adrFilm p = searchFilm(L, idFilm);

    if (p == nullptr){
        cout << "Film tidak ditemukan." << endl;
        return;
    }

    int idStudio;
    cout << "Daftar ID Studio: 1=Studio1, 2=Studio2, 3=Studio3, 4=Studio4, 5=Studio5, 6=IMAX, 7=GoldClass" << endl;
    cout << "ID Studio (1-7): ";
    cin >> idStudio;
    if (idStudio < 1 || idStudio > 7){
        cout << "ID Studio tidak valid (harus 1-7)." << endl;
        return;
    }

    string nama = getNamaStudio(idStudio);
    string jam;
    cout << "Jam Tayang (contoh 19:30): ";
    cin >> jam;
    if (cekBentrok(L, idStudio, jam, nullptr)){
        cout << "Jadwal bentrok, studio dan jam tersebut sudah dipakai." << endl;
        return;
    }

    int kapasitas;
    cout << "Kapasitas: ";
    cin >> kapasitas;
    int harga;
    cout << "Harga Tiket: ";
    cin >> harga;

    adrStudio q = createElemenStudio(idStudio, nama, jam, kapasitas, harga);
    addStudio(p, q);
    cout << "Studio berhasil ditambahkan." << endl;
}
