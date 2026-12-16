#include <iostream>
#include <fstream>

using namespace std;
// nilai kostanta ini berfungsi sebagai nilai yang sifatnya tetap tidak bisa diubah 
const int JUMLAH_TEMPAT = 5;
const int JUMLAH_DURASI = 5;
const int MAKS_RIWAYAT = 100;
const char *NAMA_FILE = "data_rental.txt"; //

// syntax Struct ini berfungsi untuk membuat type data buatan sendiri: satu pesanan mencakup seluruh paket data di dalamnya
struct Pesanan {
    string nama;
    int ps;      // 1 = PS3, 2 = PS4
    int tempat;  // 1-5
    int durasi;  // 1-5 jam
    int total;   // harga dalam rupiah
};

// Penanda kalau input habis (misal tekan Ctrl+Z / Ctrl+D) supaya program tidak loop selamanya
bool inputHabis = false;

// Prototype
int bacaAngka(string pesan, int minimal, int maksimal);
bool adaTempatKosong(int status[][JUMLAH_TEMPAT], int ps);
void tampilkanHarga(int harga[][JUMLAH_DURASI], string labelDurasi[], int ps);
void tampilkanTempat(int status[][JUMLAH_TEMPAT], int ps);
int hitungTotal(int ps, int durasi, int harga[][JUMLAH_DURASI]);
void halamanPembayaran(int total);
void tampilkanPesanan(const Pesanan *p);
void tambahPesanan(Pesanan riwayat[], int &jumlah, Pesanan baru);
void tukar(Pesanan *a, Pesanan *b);
void resetData(int status[][JUMLAH_TEMPAT], int &jumlah);
void simpanData(int status[][JUMLAH_TEMPAT], Pesanan riwayat[], int jumlah);
void muatData(int status[][JUMLAH_TEMPAT], Pesanan riwayat[], int &jumlah);
void pesanBaru(int status[][JUMLAH_TEMPAT], int harga[][JUMLAH_DURASI], string labelDurasi[],
               Pesanan riwayat[], int &jumlah);
void kosongkanTempat(int status[][JUMLAH_TEMPAT]);
void lihatRiwayat(Pesanan riwayat[], int jumlah);
void cariPesanan(Pesanan riwayat[], int jumlah);
void urutkanRiwayat(Pesanan riwayat[], int jumlah);
// function 1
int main() {
    // array 1 dimensi dengan type data string ini berguna sebagai pilihan durasi waktu bermain PS3 dan PS4  
    string labelDurasi[JUMLAH_DURASI] = {"1 Jam", "2 Jam", "3 Jam", "4 Jam", "5 Jam"};

    // Array multidimensi/2 dimensi dengan type data integer berguna sebagai nominal harga bermain PS3 dan PS4 dalam perjam. Indeks pertama: dimulai dari 0 yaitu untuk PS3, indeks kedua: dimulai dari 1 yaitu untuk PS4
    int harga[2][JUMLAH_DURASI] = {
        {5000, 10000, 15000, 20000, 25000},
        {7000, 14000, 21000, 28000, 35000}
    };
    // array 2 dimensi dengan type data integer berguna sebagai nilai awal masukan/asignment penanda status tempat PS3 dan PS4 ini masih kosong 
    int status[2][JUMLAH_TEMPAT] = {{0}};  // 0 = kosong, 1 = terpakai
    // 
    Pesanan riwayat[MAKS_RIWAYAT];  // array of struct
    int jumlah = 0;                 // jumlah pesanan yang tersimpan

    muatData(status, riwayat, jumlah);  // baca dari file kalau ada
    // sebagai penanda nilai awal
    int menuUtama = 0;
    // ini merupakan menu utama
    while (menuUtama != 6 && !inputHabis) {
        menuUtama = bacaAngka(
            "\n=== RENTAL PS ===\n"
            "1. Pemesanan Baru | 2. Kosongkan Tempat | 3. Lihat Riwayat\n"
            "4. Cari Pesanan   | 5. Urutkan Riwayat  | 6. Keluar",
            1, 6); // ini argumen nilai yang dikirim ke fungsi bacaAngka dengan cout pesan yaitu 1. pemesanan ... kemudian nilai minimal yaitu 1 dan nilai maksimal 6
        if (inputHabis) {
            break;
        }
        if (menuUtama == 1) {
            // jika mengetik 1 maka akan memanggil pesanbaru dan simpan data
            pesanBaru(status, harga, labelDurasi, riwayat, jumlah);
            simpanData(status, riwayat, jumlah);
        } else if (menuUtama == 2) {
            kosongkanTempat(status);
            simpanData(status, riwayat, jumlah);
        } else if (menuUtama == 3) {
            lihatRiwayat(riwayat, jumlah);
        } else if (menuUtama == 4) {
            cariPesanan(riwayat, jumlah);
        } else if (menuUtama == 5) {
            urutkanRiwayat(riwayat, jumlah);
        }
    }
    cout << "Terima kasih!" << endl;
    return 0;
}

// Baca angka dengan validasi: ulang sampai input berupa angka dan ada di rentang minimal-maksimal.
int bacaAngka(string pesan, int minimal, int maksimal) { // ini parameter dari fungsi bacaAngka jika terpenuhi yaitu true maka akan keluar cout 
    int nilai;
    while (true) {
        cout << pesan << endl; 
        if (cin >> nilai) {
            cin.ignore(1000, '\n');  // buang sisa baris
            if (nilai >= minimal && nilai <= maksimal) //jika input nilai lebih besar sama dengan dari 1 dan input nilai lebih kecil sama dengan dari 6 maka akan mereturn nilai tersebut karena memakai boolean and maka kedua kondisi harus terpenuhi
            {
                return nilai;
            }
        } else {
            if (cin.eof()) {
                inputHabis = true;
                return minimal;
            }
            cin.clear();              // reset status error cin
            cin.ignore(1000, '\n');   // buang input yang salah
        }
        cout << "Input tidak valid! Masukkan angka " << minimal << "-" << maksimal << "." << endl;
    }
}

bool adaTempatKosong(int status[][JUMLAH_TEMPAT], int ps) {
    for (int i = 0; i < JUMLAH_TEMPAT; i++) {
        if (status[ps - 1][i] == 0) {
            return true;
        }
    }
    return false;
}

void tampilkanHarga(int harga[][JUMLAH_DURASI], string labelDurasi[], int ps) {
    for (int i = 0; i < JUMLAH_DURASI; i++) {
        cout << i + 1 << ". " << labelDurasi[i] << " - Rp " << harga[ps - 1][i] << endl;
    }
}

void tampilkanTempat(int status[][JUMLAH_TEMPAT], int ps) {
    for (int i = 0; i < JUMLAH_TEMPAT; i++) {
        cout << "Tempat " << i + 1 << (status[ps - 1][i] == 0 ? " [Kosong]" : " [Terpakai]") << endl;
    }
}

int hitungTotal(int ps, int durasi, int harga[][JUMLAH_DURASI]) {
    return harga[ps - 1][durasi - 1];
}

void halamanPembayaran(int total) {
    int pilihBayar = bacaAngka("Pilih Metode Pembayaran (1. DANA | 2. QRIS):", 1, 2);
    if (pilihBayar == 1) {
        cout << "Silahkan transfer Rp " << total << " ke DANA: 0812-3456-7890 a.n Rental PS" << endl;
    } else {
        cout << "Silahkan scan QRIS Rental PS untuk membayar sebesar Rp " << total << endl;
    }
}

// POINTER: menerima alamat sebuah Pesanan. "const" = isinya hanya dibaca, tidak diubah.
// Akses anggota lewat pointer memakai tanda panah (->)
void tampilkanPesanan(const Pesanan *p) {
    cout << p->nama << " | PS" << p->ps + 2 << " | Tempat " << p->tempat
         << " | " << p->durasi << " jam | Rp " << p->total << endl;
}

// REFERENSI: "int &jumlah" artinya jumlah di sini adalah variabel yang SAMA dengan milik pemanggil,
// jadi jumlah++ di dalam fungsi ikut mengubah jumlah di main.
void tambahPesanan(Pesanan riwayat[], int &jumlah, Pesanan baru) {
    riwayat[jumlah] = baru;
    jumlah++;
}

// POINTER: menukar isi dua Pesanan lewat alamatnya (dipakai saat sorting)
void tukar(Pesanan *a, Pesanan *b) {
    Pesanan sementara = *a;
    *a = *b;
    *b = sementara;
}

void resetData(int status[][JUMLAH_TEMPAT], int &jumlah) {
    for (int ps = 0; ps < 2; ps++) {
        for (int t = 0; t < JUMLAH_TEMPAT; t++) {
            status[ps][t] = 0;
        }
    }
    jumlah = 0;
}

// FILE: tulis status tempat + seluruh riwayat ke data_rental.txt
void simpanData(int status[][JUMLAH_TEMPAT], Pesanan riwayat[], int jumlah) {
    ofstream file(NAMA_FILE);
    if (!file) {
        cout << "Peringatan: data gagal disimpan ke file." << endl;
        return;
    }
    for (int ps = 0; ps < 2; ps++) {
        for (int t = 0; t < JUMLAH_TEMPAT; t++) {
            file << status[ps][t] << " ";
        }
    }
    file << endl << jumlah << endl;
    for (int i = 0; i < jumlah; i++) {
        file << riwayat[i].nama << endl;
        file << riwayat[i].ps << " " << riwayat[i].tempat << " "
             << riwayat[i].durasi << " " << riwayat[i].total << endl;
    }
}

// FILE: baca data yang tersimpan. Kalau file belum ada, mulai dari kosong.
void muatData(int status[][JUMLAH_TEMPAT], Pesanan riwayat[], int &jumlah) {
    ifstream file(NAMA_FILE);
    if (!file) {
        return;
    }
    for (int ps = 0; ps < 2; ps++) {
        for (int t = 0; t < JUMLAH_TEMPAT; t++) {
            file >> status[ps][t];
        }
    }
    file >> jumlah;
    file.ignore(1000, '\n');
    if (!file || jumlah < 0 || jumlah > MAKS_RIWAYAT) {
        cout << "File data rusak, mulai dari data kosong." << endl;
        resetData(status, jumlah);
        return;
    }
    for (int i = 0; i < jumlah; i++) {
        getline(file, riwayat[i].nama);
        file >> riwayat[i].ps >> riwayat[i].tempat >> riwayat[i].durasi >> riwayat[i].total;
        file.ignore(1000, '\n');
    }
    if (!file) {
        cout << "File data rusak, mulai dari data kosong." << endl;
        resetData(status, jumlah);
        return;
    }
    cout << "Data sebelumnya dimuat: " << jumlah << " pesanan." << endl;
}
// ini merupakan prosedur pesan baru
void pesanBaru(int status[][JUMLAH_TEMPAT], int harga[][JUMLAH_DURASI], string labelDurasi[],
               Pesanan riwayat[], int &jumlah) {
    if (jumlah >= MAKS_RIWAYAT) {               
        cout << "Riwayat penuh, tidak bisa menambah pesanan." << endl;
        return;
    }

    // getline supaya nama berspasi ("Budi Santoso") terbaca utuh
    string nama = "";
    while (nama == "") {
        cout << "Masukkan Nama Penyewa:" << endl;
        if (!getline(cin, nama)) {
            inputHabis = true;
            return;
        }
    }

    int ps = bacaAngka("Pilih Konsol (1. PS 3 | 2. PS 4):", 1, 2);
    if (inputHabis) {
        return;
    }

    if (!adaTempatKosong(status, ps)) {
        cout << "Maaf, semua tempat PS" << ps + 2 << " sedang terpakai." << endl;
        return;
    }

    tampilkanHarga(harga, labelDurasi, ps);
    int durasi = bacaAngka("Pilih Durasi (1-5):", 1, JUMLAH_DURASI);

    tampilkanTempat(status, ps);
    int tempat = 0;
    while (tempat == 0 && !inputHabis) {
        tempat = bacaAngka("Pilih Nomor Tempat (1-5):", 1, JUMLAH_TEMPAT);
        if (!inputHabis && status[ps - 1][tempat - 1] == 1) {
            cout << "Maaf, tempat sudah terpakai! Pilih nomor lain." << endl;
            tempat = 0;
        }
    }
    if (inputHabis) {
        return;
    }

    int totalHarga = hitungTotal(ps, durasi, harga);
    cout << "Penyewa: " << nama << " | PS" << ps + 2 << " | Tempat No: " << tempat << endl;
    cout << "Total Harga: Rp " << totalHarga << endl;

    int konfirmasi = bacaAngka("Ketik 1 untuk lakukan pembayaran, 2 untuk batal:", 1, 2);
    if (konfirmasi == 1) {
        halamanPembayaran(totalHarga);
        status[ps - 1][tempat - 1] = 1;

        Pesanan baru;
        baru.nama = nama;
        baru.ps = ps;
        baru.tempat = tempat;
        baru.durasi = durasi;
        baru.total = totalHarga;
        tambahPesanan(riwayat, jumlah, baru);

        cout << "Pesanan berhasil! Selamat bermain, " << nama << "." << endl;
    } else if (!inputHabis) {
        cout << "Pesanan dibatalkan." << endl;
    }
} //ini merupakan batas prosedur pesan baru

void kosongkanTempat(int status[][JUMLAH_TEMPAT]) {
    int ps = bacaAngka("Pilih PS yang selesai main (1. PS3 | 2. PS4):", 1, 2);
    int nomor = bacaAngka("Masukkan nomor tempat yang selesai main (1-5):", 1, JUMLAH_TEMPAT);
    if (inputHabis) {
        return;
    }

    if (status[ps - 1][nomor - 1] == 0) {
        cout << "Tempat " << nomor << " PS" << ps + 2 << " memang sudah kosong." << endl;
    } else {
        status[ps - 1][nomor - 1] = 0;
        cout << "Tempat berhasil dikosongkan dan siap digunakan kembali." << endl;
    }
}

void lihatRiwayat(Pesanan riwayat[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada riwayat pesanan." << endl;
        return;
    }
    cout << "--- Riwayat Pesanan (" << jumlah << ") ---" << endl;
    int pendapatan = 0;
    for (int i = 0; i < jumlah; i++) {
        cout << i + 1 << ". ";
        tampilkanPesanan(&riwayat[i]);  // &riwayat[i] = alamat pesanan ke-i
        pendapatan += riwayat[i].total;
    }
    cout << "Total pendapatan: Rp " << pendapatan << endl;
}

// SEARCHING: linear search, cek pesanan satu per satu dari awal sampai akhir
void cariPesanan(Pesanan riwayat[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada riwayat pesanan." << endl;
        return;
    }
    string cari;
    cout << "Masukkan nama penyewa yang dicari (harus sama persis):" << endl;
    if (!getline(cin, cari)) {
        inputHabis = true;
        return;
    }

    int ditemukan = 0;
    for (int i = 0; i < jumlah; i++) {
        if (riwayat[i].nama == cari) {
            tampilkanPesanan(&riwayat[i]);
            ditemukan++;
        }
    }
    if (ditemukan == 0) {
        cout << "Pesanan atas nama \"" << cari << "\" tidak ditemukan." << endl;
    } else {
        cout << ditemukan << " pesanan ditemukan." << endl;
    }
}

// SORTING: selection sort berdasarkan total harga.
// Yang diurutkan adalah salinan, jadi urutan asli (kronologis) di riwayat tidak berubah.
void urutkanRiwayat(Pesanan riwayat[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada riwayat pesanan." << endl;
        return;
    }
    int arah = bacaAngka("Urutkan total harga: 1. Termurah dulu | 2. Termahal dulu", 1, 2);
    if (inputHabis) {
        return;
    }

    Pesanan salinan[MAKS_RIWAYAT];
    for (int i = 0; i < jumlah; i++) {
        salinan[i] = riwayat[i];
    }

    for (int i = 0; i < jumlah - 1; i++) {
        int terpilih = i;  // indeks data "terbaik" dari sisa data
        for (int j = i + 1; j < jumlah; j++) {
            bool lebihBaik;
            if (arah == 1) {
                lebihBaik = salinan[j].total < salinan[terpilih].total;
            } else {
                lebihBaik = salinan[j].total > salinan[terpilih].total;
            }
            if (lebihBaik) {
                terpilih = j;
            }
        }
        if (terpilih != i) {
            tukar(&salinan[i], &salinan[terpilih]);
        }
    }

    cout << "--- Riwayat diurutkan berdasarkan total harga ---" << endl;
    for (int i = 0; i < jumlah; i++) {
        cout << i + 1 << ". ";
        tampilkanPesanan(&salinan[i]);
    }
}