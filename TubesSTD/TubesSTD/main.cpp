#include "mll.h"
#include "bst.h"

// Membaca angka biasa untuk menu, ID, nomor, dan posisi
int bacaAngka(string pesan, int bawah, int atas) {
    int x;
    bool valid = false;

    while (!valid) {
        cout << pesan;

        if (!(cin >> x)) {
            if (cin.eof()) {
                return bawah;
            }

            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Input harus angka." << endl;

        } else if (x < bawah || x > atas) {
            cout << "Masukkan angka " << bawah
                 << " sampai " << atas << "." << endl;

        } else {
            valid = true;
        }
    }

    return x;
}

// Membaca nilai pasar dalam Rupiah (IDR)
long long bacaRupiah(string pesan, long long bawah, long long atas) {
    long long x;
    bool valid = false;

    while (!valid) {
        cout << pesan;

        if (!(cin >> x)) {
            if (cin.eof()) {
                return bawah;
            }

            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Input harus angka." << endl;

        } else if (x < bawah || x > atas) {
            cout << "Nilai di luar batas." << endl;

        } else {
            valid = true;
        }
    }

    return x;
}

int main() {
    // Membuat list klub dan BST kosong
    ListKlub L;
    adrNode root;

    createListKlub(L);
    createTree(root);

    // ===== DATA DUMMY KLUB =====
    addKlub(L, createElemenKlub(1, "Real-Madrid", "Madrid"));
    addKlub(L, createElemenKlub(2, "Barcelona", "Barcelona"));
    addKlub(L, createElemenKlub(3, "Liverpool", "Liverpool"));

    // ===== DATA DUMMY PEMAIN =====

    // Pemain Real Madrid
    Pemain d1 = {50, 9, "Mbappe", "Penyerang", 950000000000LL};
    adrPemain p1 = createElemenPemain(d1);
    addPemain(searchKlub(L, 1), p1);
    insertNode(root, createNode(d1.id, p1));

    // Pemain Barcelona
    Pemain d2 = {30, 8, "Pedri", "Gelandang", 900000000000LL};
    adrPemain p2 = createElemenPemain(d2);
    addPemain(searchKlub(L, 2), p2);
    insertNode(root, createNode(d2.id, p2));

    // Pemain Liverpool
    Pemain d3 = {70, 11, "Salah", "Penyerang", 920000000000LL};
    adrPemain p3 = createElemenPemain(d3);
    addPemain(searchKlub(L, 3), p3);
    insertNode(root, createNode(d3.id, p3));

    int pilihan = -1;

    // Menu utama
    while (pilihan != 0) {
        cout << endl;
        cout << "=== KLUB SEPAK BOLA DAN PEMAIN ===" << endl;
        cout << "1. Daftar klub" << endl;
        cout << "2. Tambah klub" << endl;
        cout << "3. Tambah pemain" << endl;
        cout << "4. Tampilkan pemain satu klub" << endl;
        cout << "5. Jumlah pemain per posisi" << endl;
        cout << "6. Total valuasi skuad" << endl;
        cout << "7. Info pemain (klub, kota, riwayat)" << endl;
        cout << "8. Transfer pemain" << endl;
        cout << "0. Keluar" << endl;

        pilihan = bacaAngka("Pilihan: ", 0, 8);

        // PILIHAN 1: Daftar klub
        if (pilihan == 1) {

            tampilDaftarKlub(L);

        // PILIHAN 2: Tambah klub
        } else if (pilihan == 2) {

            int id = bacaAngka("ID klub: ", 1, 1000000);
            string nama, kota;

            cout << "Nama klub (tanpa spasi, pakai - ): ";
            cin >> nama;

            cout << "Kota: ";
            cin >> kota;

            // Memeriksa apakah ID klub sudah digunakan
            if (searchKlub(L, id) != nullptr) {

                cout << "ID klub sudah dipakai." << endl;

            } else {

                addKlub(L, createElemenKlub(id, nama, kota));

                cout << "Klub ditambahkan." << endl;
            }

        // PILIHAN 3: Tambah pemain
        } else if (pilihan == 3) {

            int idKlub = bacaAngka("ID klub: ", 1, 1000000);

            // Mencari klub berdasarkan ID
            adrKlub k = searchKlub(L, idKlub);

            if (k == nullptr) {

                cout << "Klub tidak ditemukan." << endl;

            } else {

                Pemain d;

                d.id = bacaAngka("ID pemain: ", 1, 1000000);

                cout << "Nama pemain (tanpa spasi, pakai - ): ";
                cin >> d.nama;

                d.nomor = bacaAngka("Nomor punggung: ", 1, 99);

                int pos = bacaAngka(
                    "Posisi (1 Kiper, 2 Bek, 3 Gelandang, 4 Penyerang): ",
                    1, 4
                );

                // Array untuk menyimpan nama posisi
                string namaPosisi[4] = {
                    "Kiper",
                    "Bek",
                    "Gelandang",
                    "Penyerang"
                };

                d.posisi = namaPosisi[pos - 1];

                // Input nilai pasar dalam Rupiah
                d.nilaiPasar = bacaRupiah(
                    "Nilai pasar (IDR): ",
                    0,
                    1000000000000LL
                );

                // Memeriksa ID pemain di BST
                if (searchNode(root, d.id) != nullptr) {

                    cout << "ID pemain sudah dipakai." << endl;

                // Memeriksa nomor punggung
                } else if (nomorTerpakai(k, d.nomor)) {

                    cout << "Nomor punggung sudah dipakai di klub ini."
                         << endl;

                } else {

                    // Membuat node pemain
                    adrPemain p = createElemenPemain(d);

                    // Memasukkan pemain ke klub
                    addPemain(k, p);

                    // Memasukkan ID pemain ke BST
                    insertNode(root, createNode(d.id, p));

                    cout << "Pemain ditambahkan." << endl;
                }
            }

        // PILIHAN 4, 5, 6: Fitur berdasarkan klub
        } else if (pilihan == 4 || pilihan == 5 || pilihan == 6) {

            int idKlub = bacaAngka("ID klub: ", 1, 1000000);

            adrKlub k = searchKlub(L, idKlub);

            if (k == nullptr) {

                cout << "Klub tidak ditemukan." << endl;

            // PILIHAN 4: Tampilkan pemain satu klub
            } else if (pilihan == 4) {

                tampilPemainKlub(k);

            // PILIHAN 5: Jumlah pemain per posisi
            } else if (pilihan == 5) {

                hitungPerPosisi(k);

            // PILIHAN 6: Total valuasi skuad
            } else {

                cout << "Total valuasi " << k->info.nama
                     << " = IDR " << totalValuasi(k) << endl;
            }

        // PILIHAN 7 DAN 8: Info dan transfer pemain
        } else if (pilihan == 7 || pilihan == 8) {

            int idPemain = bacaAngka(
                "ID pemain: ", 1, 1000000
            );

            // Mencari pemain melalui BST
            adrNode n = searchNode(root, idPemain);

            if (n == nullptr) {

                cout << "Pemain tidak ditemukan." << endl;

            // PILIHAN 7: Info pemain
            } else if (pilihan == 7) {

                tampilInfoPemain(n->pemain);

            // PILIHAN 8: Transfer pemain
            } else {

                int idTujuan = bacaAngka(
                    "ID klub tujuan: ", 1, 1000000
                );

                int nomor = bacaAngka(
                    "Nomor punggung baru: ", 1, 99
                );

                adrKlub tujuan = searchKlub(L, idTujuan);

                if (tujuan == nullptr) {

                    cout << "Klub tujuan tidak ditemukan." << endl;

                } else if (transferPemain(n->pemain, tujuan, nomor)) {

                    cout << "Transfer berhasil." << endl;

                } else {

                    cout << "Transfer ditolak "
                         << "(klub sama / nomor terpakai)."
                         << endl;
                }
            }
        }
    }

    // Menghapus seluruh node BST
    hapusTree(root);

    // Menghapus seluruh klub, pemain, dan riwayat
    hapusSemua(L);

    cout << "Program selesai." << endl;

    return 0;
}
