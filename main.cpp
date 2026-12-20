#include "MLL.h"

int main() {
    ListNasabah LN;
    ListProduk LP;
    ListRelasi LR;
    BST rootBST;

    createListNasabah(LN);
    createListProduk(LP);
    createListRelasi(LR);
    createBST(rootBST);

    int pilihan = -1;
    string idNasabah, kodeProduk;

    while (pilihan != 0) {
        cout << endl;
        cout << "=======================================================" << endl;
        cout << "       SISTEM MANAJEMEN NASABAH & PRODUK (MLL-02)      " << endl;
        cout << "=======================================================" << endl;
        cout << "Catatan: Jika input mengandung spasi, gunakan underscore (_)" << endl;
        cout << "-------------------------------------------------------" << endl;
        cout << "1.  Tambah Nasabah (Insert First)" << endl;
        cout << "2.  Tambah Produk (Insert First)" << endl;
        cout << "3.  Hubungkan Nasabah dengan Produk (Insert Last Relasi)" << endl;
        cout << "4.  Edit Nasabah" << endl;
        cout << "5.  Edit Produk" << endl;
        cout << "6.  Cari Nasabah" << endl;
        cout << "7.  Cari Produk" << endl;
        cout << "8.  Tampilkan Semua Nasabah (Ascending)" << endl;
        cout << "9.  Tampilkan Semua Produk (Ascending)" << endl;
        cout << "10. Tampilkan Produk yang Dimiliki Nasabah Tertentu" << endl;
        cout << "11. Tampilkan Nasabah yang Memiliki Produk Tertentu" << endl;
        cout << "12. Hitung Jumlah Produk Nasabah Tertentu" << endl;
        cout << "13. Hitung Jumlah Nasabah pada Produk Tertentu" << endl;
        cout << "14. Putus Hubungan (Delete Relasi)" << endl;
        cout << "15. Hapus Nasabah" << endl;
        cout << "16. Hapus Produk" << endl;
        cout << "17. Tampilkan BST (Preorder)" << endl;
        cout << "18. Tampilkan BST (Inorder / Ascending)" << endl;
        cout << "19. Tampilkan BST (Postorder)" << endl;
        cout << "0.  Keluar" << endl;
        cout << "-------------------------------------------------------" << endl;
        cout << "Pilihan menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            infotypeNasabah x;
            cout << "(Gunakan '_' jika ada spasi, misal: Keiko_Putri)" << endl;
            cout << "ID Nasabah : "; cin >> x.idNasabah;
            cout << "Nama       : "; cin >> x.nama;
            cout << "No. Telp   : "; cin >> x.noTelp;
            if (findNasabah(LN, x.idNasabah) == nullptr) {
                insertFirstNasabah(LN, createElmNasabah(x));
                rootBST = insertBST(rootBST, findNasabah(LN, x.idNasabah));
                cout << "Nasabah berhasil ditambahkan." << endl;
            } else {
                cout << "Gagal: ID Nasabah sudah terdaftar." << endl;
            }

        } else if (pilihan == 2) {
            infotypeProduk x;
            cout << "(Gunakan '_' jika ada spasi, misal: Tabungan_Emas)" << endl;
            cout << "Kode Produk  : "; cin >> x.kodeProduk;
            cout << "Nama Produk  : "; cin >> x.namaProduk;
            cout << "Jenis Produk : "; cin >> x.jenisProduk;
            if (findProduk(LP, x.kodeProduk) == nullptr) {
                insertFirstProduk(LP, createElmProduk(x));
                cout << "Produk berhasil ditambahkan." << endl;
            } else {
                cout << "Gagal: Kode Produk sudah terdaftar." << endl;
            }

        } else if (pilihan == 3) {
            cout << "ID Nasabah  : "; cin >> idNasabah;
            cout << "Kode Produk : "; cin >> kodeProduk;
            addressNasabah P = findNasabah(LN, idNasabah);
            addressProduk C = findProduk(LP, kodeProduk);
            if (P != nullptr && C != nullptr) {
                if (findRelasi(LR, P, C) == nullptr) {
                    insertLastRelasi(LR, createElmRelasi(P, C));
                    cout << "Relasi berhasil ditambahkan." << endl;
                } else {
                    cout << "Gagal: Nasabah sudah memiliki produk tersebut." << endl;
                }
            } else {
                cout << "Gagal: ID Nasabah atau Kode Produk tidak ditemukan." << endl;
            }

        } else if (pilihan == 4) {
            string namaBaru, noTelpBaru;
            cout << "ID Nasabah yang diedit : "; cin >> idNasabah;
            if (findNasabah(LN, idNasabah) != nullptr) {
                cout << "(Gunakan '_' jika ada spasi)" << endl;
                cout << "Nama Baru              : "; cin >> namaBaru;
                cout << "No. Telp Baru          : "; cin >> noTelpBaru;
                editNasabah(LN, idNasabah, namaBaru, noTelpBaru);
            } else {
                cout << "Nasabah tidak ditemukan." << endl;
            }

        } else if (pilihan == 5) {
            string namaBaru, jenisBaru;
            cout << "Kode Produk yang diedit : "; cin >> kodeProduk;
            if (findProduk(LP, kodeProduk) != nullptr) {
                cout << "(Gunakan '_' jika ada spasi)" << endl;
                cout << "Nama Produk Baru        : "; cin >> namaBaru;
                cout << "Jenis Produk Baru       : "; cin >> jenisBaru;
                editProduk(LP, kodeProduk, namaBaru, jenisBaru);
            } else {
                cout << "Produk tidak ditemukan." << endl;
            }

        } else if (pilihan == 6) {
            cout << "Masukkan ID Nasabah: "; cin >> idNasabah;
            addressNasabah P = searchBST(rootBST, idNasabah);
            if (P != nullptr) {
                cout << "Ditemukan -> " << P->info.idNasabah << " | "
                     << P->info.nama << " | " << P->info.noTelp << endl;
            } else {
                cout << "Nasabah tidak ditemukan." << endl;
            }

        } else if (pilihan == 7) {
            cout << "Masukkan Kode Produk: "; cin >> kodeProduk;
            addressProduk C = findProduk(LP, kodeProduk);
            if (C != nullptr) {
                cout << "Ditemukan -> " << C->info.kodeProduk << " | "
                     << C->info.namaProduk << " | " << C->info.jenisProduk << endl;
            } else {
                cout << "Produk tidak ditemukan." << endl;
            }

        } else if (pilihan == 8) {
            cout << endl << "--- DAFTAR NASABAH (ASCENDING) ---" << endl;
            showAllNasabah(LN);

        } else if (pilihan == 9) {
            cout << endl << "--- DAFTAR PRODUK (ASCENDING) ---" << endl;
            showAllProduk(LP);

        } else if (pilihan == 10) {
            cout << "Masukkan ID Nasabah: "; cin >> idNasabah;
            addressNasabah P = findNasabah(LN, idNasabah);
            if (P != nullptr) {
                showProdukNasabah(LR, P);
            } else {
                cout << "Nasabah tidak ditemukan." << endl;
            }

        } else if (pilihan == 11) {
            cout << "Masukkan Kode Produk: "; cin >> kodeProduk;
            addressProduk C = findProduk(LP, kodeProduk);
            if (C != nullptr) {
                showNasabahProduk(LR, C);
            } else {
                cout << "Produk tidak ditemukan." << endl;
            }

        } else if (pilihan == 12) {
            cout << "Masukkan ID Nasabah: "; cin >> idNasabah;
            addressNasabah P = findNasabah(LN, idNasabah);
            if (P != nullptr) {
                cout << "Jumlah produk milik " << P->info.nama << ": "
                     << countProdukNasabah(LR, P) << " produk." << endl;
            } else {
                cout << "Nasabah tidak ditemukan." << endl;
            }

        } else if (pilihan == 13) {
            cout << "Masukkan Kode Produk: "; cin >> kodeProduk;
            addressProduk C = findProduk(LP, kodeProduk);
            if (C != nullptr) {
                cout << "Jumlah nasabah pada produk " << C->info.namaProduk << ": "
                     << countNasabahProduk(LR, C) << " nasabah." << endl;
            } else {
                cout << "Produk tidak ditemukan." << endl;
            }

        } else if (pilihan == 14) {
            cout << "ID Nasabah  : "; cin >> idNasabah;
            cout << "Kode Produk : "; cin >> kodeProduk;
            addressNasabah P = findNasabah(LN, idNasabah);
            addressProduk C = findProduk(LP, kodeProduk);
            if (P != nullptr && C != nullptr) {
                deleteRelasi(LR, P, C);
            } else {
                cout << "ID Nasabah atau Kode Produk tidak ditemukan." << endl;
            }

        } else if (pilihan == 15) {
            cout << "ID Nasabah yang akan dihapus: "; cin >> idNasabah;
            rootBST = deleteBST(rootBST, idNasabah);
            deleteNasabah(LN, LR, idNasabah);

        } else if (pilihan == 16) {
            cout << "Kode Produk yang akan dihapus: "; cin >> kodeProduk;
            deleteProduk(LP, LR, kodeProduk);

        } else if (pilihan == 17) {
            cout << endl << "--- BST PREORDER (ROOT-LEFT-RIGHT) ---" << endl;
            if (rootBST == nullptr) {
                cout << "(BST kosong)" << endl;
            } else {
                preOrderBST(rootBST);
            }

        } else if (pilihan == 18) {
            cout << endl << "--- BST INORDER (LEFT-ROOT-RIGHT) ---" << endl;
            if (rootBST == nullptr) {
                cout << "(BST kosong)" << endl;
            } else {
                inOrderBST(rootBST);
            }

        } else if (pilihan == 19) {
            cout << endl << "--- BST POSTORDER (LEFT-RIGHT-ROOT) ---" << endl;
            if (rootBST == nullptr) {
                cout << "(BST kosong)" << endl;
            } else {
                postOrderBST(rootBST);
            }

        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    destroyBST(rootBST);
    cout << "Program selesai." << endl;
    return 0;
}
