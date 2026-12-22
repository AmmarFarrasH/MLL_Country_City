#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>

using namespace std;

struct Negara {
    string nama;
    double luasWilayah;
};

struct Kota {
    string nama;
    double luasKota;
};

typedef struct elmNegara *adrNegara;
typedef struct elmKota *adrKota;
typedef struct elmRelasi *adrRelasi;

struct elmNegara {
    Negara info;
    adrNegara next;
    adrNegara prev;
    adrRelasi firstRelasi;
};

struct elmKota {
    Kota info;
    adrKota next;
    adrKota prev;
};

struct elmRelasi {
    adrKota kota;
    adrRelasi next;
    adrRelasi prev;
};

struct ListNegara {
    adrNegara first;
    adrNegara last;
};

struct ListKota {
    adrKota first;
    adrKota last;
};

// Parent
void createListNegara(ListNegara &L1);
adrNegara createNegara(string nama);
void insertNegara(ListNegara &L1, adrNegara p);
adrNegara findNegara(ListNegara L1, string namaNegara);
void deleteNegara(ListNegara &L1, string namaNegara);

// Child
void createListKota(ListKota &L2);
adrKota createKota(string nama, double luasKota);
void insertKota(ListKota &L2, adrKota k);
adrKota findKota(ListKota L2, string namaKota);
void deleteKota(ListNegara &L, ListKota &L2, string namaKota);

// Relasi
adrRelasi createRelasi(adrKota);
void insertRelasi(adrNegara p, adrKota k);
void deleteRelasi(adrNegara p, string namaKota);
adrRelasi findRelasi(adrNegara p, string namaKota);

// Print
void printNegara(ListNegara L1);
void printKota(ListKota L2);
void printAll(ListNegara L1);

// Fitur tambahan
void sortNegaraByLuas(ListNegara &L1, bool ascending);
void sortKotaByLuas(ListKota &L2, bool ascending);
void sortRelasiByLuas(adrNegara p, bool ascending);

#endif // MLL_H_INCLUDED
