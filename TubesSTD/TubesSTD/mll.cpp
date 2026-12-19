#include "mll.h" // memanggil deklarasi struct dan prototipe

// Membuat list klub kosong: first dan last diisi nullptr (Modul 6)
void createListKlub(ListKlub &L) {
    L.first = nullptr; // belum ada klub pertama
    L.last = nullptr;  // belum ada klub terakhir
}

// List klub kosong jika first dan last sama-sama nullptr
bool isEmptyKlub(ListKlub L) {
    return L.first == nullptr && L.last == nullptr;
}

// Skuad kosong jika firstPemain milik klub bernilai nullptr (Modul 10)
bool isEmptyPemain(adrKlub k) {
    return k->firstPemain == nullptr;
}

// Alokasi node klub baru (seperti allocate di Modul 4)
adrKlub createElemenKlub(int id, string nama, string kota) {
    adrKlub p = new elmKlub; // buat node klub di memori heap
    p->info.id = id;         // isi ID klub
    p->info.nama = nama;     // isi nama klub
    p->info.kota = kota;     // isi kota klub
    p->next = nullptr;       // belum ada klub sesudahnya
    p->prev = nullptr;       // belum ada klub sebelumnya
    p->firstPemain = nullptr;// skuad masih kosong
    return p;                // kembalikan alamat node
}

// Alokasi node pemain baru
adrPemain createElemenPemain(Pemain data) {
    adrPemain p = new elmPemain; // buat node pemain di heap
    p->info = data;              // salin seluruh data pemain
    p->next = nullptr;           // belum ada pemain sesudahnya
    p->prev = nullptr;           // belum ada pemain sebelumnya
    p->klubAktif = nullptr;      // klub diisi saat addPemain
    p->firstRiwayat = nullptr;   // riwayat diisi saat addPemain
    return p;                    // kembalikan alamat node
}

// Insert last pada doubly linked list klub (Modul 6)
void addKlub(ListKlub &L, adrKlub p) {
    if (isEmptyKlub(L)) {    // jika list masih kosong
        L.first = p;         // klub ini jadi yang pertama
        L.last = p;          // sekaligus yang terakhir
    } else {                 // jika sudah ada isinya
        p->prev = L.last;    // prev klub baru menunjuk klub terakhir lama
        L.last->next = p;    // klub terakhir lama menunjuk klub baru
        L.last = p;          // klub baru menjadi terakhir
    }
}

// Menambahkan catatan riwayat di akhir list riwayat (fungsi bantu, hanya dipakai di sini)
static void addRiwayat(adrPemain p, adrKlub k) {
    adrRiwayat r = new elmRiwayat; // buat node riwayat baru
    r->namaKlub = k->info.nama;    // simpan nama klub
    r->kota = k->info.kota;        // simpan kota klub
    r->next = nullptr;             // riwayat ini akan menjadi yang terakhir
    if (p->firstRiwayat == nullptr) { // jika riwayat masih kosong
        p->firstRiwayat = r;          // riwayat baru jadi yang pertama
    } else {
        adrRiwayat temp = p->firstRiwayat; // mulai dari riwayat pertama
        while (temp->next != nullptr) {    // telusuri sampai riwayat terakhir
            temp = temp->next;
        }
        temp->next = r;                    // sambungkan di akhir
    }
}

// Menambah pemain di akhir skuad klub k (mirip addMataKuliah di Modul 10)
void addPemain(adrKlub k, adrPemain q) {
    if (isEmptyPemain(k)) {          // jika skuad kosong
        k->firstPemain = q;          // pemain ini jadi yang pertama
    } else {
        adrPemain temp = k->firstPemain; // mulai dari pemain pertama
        while (temp->next != nullptr) {  // telusuri sampai pemain terakhir
            temp = temp->next;
        }
        temp->next = q;                  // pemain terakhir menunjuk pemain baru
        q->prev = temp;                  // pemain baru menunjuk balik ke terakhir lama
    }
    q->klubAktif = k;   // catat klub tempat pemain bermain sekarang
    addRiwayat(q, k);   // catat klub ini ke riwayat klub pemain
}

// Mencari klub berdasarkan ID (sequential search seperti searchMahasiswa Modul 10)
adrKlub searchKlub(ListKlub L, int id) {
    adrKlub p = L.first;                    // mulai dari klub pertama
    while (p != nullptr) {                  // selama belum sampai ujung list
        if (p->info.id == id) {             // jika ID cocok
            return p;                       // kembalikan alamat klub
        }
        p = p->next;                        // pindah ke klub berikutnya
    }
    return nullptr;                         // tidak ditemukan
}

// Mengecek apakah nomor punggung sudah dipakai di skuad klub k
bool nomorTerpakai(adrKlub k, int nomor) {
    adrPemain p = k->firstPemain;           // mulai dari pemain pertama
    while (p != nullptr) {                  // telusuri seluruh skuad
        if (p->info.nomor == nomor) {       // jika nomor sama
            return true;                    // berarti sudah terpakai
        }
        p = p->next;                        // pemain berikutnya
    }
    return false;                           // nomor masih bebas
}

// Memindahkan pemain p ke klub tujuan; riwayat klub otomatis bertambah
bool transferPemain(adrPemain p, adrKlub tujuan, int nomorBaru) {
    if (p->klubAktif == tujuan) {           // tidak boleh transfer ke klub yang sama
        return false;
    }
    if (nomorTerpakai(tujuan, nomorBaru)) { // nomor harus bebas di klub tujuan
        return false;
    }

    adrKlub asal = p->klubAktif;            // simpan klub asal
    // --- lepas node p dari skuad klub asal (kasus doubly linked list, Modul 6) ---
    if (p->prev == nullptr) {               // p adalah pemain pertama
        asal->firstPemain = p->next;        // pemain berikutnya jadi pertama
    } else {                                // p berada di tengah atau akhir
        p->prev->next = p->next;            // sambungkan prev langsung ke next
    }
    if (p->next != nullptr) {               // jika p bukan pemain terakhir
        p->next->prev = p->prev;            // sambungkan balik next ke prev
    }
    p->next = nullptr;                      // putuskan p dari skuad lama
    p->prev = nullptr;

    p->info.nomor = nomorBaru;              // pakai nomor punggung baru
    addPemain(tujuan, p);                   // masukkan ke skuad tujuan + catat riwayat
    return true;                            // transfer berhasil
}

// Menampilkan seluruh klub beserta jumlah ID, nama, dan kota
void tampilDaftarKlub(ListKlub L) {
    if (isEmptyKlub(L)) {                   // jika belum ada klub
        cout << "Belum ada klub." << endl;
    }
    adrKlub p = L.first;                    // mulai dari klub pertama
    while (p != nullptr) {                  // telusuri semua klub
        cout << p->info.id << " | " << p->info.nama
             << " | " << p->info.kota << endl;
        p = p->next;                        // klub berikutnya
    }
}

// FUNGSIONAL 1: pemain satu klub beserta posisi dan nomor punggung
void tampilPemainKlub(adrKlub k) {
    cout << "Klub: " << k->info.nama << " (" << k->info.kota << ")" << endl;
    if (isEmptyPemain(k)) {                 // jika skuad kosong
        cout << "Skuad kosong." << endl;
    }
    adrPemain p = k->firstPemain;           // mulai dari pemain pertama
    while (p != nullptr) {                  // telusuri seluruh skuad
        cout << "#" << p->info.nomor << " | " << p->info.nama
             << " | " << p->info.posisi
             << " | ID " << p->info.id << endl;
        p = p->next;                        // pemain berikutnya
    }
}

// FUNGSIONAL 2: jumlah pemain per posisi dalam satu klub
void hitungPerPosisi(adrKlub k) {
    string namaPosisi[4] = {"Kiper", "Bek", "Gelandang", "Penyerang"}; // array posisi (Modul 2)
    int jumlah[4] = {0, 0, 0, 0};           // penghitung tiap posisi, awal 0

    adrPemain p = k->firstPemain;           // mulai dari pemain pertama
    while (p != nullptr) {                  // telusuri seluruh skuad
        for (int i = 0; i < 4; i++) {       // cocokkan dengan keempat posisi
            if (p->info.posisi == namaPosisi[i]) {
                jumlah[i]++;                // tambah hitungan posisi yang cocok
            }
        }
        p = p->next;                        // pemain berikutnya
    }

    cout << "Jumlah pemain per posisi di " << k->info.nama << ":" << endl;
    for (int i = 0; i < 4; i++) {           // cetak hasil tiap posisi
        cout << namaPosisi[i] << " = " << jumlah[i] << endl;
    }
}

// FUNGSIONAL 3: total nilai pasar seluruh pemain dalam satu klub
long long totalValuasi(adrKlub k) {
    long long total = 0;                    // penampung hasil jumlah (mirip sumStack Modul 7)
    adrPemain p = k->firstPemain;           // mulai dari pemain pertama
    while (p != nullptr) {                  // telusuri seluruh skuad
        total = total + p->info.nilaiPasar; // jumlahkan nilai pasar
        p = p->next;                        // pemain berikutnya
    }
    return total;                           // kembalikan total valuasi
}

// FUNGSIONAL 4: klub tempat pemain bermain, kota asal, dan riwayat klub
void tampilInfoPemain(adrPemain p) {
    cout << p->info.nama << " | ID " << p->info.id
         << " | #" << p->info.nomor
         << " | " << p->info.posisi << endl;
    cout << "Klub saat ini : " << p->klubAktif->info.nama << endl;
    cout << "Kota asal klub: " << p->klubAktif->info.kota << endl;
    cout << "Riwayat klub  :" << endl;
    adrRiwayat r = p->firstRiwayat;         // mulai dari riwayat pertama
    while (r != nullptr) {                  // telusuri seluruh riwayat
        cout << "- " << r->namaKlub << " (" << r->kota << ")" << endl;
        r = r->next;                        // riwayat berikutnya
    }
}

// Membebaskan seluruh memori: klub -> pemain -> riwayat
void hapusSemua(ListKlub &L) {
    while (L.first != nullptr) {            // selama masih ada klub
        adrKlub k = L.first;                // klub yang akan dihapus
        L.first = k->next;                  // geser first ke klub berikutnya
        while (k->firstPemain != nullptr) { // hapus semua pemain klub ini
            adrPemain p = k->firstPemain;   // pemain yang akan dihapus
            k->firstPemain = p->next;       // geser ke pemain berikutnya
            while (p->firstRiwayat != nullptr) { // hapus semua riwayat pemain
                adrRiwayat r = p->firstRiwayat;
                p->firstRiwayat = r->next;  // geser ke riwayat berikutnya
                delete r;                   // bebaskan node riwayat
            }
            delete p;                       // bebaskan node pemain
        }
        delete k;                           // bebaskan node klub
    }
    L.last = nullptr;                       // list menjadi kosong
}
