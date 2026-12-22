#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "data.h"
#include <QMainWindow>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void perbaruiTabelBarang();
    void klikTambah();
    void klikUbah();
    void klikHapus();
    void klikSimpanBarang();
    void klikBatalForm();
    void klikSimpanSemua();
    void perbaruiInfoPenjualan();
    void klikProsesPenjualan();

private:
    void siapkanTampilan();
    void muatData();
    bool simpanSemua();
    void perbaruiSemuaTampilan();
    void perbaruiTabelTransaksi();
    void perbaruiStatistik();
    void perbaruiTabelRestok();
    void perbaruiPilihanJual();
    string ambilKodeTerpilih();

    Ui::MainWindow *ui;
    string fileBarang;
    string fileTransaksi;
    Barang dataBarang[MAKS_BARANG];
    int jumlahBarang = 0;
    Transaksi dataTransaksi[MAKS_TRX];
    int jumlahTransaksi = 0;
    string kodeSedangDiedit; // kosong = mode tambah, terisi = kode lama saat mode ubah
};

#endif
