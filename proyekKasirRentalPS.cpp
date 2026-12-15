#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <cmath>
#include <limits>

using namespace std;

//constanta
const int JUMLAH_TEMPAT = 5;
const int JUMLAH_DURASI = 5;

// Prototype
int bacaAngka(string pesan, int mininal, int maksimal);
bool adaTempatKosong(int status[][JUMLAH_TEMPAT], int ps);
void tampilkanHarga(int status[][JUMLAH_DURASI], string labelDurasi[], int ps);
void tampilkanTempat(int status[][JUMLAH_TEMPAT], int ps);
int hitungTotal(int ps, int durasi, int hargaPS3[], int hargaPS4[]);
void halamanPembayaran(int total);
void pesanBaru(int status[][JUMLAH_TEMPAT], int harga[][JUMLAH_DURASI], string labelDurasi);
void kosongkanTempat(int statusPS3[], int statusPS4[]);

int main() {
    string labelDurasi[JUMLAH_DURASI] = {"1 Jam", "2 Jam", "3 Jam", "4 Jam", "5 Jam"};

    // indeks : 0 = ps3; 1 = ps4
    int harga[2][JUMLAH_DURASI] = {
        {5000, 10000, 15000, 20000, 25000},
        {7000, 14000, 21000, 28000, 35000}
    };
    int status[2][JUMLAH_TEMPAT] = {0}; // 0 = kosong; 1 = terpakai

    int menuUtama = 0;
    while (menuUtama != 3) {
        menuUtama = bacaAngka("\n=== RENTAL PS ===\n1. Pemesanan Baru | 2. Kosongkan Tempat | 3. Keluar", 1, 3);

        if (menuUtama == 1) {
            pesanBaru(status, harga, labelDurasi);
        } else if (menuUtama == 2)
        {
            kosongkanTempat(status);
        }
    }
    cout << "Terimakasih!" << endl;
    return 0;
}

void halamanPembayaran(int total) {
    int pilihBayar;

    pilihBayar = 0;
    while (pilihBayar < 1 || pilihBayar > 2) {
        cout << "Pilih Metode Pembayaran (1. DANA | 2. QRIS):" << endl;
        cin >> pilihBayar;
        if (pilihBayar == 1) {
            cout << "Silahkan transfer RP " << total << " ke DANA: 0812-3456-7890 a.n Rental PS" << endl;
        } else {
            cout << "Silahkan scan QRIS Rental PS untuk membayar sebesar RP " << total << endl;
        }
    }
}

int hitungTotal(int ps, int durasi, int hargaPS3[], int hargaPS4[]) {
    int hasil;

    if (ps == 1) {
        hasil = hargaPS3[durasi - 1];
    } else {
        hasil = hargaPS4[durasi - 1];
    }
    
    return hasil;
}

int bacaAngka(string pesan, int minimal, int maksimal) {
    int nilai;
    while (true) 
    {
        cout << pesan << endl;
        if (cin >> nilai && nilai >= minimal && nilai <= maksimal)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // remove sisa baris
            return nilai;
        }
        if (cin.eof()) // prevent infinite loop 
        {
            exit(0);
        }
        cout << "Input tidak valid! Masukkan angka " << minimal << "-" << maksimal << "." << endl;
        cin.clear(); // reset status error
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // remove invalid input
    }
}

bool adaTempatKosong(int status[][JUMLAH_TEMPAT], int ps) {
    for (int i = 0; i < JUMLAH_TEMPAT; i++)
    {
        if (status[ps - 1][i] == 0)
        {
            return true;
        }
    }
    return false;
}

void tampilkanHarga(int harga[][JUMLAH_DURASI], string labelDurasi[], int ps) {
    for (int i = 0; i < JUMLAH_DURASI; i++)
    {
        cout << i + 1 << ". " << labelDurasi[i] << " - Rp " << harga[ps -1][i] << endl;
    }

}

void tampilkanTempat(int status[][JUMLAH_TEMPAT], int ps) {
    for (int i = 0; i < JUMLAH_TEMPAT; i++)
    {
        cout << "Tempat " << i + 1 << (status[ps - 1][i] == 0 ? "[Kosong]" : "[Terpakai]") << endl;
    }
}

int hitungTotal(int ps, int durasi, int harga[][JUMLAH_DURASI]) {
    return harga[ps - 1][durasi - 1];
}

void halamanPembayaran(int total) {
    int pilihBayar = bacaAngka("Pilih Metode Pembayaran (1. DANA | 2. QRIS):", 1, 2);
    if (pilihBayar == 1)
    {
        cout << "Silahkan transfer Rp " << total << " ke DANA: 081234567890 a.n Rental PS" << endl;
    } else {
        cout << "Silahkan scan QRIS Rental PS untuk membayar sebesar Rp " << total << endl;
    }
}

void pesanBaru(int status[][JUMLAH_TEMPAT], int harga[][JUMLAH_DURASI], string labelDurasi[]) {
    // getline prevent error saat input spasi
    string namaPenyewa = "";
    while (namaPenyewa == "")
    {
        cout << "Masukkan nama penyewa:" << endl;
        getline(cin, namaPenyewa);
    }
    
    int ps = bacaAngka("Pilih konsol (1. PS 3 | 2. PS 4):", 1, 2);

    //avoid infinite loop kalo tempat penuh
    if (!adaTempatKosong(status, ps))
    {
        cout << "Maaf, semua tempat PS" << ps + 2 << " sedang terpakai. " << endl;
        return;
    }
    
    tampilkanHarga(harga, labelDurasi, ps);
    int durasi = bacaAngka("Pilih Durasi (1-5):", 1, JUMLAH_DURASI);

    tampilkanTempat(status, ps);
    int tempat = 0;
    while (tempat == 0)
    {
        tempat = bacaAngka("Pilih nomor tempat (1-5):", 1, JUMLAH_TEMPAT);
        if (status[ps - 1][tempat - 1] == 1)
        {
            cout << "Maaf, tempat sudah terpakai, mohon pilih nomor lain." << endl;
            tempat = 0;
        }
        
    }

    int totalHarga = hitungTotal(ps, durasi, harga);
    cout << "Penyewa: " << namaPenyewa << " | PS" << ps + 2 << " | Tempat No: " << tempat << endl;
    cout << "Total harga: Rp " << totalHarga << endl;

    int konfirmasi = bacaAngka("Ketik 1 untuk lakukan pembayaran, 2 untuk pembatalan:", 1, 2);
    if (konfirmasi == 1)
    {
        halamanPembayaran(totalHarga);
        status[ps - 1][tempat - 1] = 1;
        cout << "Pesanan berhasil! Selamat bermain. " << namaPenyewa << "." << endl;
    } else {
        cout << "Pesanan telah dibatalkan." << endl;
    }
    
    
}

void kosongkanTempat(int statusPS3[], int statusPS4[]) {
    int ps, nomor;

    ps = 0;
    while (ps < 1 || ps > 2) {
        cout << "Pilih PS yang Selesai main (1. PS3 | 2. PS4):" << endl;
        cin >> ps;
    }
    nomor = 0;
    while (nomor < 1 || nomor > 5) {
        cout << "Masukkan Nomor Tempat yang Selesai main (1-5):" << endl;
        cin >> nomor;
        if (ps == 1) {
            statusPS3[nomor - 1] = 0;
        } else {
            statusPS4[nomor - 1] = 0;
        }
        cout << "Tempat berhasil dikosongkan dan siap digunakan kembali." << endl;
    }
}

// The following implements type conversion functions.
string toString (double value) { //int also
    stringstream temp;
    temp << value;
    return temp.str();
}

int toInt (string text) {
    return atoi(text.c_str());
}

double toDouble (string text) {
    return atof(text.c_str());
}
