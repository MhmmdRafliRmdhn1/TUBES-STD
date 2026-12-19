#ifndef MLL_H_INCLUDED // cegah file header di-include dua kali
#define MLL_H_INCLUDED

#include <iostream> // untuk cin dan cout
#include <string>   // untuk tipe data string
using namespace std; // agar tidak perlu menulis std:: berulang kali

// ===== Deklarasi alias pointer (seperti typedef address di Modul 4 dan 10) =====
typedef struct elmKlub *adrKlub;       // pointer menuju node klub (PARENT)
typedef struct elmPemain *adrPemain;   // pointer menuju node pemain (CHILD)
typedef struct elmRiwayat *adrRiwayat; // pointer menuju node riwayat klub

// ===== Data (info) =====
struct Klub {          // data sebuah klub sepakbola
    int id;            // ID klub
    string nama;       // nama klub
    string kota;       // kota asal klub
};

struct Pemain {        // data sebuah pemain bola
    int id;            // ID pemain (dipakai sebagai key di BST)
    int nomor;         // nomor punggung
    string nama;       // nama pemain
    string posisi;     // posisi utama (Kiper/Bek/Gelandang/Penyerang)
    long long nilaiPasar; // nilai pasar pemain dalam GBP
};

// ===== Node-node =====
struct elmRiwayat {    // satu catatan riwayat klub milik pemain
    string namaKlub;   // nama klub yang pernah dibela
    string kota;       // kota klub tersebut
    adrRiwayat next;   // menuju catatan riwayat berikutnya
};

struct elmPemain {     // node child (doubly linked list)
    Pemain info;       // data pemain
    adrPemain next;    // pemain berikutnya dalam skuad
    adrPemain prev;    // pemain sebelumnya dalam skuad
    adrKlub klubAktif; // klub tempat pemain bermain saat ini
    adrRiwayat firstRiwayat; // awal list riwayat klub pemain
};

struct elmKlub {       // node parent (doubly linked list)
    Klub info;         // data klub
    adrKlub next;      // klub berikutnya
    adrKlub prev;      // klub sebelumnya
    adrPemain firstPemain; // awal list pemain (child) milik klub ini
};

struct ListKlub {      // list parent
    adrKlub first;     // klub pertama
    adrKlub last;      // klub terakhir
};

// ===== Prototipe fungsi =====
void createListKlub(ListKlub &L);                       // membuat list klub kosong
bool isEmptyKlub(ListKlub L);                           // cek list klub kosong
bool isEmptyPemain(adrKlub k);                          // cek skuad klub kosong
adrKlub createElemenKlub(int id, string nama, string kota);  // alokasi node klub
adrPemain createElemenPemain(Pemain data);              // alokasi node pemain
void addKlub(ListKlub &L, adrKlub p);                   // tambah klub di akhir list
void addPemain(adrKlub k, adrPemain q);                 // tambah pemain di akhir skuad klub k
adrKlub searchKlub(ListKlub L, int id);                 // cari klub berdasarkan ID
bool nomorTerpakai(adrKlub k, int nomor);               // cek nomor punggung di klub k
bool transferPemain(adrPemain p, adrKlub tujuan, int nomorBaru); // pindahkan pemain ke klub lain
void tampilDaftarKlub(ListKlub L);                      // tampilkan semua klub

// ===== Fungsionalitas khusus =====
void tampilPemainKlub(adrKlub k);   // 1. pemain satu klub + posisi + nomor punggung
void hitungPerPosisi(adrKlub k);    // 2. jumlah pemain per posisi
long long totalValuasi(adrKlub k);  // 3. total nilai pasar skuad
void tampilInfoPemain(adrPemain p); // 4. klub aktif + kota asal + riwayat klub

void hapusSemua(ListKlub &L);       // dealokasi seluruh memori

#endif // MLL_H_INCLUDED
