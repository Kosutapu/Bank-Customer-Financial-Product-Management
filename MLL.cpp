#include "MLL.h"

void createListNasabah(ListNasabah &L) {
    /* I.S. Sembarang
       F.S. Terbentuk list nasabah L kosong (first = nullptr) */
    L.first = nullptr;
}

void createListProduk(ListProduk &L) {
    /* I.S. Sembarang
       F.S. Terbentuk list produk L kosong (first = nullptr) */
    L.first = nullptr;
}

void createListRelasi(ListRelasi &L) {
    /* I.S. Sembarang
       F.S. Terbentuk doubly linked list relasi L kosong (first = nullptr, last = nullptr) */
    L.first = nullptr;
    L.last = nullptr;
}

addressNasabah createElmNasabah(infotypeNasabah x) {
    /* I.S. Terdefinisi data nasabah x
       F.S. Mengembalikan alamat elemen nasabah baru dengan info = x dan next = nullptr */
    addressNasabah P = new elmNasabah;
    P->info = x;
    P->next = nullptr;
    return P;
}

addressProduk createElmProduk(infotypeProduk x) {
    /* I.S. Terdefinisi data produk x
       F.S. Mengembalikan alamat elemen produk baru dengan info = x dan next = nullptr */
    addressProduk P = new elmProduk;
    P->info = x;
    P->next = nullptr;
    return P;
}

addressRelasi createElmRelasi(addressNasabah P, addressProduk C) {
    /* I.S. Terdefinisi alamat nasabah P dan alamat produk C
       F.S. Mengembalikan alamat elemen relasi baru yang menghubungkan P dan C */
    addressRelasi R = new elmRelasi;
    R->parent = P;
    R->child = C;
    R->next = nullptr;
    R->prev = nullptr;
    return R;
}

void insertFirstNasabah(ListNasabah &L, addressNasabah P) {
    /* I.S. List nasabah L mungkin kosong, P adalah alamat elemen nasabah baru
       F.S. Elemen P disisipkan sebagai elemen pertama pada list L */
    if (L.first == nullptr) {
        L.first = P;
    } else {
        P->next = L.first;
        L.first = P;
    }
}

void insertFirstProduk(ListProduk &L, addressProduk P) {
    /* I.S. List produk L mungkin kosong, P adalah alamat elemen produk baru
       F.S. Elemen P disisipkan sebagai elemen pertama pada list L */
    if (L.first == nullptr) {
        L.first = P;
    } else {
        P->next = L.first;
        L.first = P;
    }
}

void insertLastRelasi(ListRelasi &L, addressRelasi R) {
    /* I.S. List relasi L mungkin kosong, R adalah alamat elemen relasi baru
       F.S. Elemen R disisipkan sebagai elemen terakhir pada DLL L */
    if (L.first == nullptr) {
        L.first = R;
        L.last = R;
    } else {
        R->prev = L.last;
        L.last->next = R;
        L.last = R;
    }
}

addressNasabah findNasabah(ListNasabah L, string idNasabah) {
    /* I.S. List nasabah L mungkin kosong, terdefinisi idNasabah yang dicari
       F.S. Mengembalikan alamat nasabah jika ditemukan, atau nullptr jika tidak ditemukan */
    addressNasabah P = L.first;
    while (P != nullptr && P->info.idNasabah != idNasabah) {
        P = P->next;
    }
    return P;
}

addressProduk findProduk(ListProduk L, string kodeProduk) {
    /* I.S. List produk L mungkin kosong, terdefinisi kodeProduk yang dicari
       F.S. Mengembalikan alamat produk jika ditemukan, atau nullptr jika tidak ditemukan */
    addressProduk P = L.first;
    while (P != nullptr && P->info.kodeProduk != kodeProduk) {
        P = P->next;
    }
    return P;
}

addressRelasi findRelasi(ListRelasi L, addressNasabah P, addressProduk C) {
    /* I.S. List relasi L mungkin kosong, terdefinisi alamat nasabah P dan produk C
       F.S. Mengembalikan alamat relasi jika P dan C terhubung, atau nullptr jika tidak */
    addressRelasi R = L.first;
    while (R != nullptr && !(R->parent == P && R->child == C)) {
        R = R->next;
    }
    return R;
}

void editNasabah(ListNasabah &L, string idNasabah, string namaBaru, string noTelpBaru) {
    /* I.S. List nasabah L mungkin kosong, terdefinisi idNasabah, namaBaru, dan noTelpBaru
       F.S. Jika idNasabah ditemukan, nilai nama dan noTelp nasabah diperbarui */
    addressNasabah P = findNasabah(L, idNasabah);
    if (P != nullptr) {
        P->info.nama = namaBaru;
        P->info.noTelp = noTelpBaru;
        cout << "Data nasabah berhasil diubah: "
             << P->info.idNasabah << " | " << P->info.nama << " | " << P->info.noTelp << endl;
    } else {
        cout << "Nasabah tidak ditemukan." << endl;
    }
}

void editProduk(ListProduk &L, string kodeProduk, string namaBaru, string jenisBaru) {
    /* I.S. List produk L mungkin kosong, terdefinisi kodeProduk, namaBaru, dan jenisBaru
       F.S. Jika kodeProduk ditemukan, nilai namaProduk dan jenisProduk diperbarui */
    addressProduk C = findProduk(L, kodeProduk);
    if (C != nullptr) {
        C->info.namaProduk = namaBaru;
        C->info.jenisProduk = jenisBaru;
        cout << "Data produk berhasil diubah: "
             << C->info.kodeProduk << " | " << C->info.namaProduk << " | " << C->info.jenisProduk << endl;
    } else {
        cout << "Produk tidak ditemukan." << endl;
    }
}

void deleteRelasi(ListRelasi &L, addressNasabah P, addressProduk C) {
    /* I.S. List relasi L mungkin kosong, terdefinisi alamat nasabah P dan produk C
       F.S. Elemen relasi yang menghubungkan P dan C dihapus dari DLL L jika ada */
    addressRelasi R = findRelasi(L, P, C);
    if (R != nullptr) {
        if (R == L.first && R == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else if (R == L.first) {
            L.first = R->next;
            L.first->prev = nullptr;
        } else if (R == L.last) {
            L.last = R->prev;
            L.last->next = nullptr;
        } else {
            R->prev->next = R->next;
            R->next->prev = R->prev;
        }
        R->parent = nullptr;
        R->child = nullptr;
        R->next = nullptr;
        R->prev = nullptr;
        delete R;
        cout << "Relasi berhasil dihapus." << endl;
    } else {
        cout << "Relasi tidak ditemukan." << endl;
    }
}

void deleteNasabah(ListNasabah &L, ListRelasi &LR, string idNasabah) {
    /* I.S. List L dan LR mungkin kosong, terdefinisi idNasabah yang akan dihapus
       F.S. Seluruh relasi nasabah terkait dihapus dari LR, lalu nasabah dihapus dari L */
    addressNasabah P = findNasabah(L, idNasabah);
    if (P != nullptr) {
        addressRelasi R = LR.first;
        while (R != nullptr) {
            addressRelasi nextR = R->next;
            if (R->parent == P) {
                if (R == LR.first && R == LR.last) {
                    LR.first = nullptr;
                    LR.last = nullptr;
                } else if (R == LR.first) {
                    LR.first = R->next;
                    LR.first->prev = nullptr;
                } else if (R == LR.last) {
                    LR.last = R->prev;
                    LR.last->next = nullptr;
                } else {
                    R->prev->next = R->next;
                    R->next->prev = R->prev;
                }
                R->parent = nullptr;
                R->child = nullptr;
                R->next = nullptr;
                R->prev = nullptr;
                delete R;
            }
            R = nextR;
        }

        addressNasabah curr = L.first;
        addressNasabah prec = nullptr;
        while (curr != nullptr && curr != P) {
            prec = curr;
            curr = curr->next;
        }
        if (prec == nullptr) {
            L.first = P->next;
        } else {
            prec->next = P->next;
        }
        P->next = nullptr;
        delete P;
        cout << "Nasabah beserta seluruh relasinya berhasil dihapus." << endl;
    } else {
        cout << "Nasabah tidak ditemukan." << endl;
    }
}

void deleteProduk(ListProduk &L, ListRelasi &LR, string kodeProduk) {
    /* I.S. List L dan LR mungkin kosong, terdefinisi kodeProduk yang akan dihapus
       F.S. Seluruh relasi produk terkait dihapus dari LR, lalu produk dihapus dari L */
    addressProduk C = findProduk(L, kodeProduk);
    if (C != nullptr) {
        addressRelasi R = LR.first;
        while (R != nullptr) {
            addressRelasi nextR = R->next;
            if (R->child == C) {
                if (R == LR.first && R == LR.last) {
                    LR.first = nullptr;
                    LR.last = nullptr;
                } else if (R == LR.first) {
                    LR.first = R->next;
                    LR.first->prev = nullptr;
                } else if (R == LR.last) {
                    LR.last = R->prev;
                    LR.last->next = nullptr;
                } else {
                    R->prev->next = R->next;
                    R->next->prev = R->prev;
                }
                R->parent = nullptr;
                R->child = nullptr;
                R->next = nullptr;
                R->prev = nullptr;
                delete R;
            }
            R = nextR;
        }

        addressProduk curr = L.first;
        addressProduk prec = nullptr;
        while (curr != nullptr && curr != C) {
            prec = curr;
            curr = curr->next;
        }
        if (prec == nullptr) {
            L.first = C->next;
        } else {
            prec->next = C->next;
        }
        C->next = nullptr;
        delete C;
        cout << "Produk beserta seluruh relasinya berhasil dihapus." << endl;
    } else {
        cout << "Produk tidak ditemukan." << endl;
    }
}

void showAllNasabah(ListNasabah L) {
    /* I.S. List nasabah L mungkin kosong
       F.S. Menampilkan seluruh data nasabah secara ascending berdasarkan idNasabah */
    if (L.first == nullptr) {
        cout << "(List nasabah kosong)" << endl;
    } else {
        int n = 0;
        addressNasabah P = L.first;
        while (P != nullptr) {
            n++;
            P = P->next;
        }

        string batasBawah = "";
        int i = 0;
        while (i < n) {
            addressNasabah curr = L.first;
            addressNasabah minNode = nullptr;
            while (curr != nullptr) {
                if (curr->info.idNasabah > batasBawah) {
                    if (minNode == nullptr || curr->info.idNasabah < minNode->info.idNasabah) {
                        minNode = curr;
                    }
                }
                curr = curr->next;
            }
            if (minNode != nullptr) {
                cout << minNode->info.idNasabah << " | " << minNode->info.nama << " | " << minNode->info.noTelp << endl;
                batasBawah = minNode->info.idNasabah;
            }
            i++;
        }
    }
}

void showAllProduk(ListProduk L) {
    /* I.S. List produk L mungkin kosong
       F.S. Menampilkan seluruh data produk secara ascending berdasarkan kodeProduk */
    if (L.first == nullptr) {
        cout << "(List produk kosong)" << endl;
    } else {
        int n = 0;
        addressProduk P = L.first;
        while (P != nullptr) {
            n++;
            P = P->next;
        }

        string batasBawah = "";
        int i = 0;
        while (i < n) {
            addressProduk curr = L.first;
            addressProduk minNode = nullptr;
            while (curr != nullptr) {
                if (curr->info.kodeProduk > batasBawah) {
                    if (minNode == nullptr || curr->info.kodeProduk < minNode->info.kodeProduk) {
                        minNode = curr;
                    }
                }
                curr = curr->next;
            }
            if (minNode != nullptr) {
                cout << minNode->info.kodeProduk << " | " << minNode->info.namaProduk << " | " << minNode->info.jenisProduk << endl;
                batasBawah = minNode->info.kodeProduk;
            }
            i++;
        }
    }
}

void showProdukNasabah(ListRelasi LR, addressNasabah P) {
    /* I.S. List LR mungkin kosong, P adalah alamat nasabah yang valid
       F.S. Menampilkan semua produk yang dimiliki oleh nasabah P */
    if (P == nullptr) {
        cout << "Nasabah tidak valid." << endl;
    } else {
        cout << "Produk yang dimiliki oleh " << P->info.nama << " (" << P->info.idNasabah << "):" << endl;
        addressRelasi R = LR.first;
        bool ada = false;
        while (R != nullptr) {
            if (R->parent == P) {
                cout << "  - " << R->child->info.kodeProduk << " | "
                     << R->child->info.namaProduk << " (" << R->child->info.jenisProduk << ")" << endl;
                ada = true;
            }
            R = R->next;
        }
        if (!ada) {
            cout << "  (Belum memiliki produk)" << endl;
        }
    }
}

void showNasabahProduk(ListRelasi LR, addressProduk C) {
    /* I.S. List LR mungkin kosong, C adalah alamat produk yang valid
       F.S. Menampilkan semua nasabah yang menggunakan produk C */
    if (C == nullptr) {
        cout << "Produk tidak valid." << endl;
    } else {
        cout << "Nasabah yang memiliki produk " << C->info.namaProduk << " (" << C->info.kodeProduk << "):" << endl;
        addressRelasi R = LR.first;
        bool ada = false;
        while (R != nullptr) {
            if (R->child == C) {
                cout << "  - " << R->parent->info.idNasabah << " | "
                     << R->parent->info.nama << " (" << R->parent->info.noTelp << ")" << endl;
                ada = true;
            }
            R = R->next;
        }
        if (!ada) {
            cout << "  (Belum ada nasabah yang mengambil produk ini)" << endl;
        }
    }
}

int countProdukNasabah(ListRelasi LR, addressNasabah P) {
    /* I.S. List LR mungkin kosong, P terdefinisi
       F.S. Mengembalikan jumlah produk yang dimiliki oleh nasabah P */
    int count = 0;
    addressRelasi R = LR.first;
    while (R != nullptr) {
        if (R->parent == P) {
            count++;
        }
        R = R->next;
    }
    return count;
}

int countNasabahProduk(ListRelasi LR, addressProduk C) {
    /* I.S. List LR mungkin kosong, C terdefinisi
       F.S. Mengembalikan jumlah nasabah yang mengambil produk C */
    int count = 0;
    addressRelasi R = LR.first;
    while (R != nullptr) {
        if (R->child == C) {
            count++;
        }
        R = R->next;
    }
    return count;
}


/* ========================= BINARY SEARCH TREE ========================= */

void createBST(BST &root) {
    /* I.S. root sembarang
       F.S. Terbentuk BST kosong dengan root = nullptr */
    root = nullptr;
}

addressBST alokasiBST(addressNasabah P) {
    /* I.S. P menunjuk ke node nasabah yang valid
       F.S. Menghasilkan node BST baru yang menyimpan ID dan alamat nasabah P */
    addressBST Q = new elmBST;
    Q->key = P->info.idNasabah;
    Q->nasabah = P;
    Q->left = nullptr;
    Q->right = nullptr;
    return Q;
}

BST insertBST(BST root, addressNasabah P) {
    /* I.S. root adalah BST yang mungkin kosong dan P adalah nasabah valid
       F.S. Node indeks nasabah P dimasukkan sesuai aturan BST; ID duplikat diabaikan */
    if (P != nullptr) {
        if (root == nullptr) {
            root = alokasiBST(P);
        } else if (P->info.idNasabah < root->key) {
            root->left = insertBST(root->left, P);
        } else if (P->info.idNasabah > root->key) {
            root->right = insertBST(root->right, P);
        }
    }
    return root;
}

addressNasabah searchBST(BST root, string idNasabah) {
    /* I.S. root adalah BST yang mungkin kosong dan idNasabah terdefinisi
       F.S. Mengembalikan alamat node nasabah jika ID ditemukan, selain itu nullptr */
    if (root == nullptr) {
        return nullptr;
    }
    if (idNasabah == root->key) {
        return root->nasabah;
    }
    if (idNasabah < root->key) {
        return searchBST(root->left, idNasabah);
    }
    return searchBST(root->right, idNasabah);
}

addressBST findMinBST(BST root) {
    /* I.S. root menunjuk ke BST tidak kosong
       F.S. Mengembalikan node dengan key terkecil pada subtree tersebut */
    addressBST P = root;
    if (P != nullptr) {
        while (P->left != nullptr) {
            P = P->left;
        }
    }
    return P;
}

BST deleteBST(BST root, string idNasabah) {
    /* I.S. root adalah BST yang mungkin kosong dan idNasabah terdefinisi
       F.S. Node indeks dengan key idNasabah dihapus; node nasabah pada MLL tidak dihapus */
    if (root == nullptr) {
        return root;
    }

    if (idNasabah < root->key) {
        root->left = deleteBST(root->left, idNasabah);
    } else if (idNasabah > root->key) {
        root->right = deleteBST(root->right, idNasabah);
    } else {
        addressBST temp = nullptr;

        if (root->left == nullptr) {
            temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            temp = root->left;
            delete root;
            return temp;
        }

        /* Dua child: gunakan inorder successor (nilai terkecil subtree kanan). */
        temp = findMinBST(root->right);
        root->key = temp->key;
        root->nasabah = temp->nasabah;
        root->right = deleteBST(root->right, temp->key);
    }
    return root;
}

void preOrderBST(BST root) {
    /* I.S. root adalah BST yang mungkin kosong
       F.S. Menampilkan key BST dengan urutan Root-Left-Right */
    if (root != nullptr) {
        cout << root->key;
        if (root->nasabah != nullptr) {
            cout << " | " << root->nasabah->info.nama << " | "
                 << root->nasabah->info.noTelp;
        }
        cout << endl;
        preOrderBST(root->left);
        preOrderBST(root->right);
    }
}

void inOrderBST(BST root) {
    /* I.S. root adalah BST yang mungkin kosong
       F.S. Menampilkan key BST dengan urutan Left-Root-Right (ascending) */
    if (root != nullptr) {
        inOrderBST(root->left);
        cout << root->key;
        if (root->nasabah != nullptr) {
            cout << " | " << root->nasabah->info.nama << " | "
                 << root->nasabah->info.noTelp;
        }
        cout << endl;
        inOrderBST(root->right);
    }
}

void postOrderBST(BST root) {
    /* I.S. root adalah BST yang mungkin kosong
       F.S. Menampilkan key BST dengan urutan Left-Right-Root */
    if (root != nullptr) {
        postOrderBST(root->left);
        postOrderBST(root->right);
        cout << root->key;
        if (root->nasabah != nullptr) {
            cout << " | " << root->nasabah->info.nama << " | "
                 << root->nasabah->info.noTelp;
        }
        cout << endl;
    }
}

void destroyBST(BST &root) {
    /* I.S. root adalah BST yang mungkin kosong
       F.S. Seluruh node indeks BST dibebaskan; data nasabah pada MLL tetap dipertahankan */
    if (root != nullptr) {
        destroyBST(root->left);
        destroyBST(root->right);
        delete root;
        root = nullptr;
    }
}
