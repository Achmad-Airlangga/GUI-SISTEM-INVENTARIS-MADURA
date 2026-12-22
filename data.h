#ifndef DATA_H
#define DATA_H

#include <string>
using namespace std;

// Batas data (ubah di sini kalau dosen minta ubah kapasitas/panjang/harga maks)
const int MAKS_BARANG = 100;
const int MAKS_TRX = 500;
const int HARGA_MAKS = 100000000;
const int STOK_MAKS = 10000;
const int PANJANG_KODE_MAKS = 7;
const int PANJANG_NAMA_MAKS = 29;
const int PANJANG_KATEGORI_MAKS = 14;

// Urutan harus sama dengan item combo box cmbUrut di mainwindow.ui
const int URUT_NAMA = 0;
const int URUT_HARGA = 1;
const int URUT_STOK = 2;

struct Tanggal {
    int hari = 1;
    int bulan = 1;
    int tahun = 2026;
};

struct Barang {
    string kode;
    string nama;
    string kategori;
    int harga = 0;
    int stok = 0;
    int stokMinimum = 0;
    Tanggal tanggalMasuk;
};

struct Transaksi {
    string IdTransaksi;
    string kodeBarang;
    int jumlah = 0;
    long long totalHarga = 0; // long long agar tidak overflow (harga maks x stok maks bisa 1 triliun)
    Tanggal tglTransaksi;
};

bool angkaValid(const string &teks);
bool tanggalValid(int hari, int bulan, int tahun);
bool barangValid(const Barang &b, string &alasan);
string hurufKecil(const string &teks);
bool mengandung(const string &teks, const string &kunci);

int cariDenganKode(const Barang data[], int jumlah, const string &kode);
int cariDenganNama(const Barang data[], int jumlah, const string &nama, int abaikan);
int cariBarang(const Barang data[], int jumlah, const string &kataKunci, int hasil[]);
void urutkanBarang(Barang data[], int jumlah, int kriteria);
// Pakai '&jumlah' (pass by reference) agar jumlahBarang asli di MainWindow ikut berubah
bool hapusBarang(Barang data[], int &jumlah, int indeks);

string buatIdTransaksi(const Transaksi trx[], int jumlahTrx);
bool prosesTransaksi(Barang data[], int jumlahBarang,
                     Transaksi trx[], int &jumlahTrx,
                     const string &kode, int qty,
                     Tanggal tgl, string &pesan);

long long hitungTotalNilaiStok(const Barang data[], int jumlah);
double hitungRataRataHarga(const Barang data[], int jumlah);
int cariStokMenipis(const Barang data[], int jumlah, int hasil[]);

#endif
