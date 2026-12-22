#include "data.h"

#include <cctype>

bool angkaValid(const string &teks)
{
    if (teks.empty() || teks.length() > 15) {
        return false;
    }
    for (int i = 0; i < (int)teks.length(); i++) {
        if (!isdigit(static_cast<unsigned char>(teks[i]))) {
            return false;
        }
    }
    return true;
}

bool tanggalValid(int hari, int bulan, int tahun)
{
    if (tahun < 2000 || tahun > 2100) return false;
    if (bulan < 1 || bulan > 12) return false;

    int maksHari = 31;
    if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
        maksHari = 30;
    } else if (bulan == 2) {
        bool kabisat = (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);
        maksHari = kabisat ? 29 : 28;
    }
    return (hari >= 1 && hari <= maksHari);
}

string hurufKecil(const string &teks)
{
    string hasil = teks;
    for (int i = 0; i < (int)hasil.length(); i++) {
        hasil[i] = static_cast<char>(tolower(static_cast<unsigned char>(hasil[i])));
    }
    return hasil;
}

bool mengandung(const string &teks, const string &kunci)
{
    if (kunci.empty()) return true;
    return hurufKecil(teks).find(hurufKecil(kunci)) != string::npos;
}

bool barangValid(const Barang &b, string &alasan)
{
    if (b.kode.length() < 4 || (int)b.kode.length() > PANJANG_KODE_MAKS) {
        alasan = "Kode harus 4 sampai 7 karakter (contoh: BRG001).";
        return false;
    }
    // Ubah awalan kode di sini (dan cek juga prefix "brg" di berkas.cpp -> bacaTransaksi)
    if (b.kode.substr(0, 3) != "BRG") {
        alasan = "Kode harus diawali huruf besar BRG.";
        return false;
    }
    for (int i = 0; i < (int)b.kode.length(); i++) {
        if (!isalnum(static_cast<unsigned char>(b.kode[i]))) {
            alasan = "Kode hanya boleh berisi huruf dan angka.";
            return false;
        }
    }

    if (b.nama.empty() || (int)b.nama.length() > PANJANG_NAMA_MAKS) {
        alasan = "Nama wajib diisi dan maksimal 29 karakter.";
        return false;
    }
    if (b.kategori.empty() || (int)b.kategori.length() > PANJANG_KATEGORI_MAKS) {
        alasan = "Kategori wajib diisi dan maksimal 14 karakter.";
        return false;
    }
    // Tanda '|' dan enter dilarang karena dipakai sebagai pemisah kolom/baris di barang.txt
    if (b.nama.find('|') != string::npos || b.nama.find('\n') != string::npos || b.nama.find('\r') != string::npos
        || b.kategori.find('|') != string::npos || b.kategori.find('\n') != string::npos || b.kategori.find('\r') != string::npos) {
        alasan = "Nama dan kategori tidak boleh mengandung tanda | atau enter.";
        return false;
    }

    if (b.harga < 0 || b.harga > HARGA_MAKS) {
        alasan = "Harga harus antara Rp0 sampai Rp100.000.000.";
        return false;
    }
    if (b.stok < 0 || b.stok > STOK_MAKS || b.stokMinimum < 0 || b.stokMinimum > STOK_MAKS) {
        alasan = "Stok dan stok minimum harus antara 0 sampai 10.000.";
        return false;
    }
    if (!tanggalValid(b.tanggalMasuk.hari, b.tanggalMasuk.bulan, b.tanggalMasuk.tahun)) {
        alasan = "Tanggal masuk tidak valid (tahun 2000 sampai 2100).";
        return false;
    }

    alasan = "";
    return true;
}

int cariDenganKode(const Barang data[], int jumlah, const string &kode)
{
    string target = hurufKecil(kode);
    for (int i = 0; i < jumlah; i++) {
        if (hurufKecil(data[i].kode) == target) {
            return i;
        }
    }
    return -1;
}

// 'abaikan' melewati indeks barang yang sedang diedit agar tidak dianggap duplikat dengan dirinya sendiri (-1 saat tambah baru)
int cariDenganNama(const Barang data[], int jumlah, const string &nama, int abaikan)
{
    string target = hurufKecil(nama);
    for (int i = 0; i < jumlah; i++) {
        if (i != abaikan && hurufKecil(data[i].nama) == target) {
            return i;
        }
    }
    return -1;
}

int cariBarang(const Barang data[], int jumlah, const string &kataKunci, int hasil[])
{
    int ketemu = 0;
    for (int i = 0; i < jumlah; i++) {
        bool cocokKode = mengandung(data[i].kode, kataKunci);
        bool cocokNama = mengandung(data[i].nama, kataKunci);
        bool cocokKategori = mengandung(data[i].kategori, kataKunci);

        if (cocokKode || cocokNama || cocokKategori) {
            hasil[ketemu] = i;
            ketemu++;
        }
    }
    return ketemu;
}

// Selection sort: untuk descending (terbesar dulu), ganti '<' menjadi '>' yang for tidak usah diubah
void urutkanBarang(Barang data[], int jumlah, int kriteria)
{
    for (int i = 0; i < jumlah - 1; i++) {
        int terkecil = i;

        for (int j = i + 1; j < jumlah; j++) {
            bool lebihKecil = false;

            if (kriteria == URUT_HARGA) {
                lebihKecil = (data[j].harga < data[terkecil].harga)
                    || (data[j].harga == data[terkecil].harga
                        && hurufKecil(data[j].nama) < hurufKecil(data[terkecil].nama));
            } else if (kriteria == URUT_STOK) {
                lebihKecil = (data[j].stok > data[terkecil].stok)
                    || (data[j].stok == data[terkecil].stok
                        && hurufKecil(data[j].nama) < hurufKecil(data[terkecil].nama));
            } else {
                lebihKecil = hurufKecil(data[j].nama) < hurufKecil(data[terkecil].nama);
            }

            if (lebihKecil) {
                terkecil = j;
            }
        }

        if (terkecil != i) {
            Barang temp = data[i];
            data[i] = data[terkecil];
            data[terkecil] = temp;
        }
    }
}

bool hapusBarang(Barang data[], int &jumlah, int indeks)
{
    if (indeks < 0 || indeks >= jumlah) {
        return false;
    }

    for (int i = indeks; i < jumlah - 1; i++) {
        data[i] = data[i + 1];
    }
    jumlah--;
    return true;
}

// Cari nomor terbesar (bukan jumlahTrx+1) agar ID tidak bentrok walau ada baris transaksi yang dihapus manual
string buatIdTransaksi(const Transaksi trx[], int jumlahTrx)
{
    int nomorTerbesar = 0;
    for (int i = 0; i < jumlahTrx; i++) {
        if (trx[i].IdTransaksi.length() > 3) {
            string bagianAngka = trx[i].IdTransaksi.substr(3);
            if (angkaValid(bagianAngka)) {
                int nomor = stoi(bagianAngka);
                if (nomor > nomorTerbesar) {
                    nomorTerbesar = nomor;
                }
            }
        }
    }

    int nomorBaru = nomorTerbesar + 1;
    string angka = to_string(nomorBaru);

    if (nomorBaru < 10) {
        return "TRX00" + angka;
    } else if (nomorBaru < 100) {
        return "TRX0" + angka;
    }
    return "TRX" + angka;
}

bool prosesTransaksi(Barang data[], int jumlahBarang,
                     Transaksi trx[], int &jumlahTrx,
                     const string &kode, int qty,
                     Tanggal tgl, string &pesan)
{
    int idx = cariDenganKode(data, jumlahBarang, kode);
    if (idx == -1) {
        pesan = "Barang tidak ditemukan.";
        return false;
    }
    if (qty <= 0 || qty > data[idx].stok) {
        pesan = "Stok tidak cukup.";
        return false;
    }
    if (jumlahTrx >= MAKS_TRX) {
        pesan = "Kapasitas riwayat transaksi penuh.";
        return false;
    }

    Transaksi baru;
    baru.IdTransaksi = buatIdTransaksi(trx, jumlahTrx);
    baru.kodeBarang = data[idx].kode;
    baru.jumlah = qty;
    // Jika minta diskon (misal >= 5 unit), ubah totalHarga di sini dan samakan di perbaruiInfoPenjualan()
    baru.totalHarga = static_cast<long long>(data[idx].harga) * qty;
    baru.tglTransaksi = tgl;

    data[idx].stok = data[idx].stok - qty;
    trx[jumlahTrx] = baru;
    jumlahTrx++;

    pesan = baru.IdTransaksi;
    return true;
}

long long hitungTotalNilaiStok(const Barang data[], int jumlah)
{
    long long total = 0;
    for (int i = 0; i < jumlah; i++) {
        total += static_cast<long long>(data[i].harga) * data[i].stok;
    }
    return total;
}

double hitungRataRataHarga(const Barang data[], int jumlah)
{
    if (jumlah == 0) {
        return 0.0;
    }
    long long totalHarga = 0;
    for (int i = 0; i < jumlah; i++) {
        totalHarga += data[i].harga;
    }
    return static_cast<double>(totalHarga) / jumlah;
}

int cariStokMenipis(const Barang data[], int jumlah, int hasil[])
{
    int ketemu = 0;
    for (int i = 0; i < jumlah; i++) {
        if (data[i].stok <= data[i].stokMinimum) {
            hasil[ketemu] = i;
            ketemu++;
        }
    }

    for (int i = 0; i < ketemu - 1; i++) {
        int idxMin = i;
        for (int j = i + 1; j < ketemu; j++) {
            if (data[hasil[j]].stok < data[hasil[idxMin]].stok) {
                idxMin = j;
            }
        }
        if (idxMin != i) {
            int temp = hasil[i];
            hasil[i] = hasil[idxMin];
            hasil[idxMin] = temp;
        }
    }
    return ketemu;
}
