#include "berkas.h"

#include <fstream>

// Memecah satu baris berformat delimiter '|' menjadi kolom-kolom teks.
int pisahKolom(const string &baris, string kolom[], int maksKolom)
{
    int jumlahKolom = 1;
    for (int i = 0; i < maksKolom; i++) {
        kolom[i] = "";
    }

    for (int i = 0; i < (int)baris.length(); i++) {
        if (baris[i] == '|') {
            jumlahKolom++;
        } else if (baris[i] == '\r') {
            // Abaikan '\r' dari format baris Windows
        } else if (jumlahKolom <= maksKolom) {
            kolom[jumlahKolom - 1] += baris[i];
        }
    }
    return jumlahKolom;
}

// Format 9 kolom: kode|nama|kategori|harga|stok|stokMinimum|hari|bulan|tahun
<<<<<<< HEAD
// Kal0 tambah field baru di struct Barang, ubah angka 9 & urutan kolom di bacaBarang + simpanBarang
=======
// (Kalau tambah field baru di struct Barang, ubah angka 9 & urutan kolom di bacaBarang + simpanBarang)
// Membaca barang dari file, melewati baris salah/duplikat, dan mengumpulkan peringatannya.
>>>>>>> c04cac0 (woro woro)
int bacaBarang(const string &namaFile, Barang data[], string &peringatan)
{
    ifstream file(namaFile);
    if (!file) {
        return 0;
    }

    int jumlah = 0;
    int nomorBaris = 0;
    string baris;

    while (getline(file, baris)) {
        nomorBaris++;
        if (baris.empty() || baris == "\r") {
            peringatan += "barang.txt baris " + to_string(nomorBaris) + ": baris kosong dilewati.\n";
            continue;
        }

        // pisahin kolom
        string kolom[9];
        if (pisahKolom(baris, kolom, 9) != 9) {
            peringatan += "barang.txt baris " + to_string(nomorBaris) + ": jumlah kolom harus 9.\n";
            continue;
        }

        bool angkaOk = true;
        for (int i = 3; i < 9; i++) {
            if (!angkaValid(kolom[i]) || kolom[i].length() > 9) {
                angkaOk = false;
            }
        }
        if (!angkaOk) {
            peringatan += "barang.txt baris " + to_string(nomorBaris) + ": angka tidak valid.\n";
            continue;
        }

        Barang b;
        b.kode = kolom[0];
        b.nama = kolom[1];
        b.kategori = kolom[2];
        b.harga = stoi(kolom[3]);
        b.stok = stoi(kolom[4]);
        b.stokMinimum = stoi(kolom[5]);
        b.tanggalMasuk.hari = stoi(kolom[6]);
        b.tanggalMasuk.bulan = stoi(kolom[7]);
        b.tanggalMasuk.tahun = stoi(kolom[8]);

        string alasan;
        if (!barangValid(b, alasan)) {
            peringatan += "barang.txt baris " + to_string(nomorBaris) + " (" + b.kode + "): " + alasan + "\n";
            continue;
        }
        if (cariDenganKode(data, jumlah, b.kode) != -1) {
            peringatan += "barang.txt baris " + to_string(nomorBaris) + ": kode " + b.kode + " duplikat.\n";
            continue;
        }
        if (cariDenganNama(data, jumlah, b.nama, -1) != -1) {
            peringatan += "barang.txt baris " + to_string(nomorBaris) + ": nama " + b.nama + " duplikat.\n";
            continue;
        }
        if (jumlah >= MAKS_BARANG) {
            peringatan += "barang.txt baris " + to_string(nomorBaris) + ": kapasitas penuh.\n";
            break;
        }

        data[jumlah] = b;
        jumlah++;
    }

    file.close();
    return jumlah;
}

// Menulis seluruh data barang ke file dalam format sembilan kolom.
bool simpanBarang(const string &namaFile, const Barang data[], int jumlah)
{
    ofstream file(namaFile);
    if (!file) {
        return false;
    }

    for (int i = 0; i < jumlah; i++) {
        file << data[i].kode << "|"
             << data[i].nama << "|"
             << data[i].kategori << "|"
             << data[i].harga << "|"
             << data[i].stok << "|"
             << data[i].stokMinimum << "|"
             << data[i].tanggalMasuk.hari << "|"
             << data[i].tanggalMasuk.bulan << "|"
             << data[i].tanggalMasuk.tahun << "\n";
    }

    file.close();
    return !file.fail();
}

// Format 7 kolom: id|kodeBarang|jumlah|totalHarga|hari|bulan|tahun
// Membaca transaksi dari file dan melewati baris dengan format atau nilai yang tidak valid.
int bacaTransaksi(const string &namaFile, Transaksi trx[], string &peringatan)
{
    ifstream file(namaFile);
    if (!file) {
        return 0;
    }

    int jumlah = 0;
    int nomorBaris = 0;
    string baris;

    while (getline(file, baris)) {
        nomorBaris++;
        if (baris.empty() || baris == "\r") {
            peringatan += "transaksi.txt baris " + to_string(nomorBaris) + ": baris kosong dilewati.\n";
            continue;
        }

        string kolom[7];
        if (pisahKolom(baris, kolom, 7) != 7) {
            peringatan += "transaksi.txt baris " + to_string(nomorBaris) + ": jumlah kolom harus 7.\n";
            continue;
        }

        string id = kolom[0];
        string kodeBarang = kolom[1];
        // Samakan "brg" jika awalan kode barang diubah di data.cpp
        bool prefixOk = id.length() >= 4 && id.length() <= 12
            && hurufKecil(id.substr(0, 3)) == "trx"
            && kodeBarang.length() >= 4
            && hurufKecil(kodeBarang.substr(0, 3)) == "brg";

        bool angkaOk = angkaValid(kolom[2]) && kolom[2].length() <= 9
            && angkaValid(kolom[3])
            && angkaValid(kolom[4]) && kolom[4].length() <= 2
            && angkaValid(kolom[5]) && kolom[5].length() <= 2
            && angkaValid(kolom[6]) && kolom[6].length() <= 4;

        if (!prefixOk || !angkaOk) {
            peringatan += "transaksi.txt baris " + to_string(nomorBaris) + ": format tidak valid.\n";
            continue;
        }

        Transaksi t;
        t.IdTransaksi = id;
        t.kodeBarang = kodeBarang;
        t.jumlah = stoi(kolom[2]);
        t.totalHarga = stoll(kolom[3]);
        t.tglTransaksi.hari = stoi(kolom[4]);
        t.tglTransaksi.bulan = stoi(kolom[5]);
        t.tglTransaksi.tahun = stoi(kolom[6]);

        if (t.jumlah <= 0 || t.totalHarga < 0
            || !tanggalValid(t.tglTransaksi.hari, t.tglTransaksi.bulan, t.tglTransaksi.tahun)) {
            peringatan += "transaksi.txt baris " + to_string(nomorBaris) + ": nilai atau tanggal tidak valid.\n";
            continue;
        }

        bool duplikat = false;
        for (int i = 0; i < jumlah; i++) {
            if (hurufKecil(trx[i].IdTransaksi) == hurufKecil(t.IdTransaksi)) {
                duplikat = true;
                break;
            }
        }
        if (duplikat) {
            peringatan += "transaksi.txt baris " + to_string(nomorBaris) + ": ID " + t.IdTransaksi + " duplikat.\n";
            continue;
        }
        if (jumlah >= MAKS_TRX) {
            peringatan += "transaksi.txt baris " + to_string(nomorBaris) + ": kapasitas penuh.\n";
            break;
        }

        trx[jumlah] = t;
        jumlah++;
    }

    file.close();
    return jumlah;
}

// Menulis seluruh riwayat transaksi ke file dalam format tujuh kolom.
bool simpanTransaksi(const string &namaFile, const Transaksi trx[], int jumlah)
{
    ofstream file(namaFile);
    if (!file) {
        return false;
    }

    for (int i = 0; i < jumlah; i++) {
        file << trx[i].IdTransaksi << "|"
             << trx[i].kodeBarang << "|"
             << trx[i].jumlah << "|"
             << trx[i].totalHarga << "|"
             << trx[i].tglTransaksi.hari << "|"
             << trx[i].tglTransaksi.bulan << "|"
             << trx[i].tglTransaksi.tahun << "\n";
    }

    file.close();
    return !file.fail();
}
