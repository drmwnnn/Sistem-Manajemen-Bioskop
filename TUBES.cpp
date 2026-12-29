#include "TUBES.h"

void createList(ListFilm &L) {
    L.first = NULL;
}

adrFilm createParent(Film x) {
    adrFilm P = new elmFilm;
    P->info = x;
    P->next = NULL;
    P->firstChild = NULL;
    return P;
}

void insertParent(ListFilm &L, adrFilm P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrFilm Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrFilm findParent(ListFilm L, string idFilm) {
    adrFilm P = L.first;
    while (P != NULL) {
        if (P->info.idFilm == idFilm) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

bool deleteParent(ListFilm &L, string idFilm) {
    adrFilm P = L.first;
    adrFilm prev = NULL;

    while (P != NULL && P->info.idFilm != idFilm) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) {
        return false;
    }

    while (P->firstChild != NULL) {
        adrJadwal C = P->firstChild;
        P->firstChild = C->next;
        delete C;
    }

    if (prev == NULL) {
        L.first = P->next;
    } else {
        prev->next = P->next;
    }
    delete P;
    return true;
}

void printParent(ListFilm L) {
    if (L.first == NULL) {
        cout << "List film kosong" << endl;
        return;
    }
    adrFilm P = L.first;
    int no = 1;
    while (P != NULL) {
        cout << no << ". [" << P->info.idFilm << "] " << P->info.judul
             << " | " << P->info.genre << " | " << P->info.durasi << " menit"
             << " | Sisa: " << P->info.sisaMinggu << " minggu" << endl;
        P = P->next;
        no++;
    }
}

adrJadwal createChild(Jadwal x) {
    adrJadwal C = new elmJadwal;
    C->info = x;
    C->next = NULL;
    return C;
}

void insertChild(adrFilm P, adrJadwal C) {
    if (P->firstChild == NULL) {
        P->firstChild = C;
    } else {
        adrJadwal Q = P->firstChild;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
}

adrJadwal findChild(adrFilm P, string idJadwal) {
    adrJadwal C = P->firstChild;
    while (C != NULL) {
        if (C->info.idJadwal == idJadwal) {
            return C;
        }
        C = C->next;
    }
    return NULL;
}

bool deleteChild(adrFilm P, string idJadwal) {
    adrJadwal C = P->firstChild;
    adrJadwal prev = NULL;

    while (C != NULL && C->info.idJadwal != idJadwal) {
        prev = C;
        C = C->next;
    }
    if (C == NULL) {
        return false;
    }

    if (prev == NULL) {
        P->firstChild = C->next;
    } else {
        prev->next = C->next;
    }
    delete C;
    return true;
}

void printChild(adrFilm P) {
    if (P->firstChild == NULL) {
        cout << "   (belum ada jadwal)" << endl;
        return;
    }
    adrJadwal C = P->firstChild;
    while (C != NULL) {
        cout << "   - [" << C->info.idJadwal << "] " << C->info.studio
             << " | " << C->info.jam << " | Rp" << C->info.harga << endl;
        C = C->next;
    }
}

void printAll(ListFilm L) {
    if (L.first == NULL) {
        cout << "List film kosong" << endl;
        return;
    }
    adrFilm P = L.first;
    while (P != NULL) {
        cout << "[" << P->info.idFilm << "] " << P->info.judul
             << " | " << P->info.genre << " | " << P->info.durasi << " menit"
             << " | Sisa: " << P->info.sisaMinggu << " minggu" << endl;
        printChild(P);
        P = P->next;
    }
}

int hitungJadwal(adrFilm P) {
    int total = 0;
    adrJadwal C = P->firstChild;
    while (C != NULL) {
        total++;
        C = C->next;
    }
    return total;
}

adrJadwal cariJadwalTermurah(ListFilm L, adrFilm &filmPemilik) {
    adrJadwal termurah = NULL;
    filmPemilik = NULL;

    adrFilm P = L.first;
    while (P != NULL) {
        adrJadwal C = P->firstChild;
        while (C != NULL) {
            if (termurah == NULL || C->info.harga < termurah->info.harga) {
                termurah = C;
                filmPemilik = P;
            }
            C = C->next;
        }
        P = P->next;
    }
    return termurah;
}

adrJadwal cariJadwalTermahal(ListFilm L, adrFilm &filmPemilik) {
    adrJadwal termahal = NULL;
    filmPemilik = NULL;

    adrFilm P = L.first;
    while (P != NULL) {
        adrJadwal C = P->firstChild;
        while (C != NULL) {
            if (termahal == NULL || C->info.harga > termahal->info.harga) {
                termahal = C;
                filmPemilik = P;
            }
            C = C->next;
        }
        P = P->next;
    }
    return termahal;
}

int hargaTertinggiFilm(adrFilm P) {
    if (P == NULL || P->firstChild == NULL) {
        return -1;
    }
    int maks = P->firstChild->info.harga;
    adrJadwal C = P->firstChild->next;
    while (C != NULL) {
        if (C->info.harga > maks) {
            maks = C->info.harga;
        }
        C = C->next;
    }
    return maks;
}

void urutkanFilmByJudul(ListFilm &L, bool ascending) {
    if (L.first == NULL || L.first->next == NULL) return;

    bool ditukar;
    do {
        ditukar = false;
        adrFilm curr = L.first;
        while (curr->next != NULL) {
            bool perluTukar = ascending
                ? (curr->info.judul > curr->next->info.judul)
                : (curr->info.judul < curr->next->info.judul);

            if (perluTukar) {
                Film tempInfo = curr->info;
                curr->info = curr->next->info;
                curr->next->info = tempInfo;

                adrJadwal tempChild = curr->firstChild;
                curr->firstChild = curr->next->firstChild;
                curr->next->firstChild = tempChild;

                ditukar = true;
            }
            curr = curr->next;
        }
    } while (ditukar);
}

void urutkanFilmByHarga(ListFilm &L, bool mahalKeMurah) {
    if (L.first == NULL || L.first->next == NULL) return;

    bool ditukar;
    do {
        ditukar = false;
        adrFilm curr = L.first;
        while (curr->next != NULL) {
            int h1 = hargaTertinggiFilm(curr);
            int h2 = hargaTertinggiFilm(curr->next);

            bool perluTukar = mahalKeMurah ? (h1 < h2) : (h1 > h2);
            if (perluTukar) {
                Film tempInfo = curr->info;
                curr->info = curr->next->info;
                curr->next->info = tempInfo;

                adrJadwal tempChild = curr->firstChild;
                curr->firstChild = curr->next->firstChild;
                curr->next->firstChild = tempChild;

                ditukar = true;
            }
            curr = curr->next;
        }
    } while (ditukar);
}

int updateMingguTayang(ListFilm &L, int &mingguAktif, int mingguInput, adrTerhapus &daftarTerhapus) {
    int selisih = mingguInput - mingguAktif;
    if (selisih < 0) {
        selisih = 0;
    }
    mingguAktif = mingguInput;

    daftarTerhapus = NULL;
    int jumlahTerhapus = 0;
    adrFilm P = L.first;
    adrFilm prev = NULL;

    while (P != NULL) {
        P->info.sisaMinggu -= selisih;

        if (P->info.sisaMinggu <= 0) {
            adrFilm hapus = P;

            adrTerhapus nodeBaru = new elmTerhapus;
            nodeBaru->judul = hapus->info.judul;
            nodeBaru->next = daftarTerhapus;
            daftarTerhapus = nodeBaru;

            if (prev == NULL) {
                L.first = P->next;
                P = L.first;
            } else {
                prev->next = P->next;
                P = P->next;
            }

            while (hapus->firstChild != NULL) {
                adrJadwal C = hapus->firstChild;
                hapus->firstChild = C->next;
                delete C;
            }
            delete hapus;
            jumlahTerhapus++;
        } else {
            prev = P;
            P = P->next;
        }
    }

    return jumlahTerhapus;
}

void cetakDanHapusDaftarTerhapus(adrTerhapus &daftarTerhapus) {
    if (daftarTerhapus == NULL) {
        return;
    }

    cout << "Film yang terhapus:" << endl;
    adrTerhapus curr = daftarTerhapus;
    while (curr != NULL) {
        cout << " - " << curr->judul << endl;
        adrTerhapus temp = curr;
        curr = curr->next;
        delete temp;
    }
    daftarTerhapus = NULL;
}
