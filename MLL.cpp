#include "MLL.h"

// parent
void createList(ListNegara &L) {
    L.first = nullptr;
    L.last = nullptr;
}

adrNegara createParent(string nama) {
    adrNegara p = new elmNegara;
    p->info.nama = nama;
    p->info.luasWilayah = 0;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstKota = nullptr;
    return p;
}

void insertParent(ListNegara &L, adrNegara p) {
    if (p == nullptr) {
        cout << "Data negara tidak valid" << endl;
    } else if (L.first == nullptr) {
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
    adrNegara hasil = nullptr;

    while (p != nullptr && hasil == nullptr) {
        if (p->info.nama == namaNegara) {
            hasil = p;
        } else {
            p = p->next;
        }
    }
    return hasil;
}

void deleteParent(ListNegara &L, string namaNegara) {
    adrNegara p = findParent(L, namaNegara);

    if (p == nullptr) {
        cout << "Data negara tidak ditemukan" << endl;
    } else {
        adrKota k = p->firstKota;
        while (k != nullptr) {
            adrKota temp = k;
            k = k->next;
            delete temp;
        }
        p->firstKota = nullptr;

        if (p == L.first && p == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else if (p == L.first) {
            L.first = p->next;
            L.first->prev = nullptr;
        } else if (p == L.last) {
            L.last = p->prev;
            L.last->next = nullptr;
        } else {
            p->prev->next = p->next;
            p->next->prev = p->prev;
        }

        delete p;
        cout << "Data negara " << namaNegara << " beserta seluruh kotanya berhasil dihapus." << endl;
    }
}

// Child
adrKota createChild(string nama, double luasKota) {
    adrKota k = new elmKota;
    k->info.nama = nama;
    k->info.luasKota = luasKota;
    k->next = nullptr;
    k->prev = nullptr;
    return k;
}

void insertChild(adrNegara p, adrKota k) {
    if (p == nullptr || k == nullptr) {
        cout << "Negara tidak ditemukan." << endl;
    } else {
        if (p->firstKota == nullptr) {
            p->firstKota = k;
        } else {
            adrKota q = p->firstKota;
            while (q->next != nullptr) {
                q = q->next;
            }
            q->next = k;
            k->prev = q;
        }
        p->info.luasWilayah += k->info.luasKota;
    }
}

adrKota findChild(adrNegara p, string namaKota) {
    adrKota hasil = nullptr;

    if (p != nullptr) {
        adrKota k = p->firstKota;
        while (k != nullptr && hasil == nullptr) {
            if (k->info.nama == namaKota) {
                hasil = k;
            } else {
                k = k->next;
            }
        }
    }

    return hasil;
}

void deleteChild(adrNegara p, string namaKota) {
    if (p == nullptr) {
        cout << "Data negara tidak ditemukan" << endl;
    } else {
        adrKota k = findChild(p, namaKota);

        if (k == nullptr) {
            cout << "Data kota tidak ditemukan " << endl;
        } else {
            double penguranganWilayah = k->info.luasKota;

            if (k == p->firstKota) {
                p->firstKota = k->next;
                if (p->firstKota != nullptr) {
                    p->firstKota->prev = nullptr;
                }
            } else {
                k->prev->next = k->next;
                if (k->next != nullptr) {
                    k->next->prev = k->prev;
                }
            }

            delete k;

            if (p->firstKota == nullptr || p->info.luasWilayah - penguranganWilayah < 0) {
                p->info.luasWilayah = 0;
            } else {
                p->info.luasWilayah -= penguranganWilayah;
            }

            cout << "Data kota berhasil dihapus dari " << endl;
        }
    }

}

// Print
void printNegara(ListNegara L) {
    if (L.first == nullptr) {
        cout << "Tidak ada data negara" << endl;
    } else {
        adrNegara p = L.first;
        int num = 1;
        cout << "=== DAFTAR NEGARA ===" << endl;
        while (p != nullptr) {
            cout << num << ". " << p->info.nama << " (Luas: " << p->info.luasWilayah / 1000.0 << "k km2)" << endl;
            p = p->next;
            num++;
        }
    }
}

void printKota(ListNegara L) {
    if (L.first == nullptr) {
        cout << "Belum ada kota" << endl;
    } else {
        adrNegara p = L.first;
        int num = 1;
        bool statusKota = false;

        cout << "=== DAFTAR KOTA ===" << endl;
        while (p != nullptr) {
            adrKota k = p->firstKota;
            while (k != nullptr) {
                cout << num << ". " << k->info.nama << " (Luas: " << k->info.luasKota / 1000.0 << "k km2)" << endl;
                k = k->next;
                num++;
                statusKota = true;
            }
            p = p->next;
        }

        if (!statusKota) {
            cout << "Belum ada data kota." << endl;
        }
    }
}

void printAll(ListNegara L) {
    if (L.first == nullptr) {
        cout << "Tidak ada data negara" << endl;
    } else {
        adrNegara p = L.first;
        cout << "=== DAFTAR NEGARA & KOTA ===" << endl;
        while (p != nullptr) {
            cout << "Negara : " << p->info.nama << " (Luas: " << p->info.luasWilayah / 1000.0 << "k km2)" << endl;

            adrKota k = p->firstKota;
            if (k == nullptr) {
                cout << "   -> (Tidak ada kota di negara ini)" << endl;
            } else {
                while (k != nullptr) {
                    cout << "   - Kota: " << k->info.nama << " (Luas: " << k->info.luasKota / 1000.0 << "k km2)" << endl;
                    k = k->next;
                }
            }
            p = p->next;
        }
    }
}

// Fitur tambahan
void sortNegaraByLuas(ListNegara &L) {
    if (L.first != nullptr && L.first->next != nullptr) {
        bool swapped;
        adrNegara ptr;
        adrNegara lptr = nullptr;

        do {
            swapped = false;
            ptr = L.first;

            while (ptr->next != lptr) {
                if (ptr->info.luasWilayah > ptr->next->info.luasWilayah) {

                    Negara tempInfo = ptr->info;
                    ptr->info = ptr->next->info;
                    ptr->next->info = tempInfo;

                    adrKota tempKota = ptr->firstKota;
                    ptr->firstKota = ptr->next->firstKota;
                    ptr->next->firstKota = tempKota;

                    swapped = true;
                }
                ptr = ptr->next;
            }
            lptr = ptr;
        } while (swapped);
    }
}

void sortKotaByLuas(adrNegara P) {
    if (P != nullptr && P->firstKota != nullptr && P->firstKota->next != nullptr) {
        bool swapped;
        adrKota ptr;
        adrKota lptr = nullptr;

        do {
            swapped = false;
            ptr = P->firstKota;

            while (ptr->next != lptr) {
                if (ptr->info.luasKota > ptr->next->info.luasKota) {
                    // Tukar info kota
                    Kota temp = ptr->info;
                    ptr->info = ptr->next->info;
                    ptr->next->info = temp;

                    swapped = true;
                }
                ptr = ptr->next;
            }
            lptr = ptr;
        } while (swapped);
    }
}

