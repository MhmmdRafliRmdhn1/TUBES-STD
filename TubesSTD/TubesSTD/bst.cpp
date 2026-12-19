#include "bst.h" // memanggil deklarasi BST

// Tree kosong: root diisi nullptr
void createTree(adrNode &root) {
    root = nullptr;
}

// Alokasi node BST baru
adrNode createNode(int key, adrPemain pemain) {
    adrNode p = new NodeBST; // buat node di heap
    p->key = key;            // isi key dengan ID pemain
    p->pemain = pemain;      // simpan alamat pemain di MLL
    p->left = nullptr;       // belum punya anak kiri
    p->right = nullptr;      // belum punya anak kanan
    return p;                // kembalikan alamat node
}

// Insert rekursif: key lebih kecil ke kiri, selain itu ke kanan
void insertNode(adrNode &root, adrNode p) {
    if (root == nullptr) {                // posisi kosong ditemukan
        root = p;                         // taruh node di sini
    } else if (p->key < root->key) {      // key lebih kecil dari root
        insertNode(root->left, p);        // lanjut ke subtree kiri
    } else {                              // key lebih besar atau sama
        insertNode(root->right, p);       // lanjut ke subtree kanan
    }
}

// Search rekursif berdasarkan ID pemain
adrNode searchNode(adrNode root, int key) {
    if (root == nullptr) {                // sampai ujung, tidak ada
        return nullptr;
    } else if (key < root->key) {         // key lebih kecil
        return searchNode(root->left, key);   // cari di kiri
    } else if (key > root->key) {         // key lebih besar
        return searchNode(root->right, key);  // cari di kanan
    }
    return root;                          // key sama: ditemukan
}

// Menghapus semua node BST (postorder: kiri, kanan, lalu node itu sendiri)
void hapusTree(adrNode &root) {
    if (root != nullptr) {
        hapusTree(root->left);            // hapus subtree kiri
        hapusTree(root->right);           // hapus subtree kanan
        delete root;                      // bebaskan node (data MLL tetap aman)
        root = nullptr;                   // tandai kosong
    }
}
