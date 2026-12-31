# Sistem Manajemen Klub dan Pemain Sepak Bola

Tugas Besar Struktur Data menggunakan C++ berbasis CLI. Program mengelola klub, skuad, riwayat klub pemain, dan transfer dengan **Multi Linked List (MLL)** serta **Binary Search Tree (BST)**.

## Struktur data

- MLL menyimpan daftar klub dan daftar pemain tiap klub menggunakan doubly linked list. Riwayat klub pemain disimpan dalam singly linked list.
- BST menggunakan ID pemain sebagai key dan menyimpan pointer ke node pemain pada MLL. Pencarian dan penyisipan memerlukan O(h), dengan h tinggi pohon. BST tidak menyeimbangkan diri secara otomatis.
- Saat transfer, node pemain dipindahkan ke skuad tujuan dan riwayat klub diperbarui. Pointer pada BST tetap merujuk ke node yang sama.

## Fitur dan menu

| Pilihan | Fungsi |
| --- | --- |
| 1 | Menampilkan daftar klub |
| 2 | Menambahkan klub dengan ID unik |
| 3 | Menambahkan pemain ke klub dengan ID pemain unik dan nomor punggung yang tersedia |
| 4 | Menampilkan pemain dalam satu klub |
| 5 | Menghitung jumlah pemain per posisi |
| 6 | Menghitung total valuasi skuad |
| 7 | Menampilkan informasi pemain, klub aktif, kota klub, dan riwayat klub |
| 8 | Mentransfer pemain ke klub lain dengan nomor punggung baru |
| 0 | Keluar dan membebaskan memori |

Program menyediakan data awal Real Madrid, Barcelona, dan Liverpool. ID klub dan pemain berada pada rentang 1–1.000.000. Nomor punggung 1–99 harus unik dalam satu klub. Nilai pasar dimasukkan sebagai bilangan bulat dalam IDR.

## Menjalankan program

Gunakan Code::Blocks dengan compiler GCC/MinGW dan buka `TubesSTD/TubesSTD/TubesSTD.cbp`, lalu pilih **Build and Run**.

Alternatif melalui terminal dengan g++ yang tersedia, dari direktori utama repositori:

```sh
cd TubesSTD/TubesSTD
g++ -std=c++11 main.cpp mll.cpp bst.cpp -o TubesSTD
```

Jalankan `./TubesSTD` pada Linux/macOS atau `.\TubesSTD.exe` pada Windows.

## Susunan berkas

| Berkas | Tanggung jawab |
| --- | --- |
| `TubesSTD/TubesSTD/main.cpp` | Menu, input, validasi, dan data awal |
| `TubesSTD/TubesSTD/mll.h` dan `mll.cpp` | Struktur dan operasi klub, pemain, riwayat, serta transfer |
| `TubesSTD/TubesSTD/bst.h` dan `bst.cpp` | Struktur dan operasi indeks BST pemain |
| `TubesSTD/TubesSTD/TubesSTD.cbp` | Proyek Code::Blocks |

## Batasan

Data hanya disimpan selama program berjalan. Nama klub, kota, dan pemain dibaca sebagai satu token. Gunakan tanda hubung untuk nama yang terdiri dari beberapa kata. Fitur pencatatan gaji, pengeditan dan penghapusan entitas, serta penyimpanan permanen belum tersedia.

## Anggota kelompok

- Muhammad Rasya Ardito — 103012400064
- Muhammad Rafly Ramadhan — 103012400115

S1 Informatika, IF-49-09, Telkom University, 2026.
