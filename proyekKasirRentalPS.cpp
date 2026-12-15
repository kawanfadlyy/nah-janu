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
    string namaPenyewa, rincianPesanan;
    int pilihPS, pilihDurasi, pilihTempat, pilihBayar, totalHarga, konfirmasi, i, menuUtama;
    string labelDurasi[5];
    int statusPS3[5];
    int statusPS4[5];
    int hargaPS3[5];
    int hargaPS4[5];
    int tempatPS[5];

    labelDurasi[0] = "1 Jam";
    labelDurasi[1] = "2 Jam";
    labelDurasi[2] = "3 Jam";
    labelDurasi[3] = "4 Jam";
    labelDurasi[4] = "5 Jam";
    hargaPS3[0] = 5000;
    hargaPS3[1] = 10000;
    hargaPS3[2] = 15000;
    hargaPS3[3] = 20000;
    hargaPS3[4] = 25000;
    hargaPS4[0] = 7000;
    hargaPS4[1] = 14000;
    hargaPS4[2] = 21000;
    hargaPS4[3] = 28000;
    hargaPS4[4] = 35000;
    tempatPS[0] = 1;
    tempatPS[1] = 2;
    tempatPS[2] = 3;
    tempatPS[3] = 4;
    tempatPS[4] = 5;
    menuUtama = 0;
    for (i = 0; i <= 4; i++) {
        statusPS3[i] = 0;
        statusPS4[i] = 0;
    }
    while (menuUtama != 3) {
        cout << "=== RENTAL PS === 1. Pemesanan Baru | 2. Kosongkan Tempat | 3. Keluar" << endl;
        cin >> menuUtama;
        if (menuUtama == 1) {
            cout << "Masukan Nama Penyewa:" << endl;
            cin >> namaPenyewa;
            pilihPS = 0;
            while (pilihPS < 1 || pilihPS > 2) {
                cout << "Pilih Konsol (1. PS 3 | 2. PS 4):" << endl;
                cin >> pilihPS;
                if (pilihPS == 1) {
                    for (i = 0; i <= 4; i++) {
                        cout << i + 1 << ". " << labelDurasi[i] << " - RP " << hargaPS3[i] << endl;
                    }
                } else {
                    for (i = 0; i <= 4; i++) {
                        cout << i + 1 << ". " << labelDurasi[i] << " - RP " << hargaPS4[i] << endl;
                    }
                }
                pilihDurasi = 0;
                while (pilihDurasi < 1 || pilihDurasi > 5) {
                    cout << "Pilih Durasi (1-5):" << endl;
                    cin >> pilihDurasi;
                }
                if (pilihPS == 1) {
                    for (i = 0; i <= 4; i++) {
                        if (statusPS3[i] == 0) {
                            cout << "Tempat " << i + 1 << " [Kosong]" << endl;
                        } else {
                            cout << "Tempat " << i + 1 << " [Terpakai]" << endl;
                        }
                    }
                    pilihTempat = 0;
                    while (pilihTempat < 1 || pilihTempat > 5) {
                        cout << "Pilih Nomor Tempat PS3 (1-5):" << endl;
                        cin >> pilihTempat;
                        if (pilihTempat >= 1 && pilihTempat <= 5) {
                            if (statusPS3[pilihTempat - 1] == 1) {
                                cout << "Maaf, tempat sudah terpakai! Pilih nomor lain." << endl;
                                pilihTempat = 0;
                            }
                        }
                    }
                } else {
                    for (i = 0; i <= 4; i++) {
                        if (statusPS4[i] == 0) {
                            cout << "Tempat " << i + 1 << " [Kosong]" << endl;
                        } else {
                            cout << "Tempat " << i + 1 << " [Terpakai]" << endl;
                        }
                    }
                    pilihTempat = 0;
                    while (pilihTempat < 1 || pilihTempat > 5) {
                        cout << "Pilih Nomor Tempat PS4 (1-5):" << endl;
                        cin >> pilihTempat;
                        if (pilihTempat >= 1 && pilihTempat <= 5) {
                            if (statusPS4[pilihTempat - 1] == 1) {
                                cout << "Maaf, tempat sudah terpakai! Pilih nomor lain." << endl;
                                pilihTempat = 0;
                            }
                        }
                    }
                }
                totalHarga = hitungTotal(pilihPS, pilihDurasi, hargaPS3, hargaPS4);
                rincianPesanan = string("Penyewa: ") + namaPenyewa + " | Tempat No: " + toString(pilihTempat);
                cout << rincianPesanan << endl;
                cout << "Total Harga: Rp " << totalHarga << endl;
                cout << "Ketik 1 untuk Lakukan Pembayaran:" << endl;
                cin >> konfirmasi;
                if (konfirmasi == 1) {
                    halamanPembayaran(totalHarga);
                    if (pilihPS == 1) {
                        statusPS3[pilihTempat - 1] = 1;
                    } else {
                        statusPS4[pilihTempat - 1] = 1;
                    }
                }
            }
        } else {
            if (menuUtama == 2) {
                kosongkanTempat(statusPS3, statusPS4);
            }
        }
    }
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
