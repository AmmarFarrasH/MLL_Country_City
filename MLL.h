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

struct elmNegara {
    Negara info;
    adrNegara next;
    adrNegara prev;
    adrKota firstKota;
};

struct elmKota {
    Kota info;
    adrKota next;
    adrKota prev;
};

struct ListNegara {
    adrNegara first;
    adrNegara last;
};

// Parent
void createList(ListNegara &L);
adrNegara createParent(string nama, double luasWilayah);
void insertParent(ListNegara &L, adrNegara p);
void deleteParent(ListNegara &L, string namaNegara);
adrNegara findParent(ListNegara L, string namaNegara);
void sortNegaraByLuas(ListNegara &L);

// Child
adrKota createChild(string nama, double luasKota);
void insertChild(adrNegara p, adrKota k);
void deleteChild(adrNegara p, string namaKota);
adrKota findChild(adrNegara p, string namaKota);
void sortKotaByLuas(adrNegara P);

// Print
void printAll(ListNegara L);

#endif // MLL_H_INCLUDED
