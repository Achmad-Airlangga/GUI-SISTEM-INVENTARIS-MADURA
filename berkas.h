#ifndef BERKAS_H
#define BERKAS_H

#include "data.h"
#include <string>
using namespace std;

int bacaBarang(const string &namaFile, Barang data[], string &peringatan);
bool simpanBarang(const string &namaFile, const Barang data[], int jumlah);

int bacaTransaksi(const string &namaFile, Transaksi trx[], string &peringatan);
bool simpanTransaksi(const string &namaFile, const Transaksi trx[], int jumlah);

#endif
