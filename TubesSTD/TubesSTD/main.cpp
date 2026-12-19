#include "mll.h" // struktur Multi Linked List klub dan pemain
#include "bst.h" // BST pemain dengan key ID pemain

// Membaca angka dari keyboard dengan batas bawah dan atas.
// Jika input salah (huruf / di luar batas) akan diminta ulang.
int bacaAngka(string pesan, int bawah, int atas) {
    int x;                                   // penampung angka
    bool valid = false;                      // status input sudah benar atau belum
    while (!valid) {                         // ulangi sampai valid
        cout << pesan;                       // tampilkan pertanyaan
        cin >> x;                            // baca angka
        if (cin.eof()) {                     // jika input habis (Ctrl+Z / file berakhir)
            return bawah;                    // hentikan pembacaan agar tidak berulang tanpa akhir
        } else if (cin.fail()) {             // jika yang diketik bukan angka
            cin.clear();                     // bersihkan status error
            cin.ignore(1000, '\n');          // buang sisa input
            cout << "Input harus angka." << endl;
        } else if (x < bawah || x > atas) {  // jika di luar batas
            cout << "Masukkan angka " << bawah << " sampai " << atas << "." << endl;
        } else {
            valid = true;                    // input benar
        }
    }
    return x;                                // kembalikan angka valid
}

int main() {
    ListKlub L;              // list parent (klub)
    adrNode root;            // akar BST pemain
    createListKlub(L);       // siapkan list klub kosong
    createTree(root);        // siapkan BST kosong


    int pilihan = -1;        // pilihan menu, awal bukan 0
    while (pilihan != 0) {   // ulangi menu sampai user memilih keluar
        cout << endl << "=== KLUB SEPAK BOLA DAN PEMAIN ===" << endl;
        cout << "1. Daftar klub" << endl;
        cout << "2. Tambah klub" << endl;
        cout << "3. Tambah pemain" << endl;
        cout << "4. Tampilkan pemain satu klub" << endl;
        cout << "5. Jumlah pemain per posisi" << endl;
        cout << "6. Total valuasi skuad" << endl;
        cout << "7. Info pemain (klub, kota, riwayat)" << endl;
        cout << "8. Transfer pemain" << endl;
        cout << "0. Keluar" << endl;
        pilihan = bacaAngka("Pilihan: ", 0, 8); // baca pilihan menu

        if (pilihan == 1) {                      // ----- daftar klub -----
            tampilDaftarKlub(L);

        } else if (pilihan == 2) {               // ----- tambah klub -----
            int id = bacaAngka("ID klub: ", 1, 1000000);
            string nama, kota;
            cout << "Nama klub (tanpa spasi, pakai - ): ";
            cin >> nama;
            cout << "Kota: ";
            cin >> kota;
            if (searchKlub(L, id) != nullptr) {  // ID harus unik
                cout << "ID klub sudah dipakai." << endl;
            } else {
                addKlub(L, createElemenKlub(id, nama, kota)); // tambah ke list
                cout << "Klub ditambahkan." << endl;
            }

        } else if (pilihan == 3) {               // ----- tambah pemain -----
            int idKlub = bacaAngka("ID klub: ", 1, 1000000);
            adrKlub k = searchKlub(L, idKlub);   // cari klub tujuan
            if (k == nullptr) {
                cout << "Klub tidak ditemukan." << endl;
            } else {
                Pemain d;                        // data pemain baru
                d.id = bacaAngka("ID pemain: ", 1, 1000000);
                cout << "Nama pemain (tanpa spasi, pakai - ): ";
                cin >> d.nama;
                d.nomor = bacaAngka("Nomor punggung: ", 1, 99);
                int pos = bacaAngka("Posisi (1 Kiper, 2 Bek, 3 Gelandang, 4 Penyerang): ", 1, 4);
                string namaPosisi[4] = {"Kiper", "Bek", "Gelandang", "Penyerang"};
                d.posisi = namaPosisi[pos - 1];  // ubah angka menjadi nama posisi
                d.nilaiPasar = bacaAngka("Nilai pasar (GBP): ", 0, 1000000000);

                if (searchNode(root, d.id) != nullptr) {      // ID pemain harus unik
                    cout << "ID pemain sudah dipakai." << endl;
                } else if (nomorTerpakai(k, d.nomor)) {       // nomor unik per klub
                    cout << "Nomor punggung sudah dipakai di klub ini." << endl;
                } else {
                    adrPemain p = createElemenPemain(d);      // alokasi node pemain
                    addPemain(k, p);                          // masukkan ke skuad klub
                    insertNode(root, createNode(d.id, p));    // indeks di BST
                    cout << "Pemain ditambahkan." << endl;
                }
            }

        } else if (pilihan == 4 || pilihan == 5 || pilihan == 6) { // ----- fungsional per klub -----
            int idKlub = bacaAngka("ID klub: ", 1, 1000000);
            adrKlub k = searchKlub(L, idKlub);   // cari klub
            if (k == nullptr) {
                cout << "Klub tidak ditemukan." << endl;
            } else if (pilihan == 4) {
                tampilPemainKlub(k);             // fungsional 1
            } else if (pilihan == 5) {
                hitungPerPosisi(k);              // fungsional 2
            } else {
                cout << "Total valuasi " << k->info.nama << " = GBP "
                     << totalValuasi(k) << endl; // fungsional 3
            }

        } else if (pilihan == 7 || pilihan == 8) { // ----- fungsional per pemain -----
            int idPemain = bacaAngka("ID pemain: ", 1, 1000000);
            adrNode n = searchNode(root, idPemain);  // cari lewat BST (cepat)
            if (n == nullptr) {
                cout << "Pemain tidak ditemukan." << endl;
            } else if (pilihan == 7) {
                tampilInfoPemain(n->pemain);         // fungsional 4
            } else {
                int idTujuan = bacaAngka("ID klub tujuan: ", 1, 1000000);
                int nomor = bacaAngka("Nomor punggung baru: ", 1, 99);
                adrKlub tujuan = searchKlub(L, idTujuan);
                if (tujuan == nullptr) {
                    cout << "Klub tujuan tidak ditemukan." << endl;
                } else if (transferPemain(n->pemain, tujuan, nomor)) {
                    cout << "Transfer berhasil." << endl;
                } else {
                    cout << "Transfer ditolak (klub sama / nomor terpakai)." << endl;
                }
            }
        }
    }

    hapusTree(root);   // bebaskan node BST
    hapusSemua(L);     // bebaskan seluruh MLL
    cout << "Program selesai." << endl;
    return 0;
}
