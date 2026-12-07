#include <iostream>
#include "MLL.h"

using namespace std;

int main()
{
    ListNegara L;
    createList(L);

    adrNegara p1 = createParent("Indonesia", 1904569);

    adrNegara p2 = new elmNegara;
    p2->info.nama = "Jepang";
    p2->info.luasWilayah = 377975;
    p2->next = nullptr;
    p2->prev = nullptr;
    p2->firstKota = nullptr;

    L.first = p1;
    L.last = p2;
    p1->next = p2;
    p2->prev = p1;

    adrKota k1 = createChild("Jakarta", 661.5);

    adrKota k2 = new elmKota;
    k2->info.nama = "Bandung";
    k2->info.luasKota = 167.3;
    k2->next = nullptr;
    k2->prev = nullptr;

    p1->firstKota = k1;
    k1->next = k2;
    k2->prev = k1;

    adrKota k3 = new elmKota;
    k3->info.nama = "Tokyo";
    k3->info.luasKota = 2194;
    k3->next = nullptr;
    k3->prev = nullptr;
    p2->firstKota = k3;

    string namaNegara, namaKota;

    cout << "===== DATA NEGARA =====" << endl;
    printAll(L);
    cout << "=============================" << endl;

    cout << "\n=== CARI DATA NEGARA (FIND PARENT) ===" << endl;
    cout << "Masukkan Nama Negara yang dicari: ";
    getline(cin >> ws, namaNegara);

    adrNegara hasilNegara = findParent(L, namaNegara);
    if (hasilNegara != nullptr) {
        cout << "[Ditemukan] Negara: " << hasilNegara->info.nama
             << " (Luas: " << hasilNegara->info.luasWilayah << " km2)" << endl;

        cout << "\n=== CARI DATA KOTA (FIND CHILD) ===" << endl;
        cout << "Masukkan Nama Kota di " << hasilNegara->info.nama << " yang dicari: ";
        getline(cin >> ws, namaKota);

        adrKota hasilKota = findChild(hasilNegara, namaKota);
        if (hasilKota != nullptr) {
            cout << "[Ditemukan] Kota: " << hasilKota->info.nama
                 << " (Luas: " << hasilKota->info.luasKota << " km2)" << endl;
        } else {
            cout << "[Tidak Ditemukan] Kota '" << namaKota << "' tidak ada di " << hasilNegara->info.nama << "." << endl;
        }

        cout << "\n=== HAPUS DATA KOTA (DELETE CHILD) ===" << endl;
        cout << "Masukkan Nama Kota di " << hasilNegara->info.nama << " yang ingin dihapus: ";
        getline(cin >> ws, namaKota);
        deleteChild(hasilNegara, namaKota);

    } else {
        cout << "[Tidak Ditemukan] Negara '" << namaNegara << "' tidak ada dalam data." << endl;
    }

    cout << "\n=== HAPUS DATA NEGARA (DELETE PARENT) ===" << endl;
    cout << "Masukkan Nama Negara yang ingin dihapus: ";
    getline(cin >> ws, namaNegara);
    deleteParent(L, namaNegara);

    printAll(L);

    cout << "\n=== PENGUJIAN SELESAI ===" << endl;
    return 0;
}
