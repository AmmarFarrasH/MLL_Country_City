#include "MLL.h"

// parent
void createList(ListNegara &L) {
    L.first = nullptr;
    L.last = nullptr;
}

adrNegara createParent(string nama, double luasWilayah) {
    adrNegara p = new elmNegara;
    p->info.nama = nama;
    p->info.luasWilayah = luasWilayah;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstKota = nullptr;
    return p;
}

void insertParent(ListNegara &L, adrNegara p) {
    if (L.first == nullptr) {
        L.first = p;
        L.last = p;
    } else {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
}

adrNegara findParent(ListNegara L, string namaNegara) {
    adrNegara p = L.first;
    while (p != nullptr) {
        if (p->info.nama == namaNegara) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void deleteParent(ListNegara &L, string namaNegara) {
    adrNegara p = findParent(L, namaNegara);
    if (p == nullptr) {
        cout << " Data negara " << namaNegara << " tidak ditemukan" << endl;
    } else {
        adrKota k = p->firstKota;
        while (k != nullptr) {
            adrKota temp = k;
            k = k->next;
            delete temp;
        }
        p->firstKota = nullptr;

        if (p == L.first && p == L.last) {
            L.first = NULL;
            L.last = NULL;
        } else if (p == L.first) {
            L.first = p->next;
            L.first->prev = NULL;
        } else if (p == L.last) {
            L.last = p->prev;
            L.last->next = NULL;
        } else {
            p->prev->next = p->next;
            p->next->prev = p->prev;
        }

        delete p;
        cout << "Data negara " << namaNegara << " beserta seluruh kotanya berhasil dihapus." << endl;
    }
}

void sortNegaraByLuas(ListNegara &L) {

}

// Child
adrKota createChild(string nama, double luasKota) {
    adrKota k = new elmKota;
    k->info.nama = nama;
    k->info.luasKota = luasKota;
    k->next = NULL;
    k->prev = NULL;
    return k;
}

void insertChild(adrNegara p, adrKota k) {
    if (p == NULL) {
        cout << "Gagal menambahkan kota: Negara tidak valid." << endl;
    } else {
        if (p->firstKota == NULL) {
            p->firstKota = k;
        } else {
            adrKota q = p->firstKota;
            while (q->next != NULL) {
                q = q->next;
            }
            q->next = k;
            k->prev = q;
        }
    }
}

adrKota findChild(adrNegara p, string namaKota) {
    if (p == NULL) return NULL;

    adrKota k = p->firstKota;
    while (k != NULL) {
        if (k->info.nama == namaKota) {
            return k;
        }
        k = k->next;
    }
    return NULL;
}

void deleteChild(adrNegara p, string namaKota) {
    if (p == NULL) {
        cout << "Data negara tidak ditemukan" << endl;
    } else {
        adrKota k = findChild(p, namaKota);
        if (k == NULL) {
            cout << "Data kota " << namaKota << " tidak ditemukan " << endl;
            return;
        }

        if (k == p->firstKota) {
            p->firstKota = k->next;
            if (p->firstKota != NULL) {
                p->firstKota->prev = NULL;
            }
        } else {
            k->prev->next = k->next;
            if (k->next != NULL) {
                k->next->prev = k->prev;
            }
        }

        delete k;
        cout << "Data kota " << namaKota << " berhasil dihapus dari " << endl;
    }

}

void sortKotaByLuas(adrNegara p) {

}

// Print
void printAll(ListNegara L) {
    if (L.first == NULL) {
        cout << "Tidak ada data negara" << endl;
        return;
    } else {
        adrNegara p = L.first;
        while (p != NULL) {
            cout << "Negara : " << p->info.nama
                 << " (Luas: " << p->info.luasWilayah << " km2)" << endl;

            adrKota k = p->firstKota;
            if (k == NULL) {
                cout << "   -> Belum ada data kota." << endl;
            } else {
                while (k != NULL) {
                    cout << "   - Kota: " << k->info.nama
                         << " (Luas: " << k->info.luasKota << " km2)" << endl;
                    k = k->next;
                }
            }
            p = p->next;
        }
    }
}
