#include <iostream>
#include "MLL.h"

using namespace std;

int main()
{
    ListNegara L1;
    ListKota L2;
    createListNegara(L1);
    createListKota(L2);

    int pilihan = -1;
    int pilihanArah;
    string namaNegara, namaKota;
    int jumlahKota;
    double luasKota;

    while (pilihan != 0) {
        cout << "\n=== MENU UTAMA ===" << endl;
        cout << "1.  Tampilkan Data Negara dan Kota (printAll)" << endl;
        cout << "2.  Tampilkan Data Negara" << endl;
        cout << "3.  Tampilkan Data Kota" << endl;
        cout << "4.  Tambah Data Negara" << endl;
        cout << "5.  Tambah Data Kota" << endl;
        cout << "6.  Hapus Data Negara" << endl;
        cout << "7.  Hapus Data Kota" << endl;
        cout << "8.  Tambah Relasi" << endl;
        cout << "9.  Hapus Relasi" << endl;
        cout << "10. Sort List Luas Negara" << endl;
        cout << "11. Sort List Luas Kota" << endl;
        cout << "12. Sort Relasi Kota per Negara" << endl;
        cout << "0.  Keluar" << endl;
        cout << "\nPilih menu: ";
        cin >> pilihan;
        cout << endl;

        switch (pilihan) {
            case 1:
                cout << "\n=== Data negara dan kota ===" << endl;
                printAll(L1);
                break;

            case 2:
                cout << "\n=== Data negara ===" << endl;
                printNegara(L1);
                break;

            case 3:
                cout << "\n=== Data kota ===" << endl;
                printKota(L2);
                break;

            case 4:
                cout << "Masukkan nama negara baru: ";
                cin >> namaNegara;
                if (findNegara(L1, namaNegara) != nullptr) {
                    cout << "-> Negara " << namaNegara << " sudah ada di L1." << endl;
                } else {
                    insertNegara(L1, createNegara(namaNegara));
                    cout << "-> Negara " << namaNegara << " berhasil ditambahkan." << endl;
                    cout << "\n=== Data negara ===" << endl;
                    printNegara(L1);
                }
                break;

            case 5:
                cout << "Masukkan nama kota baru: ";
                cin >> namaKota;
                if (findKota(L2, namaKota) != nullptr) {
                    cout << "-> Kota " << namaKota << " sudah ada di L2." << endl;
                } else {
                    cout << "Masukkan luas kota (km2): ";
                    cin >> luasKota;
                    insertKota(L2, createKota(namaKota, luasKota));
                    cout << "-> Kota " << namaKota << " berhasil ditambahkan ke L2." << endl;
                    cout << "\n=== Data kota ===" << endl;
                    printKota(L2);
                }
                break;

            case 6:
                cout << "Masukkan nama negara yang akan dihapus: ";
                cin >> namaNegara;
                deleteNegara(L1, namaNegara);
                break;

            case 7:
                cout << "Masukkan nama kota yang akan dihapus: ";
                cin >> namaKota;
                deleteKota(L1, L2, namaKota);
                break;

            case 8: {
                cout << "\n=== Data negara ===" << endl;
                printNegara(L1);
                cout << endl;
                cout << "Masukkan nama negara: ";
                cin >> namaNegara;
                cout << endl;
                cout << "\n=== Data kota ===" << endl;
                printKota(L2);
                cout << endl;
                cout << "Masukkan nama kota: ";
                cin >> namaKota;

                adrNegara p = findNegara(L1, namaNegara);
                adrKota k = findKota(L2, namaKota);
                insertRelasi(p, k);
                break;
            }

            case 9: {
                cout << "\n=== Data negara dan kota ===" << endl;
                printAll(L1);
                cout << endl;
                cout << "Masukkan nama negara: ";
                cin >> namaNegara;
                cout << endl;
                cout << "\n=== Data negara dan kota ===" << endl;
                printAll(L1);
                cout << endl;
                cout << "Masukkan nama kota yang relasinya ingin dihapus: ";
                cin >> namaKota;

                adrNegara p = findNegara(L1, namaNegara);
                deleteRelasi(p, namaKota);
                break;
            }

            case 10:
                cout << "Urutan (1. Ascending | 2. Descending): ";
                cin >> pilihanArah;
                if (pilihanArah == 1 || pilihanArah == 2) {
                    sortNegaraByLuas(L1, pilihanArah == 1);
                    cout << "\n-> List negara berhasil diurutkan." << endl;
                    cout << "\n=== Data negara ===" << endl;
                    printNegara(L1);
                } else {
                    cout << "-> Pilihan urutan tidak valid!" << endl;
                }
                break;

            case 11:
                cout << "Urutan (1. Ascending | 2. Descending): ";
                cin >> pilihanArah;
                if (pilihanArah == 1 || pilihanArah == 2) {
                    sortKotaByLuas(L2, pilihanArah == 1);
                    cout << "\n-> List kota berhasil diurutkan." << endl;
                    cout << "\n=== Data kota ===" << endl;
                    printKota(L2);
                } else {
                    cout << "-> Pilihan urutan tidak valid!" << endl;
                }
                break;

            case 12: {
                cout << "\n=== Data negara dan kota ===" << endl;
                printAll(L1);
                cout << endl;
                cout << "Masukkan nama negara: ";
                cin >> namaNegara;
                adrNegara p = findNegara(L1, namaNegara);

                if (p == nullptr) {
                    cout << "-> Negara tidak ditemukan." << endl;
                } else {
                    cout << "Urutan (1. Ascending | 2. Descending): ";
                    cin >> pilihanArah;

                    if (pilihanArah == 1 || pilihanArah == 2) {
                        sortRelasiByLuas(p, pilihanArah == 1);
                        cout << "\n-> Relasi kota di " << namaNegara << " berhasil diurutkan." << endl;
                        printAll(L1);
                    } else {
                        cout << "-> Pilihan urutan tidak valid!" << endl;
                    }
                }
                break;
            }

            case 0:
                cout << "\n=== PENGUJIAN SELESAI ===" << endl;
                break;

            default:
                cout << "-> Pilihan tidak valid! Silakan coba lagi." << endl;
        }
    }
    return 0;
}
