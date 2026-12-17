#include <iostream>
#include "MLL.h"

using namespace std;

int main()
{
    ListNegara L;
    createList(L);

    const int n = 5;
    string namaNegara, namaKota;
    int jumlahKota;
    double luasKota;

    cout << "===== INPUT DATA 5 NEGARA =====" << endl;
    cout << "(Isi jumlah kota = 0 jika negara tidak memiliki kota)" << endl;

    for (int i = 1; i <= n; i++) {
        cout << "\n--- Negara ke-" << i << " ---" << endl;
        cout << "Nama Negara : ";
        getline(cin >> ws, namaNegara);

        // DIUBAH: createParent 1 parameter + insertParent
        adrNegara p = createParent(namaNegara);
        insertParent(L, p);

        cout << "Jumlah Kota : ";
        cin >> jumlahKota;

        for (int j = 1; j <= jumlahKota; j++) {
            cout << "  Nama Kota ke-" << j << "       : ";
            getline(cin >> ws, namaKota);
            cout << "  Luas Kota ke-" << j << " (km2) : ";
            cin >> luasKota;

            // DIUBAH: createChild + insertChild agar luasWilayah negara langsung bertambah
            adrKota k = createChild(namaKota, luasKota);
            insertChild(p, k);
        }
    }

    cout << "\n===== DATA NEGARA =====" << endl;
    printAll(L);
    cout << "=============================" << endl;

    cout << "\n=== CARI DATA NEGARA (FIND PARENT) ===" << endl;
    cout << "Masukkan Nama Negara yang dicari: ";
    getline(cin >> ws, namaNegara);

    adrNegara hasilNegara = findParent(L, namaNegara);
    if (hasilNegara != nullptr) {
        // DIUBAH: dibagi 1000.0 & satuan ribu km2 agar konsisten dengan printAll
        cout << "[Ditemukan] Negara: " << hasilNegara->info.nama
             << " (Luas: " << hasilNegara->info.luasWilayah / 1000.0 << " ribu km2)" << endl;

        cout << "\n=== CARI DATA KOTA (FIND CHILD) ===" << endl;
        cout << "Masukkan Nama Kota di " << hasilNegara->info.nama << " yang dicari: ";
        getline(cin >> ws, namaKota);

        adrKota hasilKota = findChild(hasilNegara, namaKota);
        if (hasilKota != nullptr) {
            // DIUBAH: dibagi 1000.0 & satuan ribu km2 agar konsisten dengan printAll
            cout << "[Ditemukan] Kota: " << hasilKota->info.nama
                 << " (Luas: " << hasilKota->info.luasKota / 1000.0 << " ribu km2)" << endl;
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

    cout << "\n===== DATA NEGARA TERBARU =====" << endl;
    printAll(L);

    cout << "\n=== PENGUJIAN SELESAI ===" << endl;
    return 0;
}
