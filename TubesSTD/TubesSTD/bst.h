#ifndef BST_H_INCLUDED // cegah header di-include dua kali
#define BST_H_INCLUDED

#include "mll.h" // BST menyimpan pointer ke pemain di MLL

typedef struct NodeBST *adrNode; // alias pointer ke node BST

struct NodeBST {       // node BST (Modul 12)
    int key;           // key = ID pemain
    adrPemain pemain;  // alamat data pemain di MLL
    adrNode left;      // anak kiri (ID lebih kecil)
    adrNode right;     // anak kanan (ID lebih besar)
};

void createTree(adrNode &root);                 // membuat tree kosong
adrNode createNode(int key, adrPemain pemain);  // alokasi node BST
void insertNode(adrNode &root, adrNode p);      // sisip node secara rekursif
adrNode searchNode(adrNode root, int key);      // cari node berdasarkan ID pemain
void hapusTree(adrNode &root);                  // dealokasi seluruh node BST

#endif // BST_H_INCLUDED
