#include "MLL.h"

// parent
void createListNegara(ListNegara &L) {
    L.first = nullptr;
    L.last = nullptr;
}

adrNegara createNegara(string nama) {
    adrNegara p = new elmNegara;
    p->info.nama = nama;
    p->info.luasWilayah = 0;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstRelasi = nullptr;
    return p;
}

void insertNegara(ListNegara &L, adrNegara p) {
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

adrNegara findNegara(ListNegara L, string namaNegara) {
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

void deleteNegara(ListNegara &L, string namaNegara) {
    adrNegara p = findNegara(L, namaNegara);

    if (p == nullptr) {
        cout << "Data negara tidak ditemukan" << endl;
    } else {
        adrRelasi r = p->firstRelasi;
        while (r != nullptr) {
            adrRelasi temp = r;
            r = r->next;
            delete temp;
        }
        p->firstRelasi = nullptr;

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
void createListKota(ListKota &L2) {
    L2.first = nullptr;
    L2.last= nullptr;
}

adrKota createKota(string nama, double luasKota) {
    adrKota k = new elmKota;
    k->info.nama = nama;
    k->info.luasKota = luasKota;
    k->next = nullptr;
    k->prev = nullptr;
    return k;
}

void insertKota(ListKota &L2, adrKota k) {
    if (k == nullptr) {
        cout << "Data kota tidak valid." << endl;
    } else if (L2.first == nullptr) {
        L2.first = k;
        L2.last = k;
    } else {
        k->prev = L2.last;
        L2.last->next = k;
        L2.last = k;
    }
}

adrKota findKota(ListKota L2, string namaKota) {
    adrKota hasil = nullptr;
    adrKota k = L2.first;

    while (k != nullptr && hasil == nullptr) {
        if (k->info.nama == namaKota) {
            hasil = k;
        } else {
            k = k->next;
        }
    }

    return hasil;
}

void deleteKota(ListNegara &L, ListKota &L2, string namaKota) {
    adrKota k = findKota(L2, namaKota);

    if (k == nullptr) {
        cout << "Data kota tidak ditemukan" << endl;
    } else {
        adrNegara p = L.first;
        while (p != nullptr) {
            if (findRelasi(p, namaKota) != nullptr) {
                deleteRelasi(p, namaKota);
            }
            p = p->next;
        }

        if (k == L2.first && k == L2.last) {
            L2.first = nullptr;
            L2.last = nullptr;
        } else if (k == L2.first) {
            L2.first = k->next;
            L2.first->prev = nullptr;
        } else if (k == L2.last) {
            L2.last = k->prev;
            L2.last->next = nullptr;
        } else {
            k->prev->next = k->next;
            k->next->prev = k->prev;
        }

        delete k;
        cout << "Data kota " << namaKota << " berhasil dihapus dari L2." << endl;
    }
}

// Relasi
adrRelasi createRelasi(adrKota k) {
    adrRelasi r = new elmRelasi;
    r->kota = k;
    r->next = nullptr;
    r->prev = nullptr;
    return r;
}

adrRelasi findRelasi(adrNegara p, string namaKota) {
    adrRelasi hasil = nullptr;

    if (p != nullptr) {
        adrRelasi r = p->firstRelasi;
        while (r != nullptr && hasil == nullptr) {
            if (r->kota != nullptr && r->kota->info.nama == namaKota) {
                hasil = r;
            } else {
                r = r->next;
            }
        }
    }
    return hasil;
}

void insertRelasi(adrNegara p, adrKota k) {
    if (p == nullptr || k == nullptr) {
        cout << "Negara atau kota tidak ditemukan." << endl;
    } else if (findRelasi(p, k->info.nama) != nullptr) {
        cout << "Relasi kota " << k->info.nama << " sudah ada di " << p->info.nama << "." << endl;
    } else {
        adrRelasi r = createRelasi(k);
        if (p->firstRelasi == nullptr) {
            p->firstRelasi = r;
        } else {
            adrRelasi q = p->firstRelasi;
            while (q->next != nullptr) {
                q = q->next;
            }
            q->next = r;
            r->prev = q;
        }
        p->info.luasWilayah += k->info.luasKota;
        cout << "Berhasil memasukkan relasi" << endl;
    }
}

void deleteRelasi(adrNegara p, string namaKota) {
    if (p == nullptr) {
        cout << "Data negara tidak ditemukan" << endl;
    } else {
        adrRelasi r = findRelasi(p, namaKota);

        if (r == nullptr) {
            cout << "Relasi kota tidak ditemukan di " << p->info.nama << endl;
        } else {
            double penguranganWilayah = r->kota->info.luasKota;

            if (r == p->firstRelasi) {
                p->firstRelasi = r->next;
                if (p->firstRelasi != nullptr) {
                    p->firstRelasi->prev = nullptr;
                }
            } else {
                r->prev->next = r->next;
                if (r->next != nullptr) {
                    r->next->prev = r->prev;
                }
            }
            delete r;

            if (p->firstRelasi == nullptr || p->info.luasWilayah - penguranganWilayah < 0) {
                p->info.luasWilayah = 0;
            } else {
                p->info.luasWilayah -= penguranganWilayah;
            }

            cout << "\nRelasi kota " << namaKota << " berhasil dihapus dari " << p->info.nama << endl;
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

        while (p != nullptr) {
            cout << num << ". " << p->info.nama << " (Luas: " << p->info.luasWilayah / 1000.0 << "k km2)" << endl;
            p = p->next;
            num++;
        }
    }
}

void printKota(ListKota L2) {
    if (L2.first == nullptr) {
        cout << "Tidak ada data kota" << endl;
    } else {
        adrKota k = L2.first;
        int num = 1;

        while (k != nullptr) {
            cout << num << ". " << k->info.nama << " (Luas: " << k->info.luasKota / 1000.0 << "k km2)" << endl;
            k = k->next;
            num++;
        }
    }
}

void printAll(ListNegara L) {
    if (L.first == nullptr) {
        cout << "Tidak ada data negara" << endl;
    } else {
        adrNegara p = L.first;
        while (p != nullptr) {
            cout << "Negara : " << p->info.nama << " (Luas: " << p->info.luasWilayah / 1000.0 << "k km2)" << endl;

            adrRelasi r = p->firstRelasi;
            if (r == nullptr) {
                cout << "   -> (Tidak ada kota)" << endl;
            } else {
                while (r != nullptr) {
                    cout << "   - Kota: " << r->kota->info.nama << " (Luas: " << r->kota->info.luasKota / 1000.0 << "k km2)" << endl;
                    r = r->next;
                }
            }
            p = p->next;
        }
    }
}

// Fitur tambahan
void sortNegaraByLuas(ListNegara &L1, bool ascending) {
    if (L1.first != nullptr && L1.first->next != nullptr) {
        bool swapped;
        adrNegara pointer;
        adrNegara lpointer = nullptr;

        do {
            swapped = false;
            pointer = L1.first;

            while (pointer->next != lpointer) {
                bool tukar;
                if (ascending) {
                    tukar = (pointer->info.luasWilayah > pointer->next->info.luasWilayah);
                } else {
                    tukar = (pointer->info.luasWilayah < pointer->next->info.luasWilayah);
                }

                if (tukar) {
                    Negara tempInfo = pointer->info;
                    pointer->info = pointer->next->info;
                    pointer->next->info = tempInfo;

                    adrRelasi tempRelasi = pointer->firstRelasi;
                    pointer->firstRelasi = pointer->next->firstRelasi;
                    pointer->next->firstRelasi = tempRelasi;

                    swapped = true;
                }
                pointer = pointer->next;
            }
            lpointer = pointer;
        } while (swapped);
    }
}

void sortKotaByLuas(ListKota &L2, bool ascending) {
    if (L2.first != nullptr && L2.first->next != nullptr) {
        bool swapped;
        adrKota pointer;
        adrKota lpointer = nullptr;

        do {
            swapped = false;
            pointer = L2.first;

            while (pointer->next != lpointer) {
                adrKota a = pointer;
                adrKota b = pointer->next;

                bool tukar;
                if (ascending) {
                    tukar = (a->info.luasKota > b->info.luasKota);
                } else {
                    tukar = (a->info.luasKota < b->info.luasKota);
                }

                if (tukar) {
                    adrKota prevNode = a->prev;
                    adrKota nextNode = b->next;

                    if (prevNode != nullptr) {
                        prevNode->next = b;
                    } else {
                        L2.first = b;
                    }

                    if (nextNode != nullptr) {
                        nextNode->prev = a;
                    } else {
                        L2.last = a;
                    }

                    b->prev = prevNode;
                    b->next = a;
                    a->prev = b;
                    a->next = nextNode;

                    swapped = true;

                } else {
                    pointer = pointer->next;
                }
            }
            lpointer = pointer;
        } while (swapped);
    }
}

void sortRelasiByLuas(adrNegara p, bool ascending) {
    if (p != nullptr && p->firstRelasi != nullptr && p->firstRelasi->next != nullptr) {
        bool swapped;
        adrRelasi pointer;
        adrRelasi lpointer = nullptr;

        do {
            swapped = false;
            pointer = p->firstRelasi;

            while (pointer->next != lpointer) {
                bool tukar;
                if (ascending) {
                    tukar = (pointer->kota->info.luasKota > pointer->next->kota->info.luasKota);
                } else {
                    tukar = (pointer->kota->info.luasKota < pointer->next->kota->info.luasKota);
                }

                if (tukar) {
                    adrKota temp = pointer->kota;
                    pointer->kota = pointer->next->kota;
                    pointer->next->kota = temp;

                    swapped = true;
                }
                pointer = pointer->next;
            }
            lpointer = pointer;
        } while (swapped);
    }
}

