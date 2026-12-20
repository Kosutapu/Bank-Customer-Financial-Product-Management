#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

typedef struct elmNasabah *addressNasabah;

struct infotypeNasabah {
    string idNasabah;
    string nama;
    string noTelp;
};

struct elmNasabah {
    infotypeNasabah info;
    addressNasabah next;
};

struct ListNasabah {
    addressNasabah first;
};

typedef struct elmBST *addressBST;

struct elmBST {
    string key;
    addressNasabah nasabah;
    addressBST left;
    addressBST right;
};

typedef addressBST BST;

typedef struct elmProduk *addressProduk;

struct infotypeProduk {
    string kodeProduk;
    string namaProduk;
    string jenisProduk;
};

struct elmProduk {
    infotypeProduk info;
    addressProduk next;
};

struct ListProduk {
    addressProduk first;
};

typedef struct elmRelasi *addressRelasi;

struct elmRelasi {
    addressNasabah parent;
    addressProduk child;
    addressRelasi next;
    addressRelasi prev;
};

struct ListRelasi {
    addressRelasi first;
    addressRelasi last;
};

void createListNasabah(ListNasabah &L);
void createListProduk(ListProduk &L);
void createListRelasi(ListRelasi &L);

addressNasabah createElmNasabah(infotypeNasabah x);
addressProduk createElmProduk(infotypeProduk x);
addressRelasi createElmRelasi(addressNasabah P, addressProduk C);

void insertFirstNasabah(ListNasabah &L, addressNasabah P);
void insertFirstProduk(ListProduk &L, addressProduk P);
void insertLastRelasi(ListRelasi &L, addressRelasi R);

addressNasabah findNasabah(ListNasabah L, string idNasabah);
addressProduk findProduk(ListProduk L, string kodeProduk);
addressRelasi findRelasi(ListRelasi L, addressNasabah P, addressProduk C);

void editNasabah(ListNasabah &L, string idNasabah, string namaBaru, string noTelpBaru);
void editProduk(ListProduk &L, string kodeProduk, string namaBaru, string jenisBaru);

void deleteNasabah(ListNasabah &L, ListRelasi &LR, string idNasabah);
void deleteProduk(ListProduk &L, ListRelasi &LR, string kodeProduk);
void deleteRelasi(ListRelasi &L, addressNasabah P, addressProduk C);

void showAllNasabah(ListNasabah L);
void showAllProduk(ListProduk L);
void showProdukNasabah(ListRelasi LR, addressNasabah P);
void showNasabahProduk(ListRelasi LR, addressProduk C);

int countProdukNasabah(ListRelasi LR, addressNasabah P);
int countNasabahProduk(ListRelasi LR, addressProduk C);


void createBST(BST &root);
addressBST alokasiBST(addressNasabah P);
BST insertBST(BST root, addressNasabah P);
addressNasabah searchBST(BST root, string idNasabah);
addressBST findMinBST(BST root);
BST deleteBST(BST root, string idNasabah);
void preOrderBST(BST root);
void inOrderBST(BST root);
void postOrderBST(BST root);
void destroyBST(BST &root);

#endif // MLL_H_INCLUDED
