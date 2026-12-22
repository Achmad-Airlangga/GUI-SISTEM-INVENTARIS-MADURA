#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "berkas.h"

#include <QDate>
#include <QDir>
#include <QHeaderView>
#include <QLineEdit>
#include <QMessageBox>
#include <QTableWidgetItem>

QString formatTanggal(Tanggal t)
{
    QDate tanggal(t.tahun, t.bulan, t.hari);
    return tanggal.toString("yyyy-MM-dd");
}

QString formatRupiah(long long angka)
{
    return "Rp " + QString::number(angka);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // Jika dijalankan dari folder build/, folder data ada satu tingkat di atas ("../data")
    if (QDir("data").exists()) {
        fileBarang = "data/barang.txt";
        fileTransaksi = "data/transaksi.txt";
    } else {
        fileBarang = "../data/barang.txt";
        fileTransaksi = "../data/transaksi.txt";
    }
    siapkanTampilan();
    muatData();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::siapkanTampilan()
{
    ui->tblBarang->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    ui->tblBarang->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    ui->tblBarang->setColumnWidth(0, 75);
    ui->tblBarang->setColumnWidth(2, 95);
    ui->tblBarang->setColumnWidth(3, 100);
    ui->tblBarang->setColumnWidth(4, 55);
    ui->tblBarang->setColumnWidth(5, 50);
    ui->tblBarang->setColumnWidth(6, 105);
    ui->tblTransaksi->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tblTransaksi->horizontalHeader()->setStretchLastSection(true);
    ui->tblRestok->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tblRestok->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);

    ui->cmbKategori->lineEdit()->setMaxLength(PANJANG_KATEGORI_MAKS);
    ui->dtTanggal->setDate(QDate::currentDate());
    ui->statusbar->showMessage("Siap. Data disimpan di folder data/");

    // Jalur tombol/input dari mainwindow.ui ke fungsi di MainWindow
    connect(ui->btnSimpanSemua, &QPushButton::clicked, this, &MainWindow::klikSimpanSemua);
    connect(ui->txtCari, &QLineEdit::textChanged, this, &MainWindow::perbaruiTabelBarang);
    connect(ui->cmbUrut, &QComboBox::currentIndexChanged, this, &MainWindow::perbaruiTabelBarang);
    connect(ui->btnTambah, &QPushButton::clicked, this, &MainWindow::klikTambah);
    connect(ui->btnUbah, &QPushButton::clicked, this, &MainWindow::klikUbah);
    connect(ui->btnHapus, &QPushButton::clicked, this, &MainWindow::klikHapus);
    connect(ui->tblBarang, &QTableWidget::cellDoubleClicked, this, &MainWindow::klikUbah);
    connect(ui->btnSimpanBarang, &QPushButton::clicked, this, &MainWindow::klikSimpanBarang);
    connect(ui->btnBatalForm, &QPushButton::clicked, this, &MainWindow::klikBatalForm);
    connect(ui->cmbBarangJual, &QComboBox::currentIndexChanged, this, &MainWindow::perbaruiInfoPenjualan);
    connect(ui->spnJumlahJual, &QSpinBox::valueChanged, this, &MainWindow::perbaruiInfoPenjualan);
    connect(ui->btnJual, &QPushButton::clicked, this, &MainWindow::klikProsesPenjualan);
}

void MainWindow::muatData()
{
    string peringatan;
    jumlahBarang = bacaBarang(fileBarang, dataBarang, peringatan);
    jumlahTransaksi = bacaTransaksi(fileTransaksi, dataTransaksi, peringatan);
    perbaruiSemuaTampilan();

    if (!peringatan.empty()) {
        QMessageBox::warning(
            this,
            "Beberapa baris data dilewati",
            "Ada baris data yang rusak/duplikat dan dilewati:\n\n" + QString::fromStdString(peringatan));
    }
}

bool MainWindow::simpanSemua()
{
    QDir().mkpath(fileBarang == "data/barang.txt" ? "data" : "../data");
    if (!simpanBarang(fileBarang, dataBarang, jumlahBarang)
        || !simpanTransaksi(fileTransaksi, dataTransaksi, jumlahTransaksi)) {
        QMessageBox::critical(this, "Gagal Menyimpan", "Tidak bisa menulis file di folder data/.");
        ui->statusbar->showMessage("Gagal menyimpan data.");
        return false;
    }
    return true;
}

void MainWindow::perbaruiSemuaTampilan()
{
    perbaruiTabelBarang();
    perbaruiTabelTransaksi();
    perbaruiStatistik();
    perbaruiTabelRestok();
    perbaruiPilihanJual();
}

void MainWindow::perbaruiTabelBarang()
{
    int idxCocok[MAKS_BARANG];
    string kataKunci = ui->txtCari->text().trimmed().toStdString();
    int jumlahCocok = cariBarang(dataBarang, jumlahBarang, kataKunci, idxCocok);

    // Salin ke tampil[] agar urutan asli dataBarang[] tidak berubah saat di-filter/di-sort
    Barang tampil[MAKS_BARANG];
    for (int i = 0; i < jumlahCocok; i++) {
        tampil[i] = dataBarang[idxCocok[i]];
    }
    urutkanBarang(tampil, jumlahCocok, ui->cmbUrut->currentIndex());

    ui->tblBarang->setRowCount(jumlahCocok);
    for (int i = 0; i < jumlahCocok; i++) {
        Barang b = tampil[i];
        QTableWidgetItem *itemHarga = new QTableWidgetItem(formatRupiah(b.harga));
        QTableWidgetItem *itemStok = new QTableWidgetItem(QString::number(b.stok));
        QTableWidgetItem *itemMin = new QTableWidgetItem(QString::number(b.stokMinimum));

        itemHarga->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        itemStok->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        itemMin->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

        ui->tblBarang->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(b.kode)));
        ui->tblBarang->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(b.nama)));
        ui->tblBarang->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(b.kategori)));
        ui->tblBarang->setItem(i, 3, itemHarga);
        ui->tblBarang->setItem(i, 4, itemStok);
        ui->tblBarang->setItem(i, 5, itemMin);
        ui->tblBarang->setItem(i, 6, new QTableWidgetItem(formatTanggal(b.tanggalMasuk)));
    }
}

void MainWindow::perbaruiTabelTransaksi()
{
    ui->tblTransaksi->setRowCount(jumlahTransaksi);
    for (int i = 0; i < jumlahTransaksi; i++) {
        Transaksi t = dataTransaksi[i];
        ui->tblTransaksi->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(t.IdTransaksi)));
        ui->tblTransaksi->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(t.kodeBarang)));
        ui->tblTransaksi->setItem(i, 2, new QTableWidgetItem(QString::number(t.jumlah)));
        ui->tblTransaksi->setItem(i, 3, new QTableWidgetItem(formatRupiah(t.totalHarga)));
        ui->tblTransaksi->setItem(i, 4, new QTableWidgetItem(formatTanggal(t.tglTransaksi)));
    }
    ui->tblTransaksi->scrollToBottom();
}

void MainWindow::perbaruiStatistik()
{
    ui->lblJumlahBarang->setText(QString::number(jumlahBarang));
    ui->lblTotalNilai->setText(formatRupiah(hitungTotalNilaiStok(dataBarang, jumlahBarang)));
    ui->lblRataHarga->setText("Rp " + QString::number(hitungRataRataHarga(dataBarang, jumlahBarang), 'f', 2));

    if (jumlahBarang == 0) {
        ui->lblTermahal->setText("Belum ada barang");
        ui->lblStokTerkecil->setText("Belum ada barang");
        return;
    }

    int idxMahal = 0;
    int idxKecil = 0;
    for (int i = 1; i < jumlahBarang; i++) {
        if (dataBarang[i].harga > dataBarang[idxMahal].harga) {
            idxMahal = i;
        }
        if (dataBarang[i].stok < dataBarang[idxKecil].stok) {
            idxKecil = i;
        }
    }
    ui->lblTermahal->setText(QString::fromStdString(dataBarang[idxMahal].nama)
                             + "\n" + formatRupiah(dataBarang[idxMahal].harga));
    ui->lblStokTerkecil->setText(QString::fromStdString(dataBarang[idxKecil].nama)
                                 + "\n" + QString::number(dataBarang[idxKecil].stok) + " unit");
}

void MainWindow::perbaruiTabelRestok()
{
    int idxMenipis[MAKS_BARANG];
    int jumlahMenipis = cariStokMenipis(dataBarang, jumlahBarang, idxMenipis);
    ui->tblRestok->setRowCount(jumlahMenipis);
    for (int i = 0; i < jumlahMenipis; i++) {
        Barang b = dataBarang[idxMenipis[i]];
        ui->tblRestok->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(b.nama)));
        ui->tblRestok->setItem(i, 1, new QTableWidgetItem(QString::number(b.stok)));
        ui->tblRestok->setItem(i, 2, new QTableWidgetItem(QString::number(b.stokMinimum)));
    }
}

void MainWindow::perbaruiPilihanJual()
{
    QString kodeLama = ui->cmbBarangJual->currentData().toString();
    ui->cmbBarangJual->clear();
    for (int i = 0; i < jumlahBarang; i++) {
        QString kode = QString::fromStdString(dataBarang[i].kode);
        QString nama = QString::fromStdString(dataBarang[i].nama);
        ui->cmbBarangJual->addItem(kode + " - " + nama, kode);
    }
    int idxLama = ui->cmbBarangJual->findData(kodeLama);
    if (idxLama >= 0) {
        ui->cmbBarangJual->setCurrentIndex(idxLama);
    }
    perbaruiInfoPenjualan();
}

// Ambil kode dari kolom 0 agar Ubah/Hapus tetap akurat meski tabel sedang di-filter/di-sort
string MainWindow::ambilKodeTerpilih()
{
    int baris = ui->tblBarang->currentRow();
    if (baris < 0 || ui->tblBarang->item(baris, 0) == nullptr) {
        return "";
    }
    return ui->tblBarang->item(baris, 0)->text().toStdString();
}

void MainWindow::klikTambah()
{
    klikBatalForm();
    ui->txtKode->setFocus();
}

void MainWindow::klikUbah()
{
    int idx = cariDenganKode(dataBarang, jumlahBarang, ambilKodeTerpilih());
    if (idx == -1) {
        QMessageBox::information(this, "Pilih Barang", "Pilih satu baris barang di tabel terlebih dahulu.");
        return;
    }

    Barang b = dataBarang[idx];
    kodeSedangDiedit = b.kode;
    ui->txtKode->setText(QString::fromStdString(b.kode));
    ui->txtNama->setText(QString::fromStdString(b.nama));
    ui->cmbKategori->setCurrentText(QString::fromStdString(b.kategori));
    ui->spnHarga->setValue(b.harga);
    ui->spnStok->setValue(b.stok);
    ui->spnStokMin->setValue(b.stokMinimum);
    ui->dtTanggal->setDate(QDate(b.tanggalMasuk.tahun, b.tanggalMasuk.bulan, b.tanggalMasuk.hari));
    ui->txtKode->setFocus();
    ui->statusbar->showMessage("Sedang mengubah data: " + QString::fromStdString(b.kode));
}

void MainWindow::klikHapus()
{
    int idx = cariDenganKode(dataBarang, jumlahBarang, ambilKodeTerpilih());
    if (idx == -1) {
        QMessageBox::information(this, "Pilih Barang", "Pilih satu baris barang yang ingin dihapus.");
        return;
    }

    Barang target = dataBarang[idx];
    int jawab = QMessageBox::question(
        this,
        "Konfirmasi Hapus",
        "Hapus " + QString::fromStdString(target.nama) + " (" + QString::fromStdString(target.kode) + ")?",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);

    if (jawab != QMessageBox::Yes) {
        return;
    }

    hapusBarang(dataBarang, jumlahBarang, idx);
    if (hurufKecil(kodeSedangDiedit) == hurufKecil(target.kode)) {
        klikBatalForm();
    }
    perbaruiSemuaTampilan();
    if (simpanSemua()) {
        ui->statusbar->showMessage(QString::fromStdString(target.nama) + " berhasil dihapus.");
    }
}

void MainWindow::klikSimpanBarang()
{
    QDate tgl = ui->dtTanggal->date();
    Barang b;
    b.kode = ui->txtKode->text().trimmed().toUpper().toStdString();
    b.nama = ui->txtNama->text().trimmed().toStdString();
    b.kategori = ui->cmbKategori->currentText().trimmed().toStdString();
    b.harga = ui->spnHarga->value();
    b.stok = ui->spnStok->value();
    b.stokMinimum = ui->spnStokMin->value();
    b.tanggalMasuk = {tgl.day(), tgl.month(), tgl.year()};

    string alasan;
    if (!barangValid(b, alasan)) {
        QMessageBox::warning(this, "Input Belum Valid", QString::fromStdString(alasan));
        return;
    }

    int idxKode = cariDenganKode(dataBarang, jumlahBarang, b.kode);
    bool modeEdit = !kodeSedangDiedit.empty();

    if (modeEdit) {
        int idxLama = cariDenganKode(dataBarang, jumlahBarang, kodeSedangDiedit);
        if (idxLama == -1) {
            QMessageBox::warning(this, "Data Berubah", "Barang yang sedang diubah sudah tidak ada.");
            klikBatalForm();
            return;
        }
        if (idxKode != -1 && idxKode != idxLama) {
            QMessageBox::warning(this, "Kode Duplikat", "Kode barang tersebut sudah dipakai.");
            return;
        }
        if (cariDenganNama(dataBarang, jumlahBarang, b.nama, idxLama) != -1) {
            QMessageBox::warning(this, "Nama Duplikat", "Nama barang tersebut sudah dipakai.");
            return;
        }
        dataBarang[idxLama] = b;
    } else {
        if (jumlahBarang >= MAKS_BARANG) {
            QMessageBox::warning(this, "Kapasitas Penuh", "Data barang sudah penuh (maksimal 100).");
            return;
        }
        if (idxKode != -1) {
            QMessageBox::warning(this, "Kode Duplikat", "Kode barang tersebut sudah dipakai.");
            return;
        }
        if (cariDenganNama(dataBarang, jumlahBarang, b.nama, -1) != -1) {
            QMessageBox::warning(this, "Nama Duplikat", "Nama barang tersebut sudah dipakai.");
            return;
        }
        dataBarang[jumlahBarang] = b;
        jumlahBarang++;
    }

    perbaruiSemuaTampilan();
    if (simpanSemua()) {
        klikBatalForm();
        ui->statusbar->showMessage(QString::fromStdString(b.nama)
                                   + (modeEdit ? " berhasil diperbarui." : " berhasil ditambahkan."));
    }
}

void MainWindow::klikBatalForm()
{
    kodeSedangDiedit = "";
    ui->txtKode->clear();
    ui->txtNama->clear();
    ui->cmbKategori->setCurrentIndex(-1);
    ui->cmbKategori->setEditText("");
    ui->spnHarga->setValue(0);
    ui->spnStok->setValue(0);
    ui->spnStokMin->setValue(0);
    ui->dtTanggal->setDate(QDate::currentDate());
    ui->statusbar->showMessage("Form barang siap digunakan.");
}

void MainWindow::klikSimpanSemua()
{
    if (simpanSemua()) {
        ui->statusbar->showMessage("Semua data berhasil disimpan.");
        QMessageBox::information(this, "Berhasil", "Data barang dan transaksi berhasil disimpan.");
    }
}

void MainWindow::perbaruiInfoPenjualan()
{
    string kode = ui->cmbBarangJual->currentData().toString().toStdString();
    int idx = cariDenganKode(dataBarang, jumlahBarang, kode);
    if (idx == -1) {
        ui->lblInfoJual->setText("Tambahkan barang terlebih dahulu.");
        ui->spnJumlahJual->setEnabled(false);
        return;
    }

    Barang b = dataBarang[idx];
    ui->spnJumlahJual->setEnabled(b.stok > 0);
    ui->spnJumlahJual->setMaximum(b.stok > 0 ? b.stok : 1);

    // Samakan rumus diskon di sini jika prosesTransaksi() diubah
    long long total = static_cast<long long>(b.harga) * ui->spnJumlahJual->value();
    ui->lblInfoJual->setText("Harga: " + formatRupiah(b.harga)
                             + " | Stok: " + QString::number(b.stok)
                             + "\nTotal: " + formatRupiah(total));
}

void MainWindow::klikProsesPenjualan()
{
    string kode = ui->cmbBarangJual->currentData().toString().toStdString();
    int idx = cariDenganKode(dataBarang, jumlahBarang, kode);
    int qty = ui->spnJumlahJual->value();
    QDate hariIni = QDate::currentDate();
    Tanggal tgl = {hariIni.day(), hariIni.month(), hariIni.year()};

    string pesan;
    if (!prosesTransaksi(dataBarang, jumlahBarang, dataTransaksi, jumlahTransaksi, kode, qty, tgl, pesan)) {
        QMessageBox::warning(this, "Transaksi Gagal", QString::fromStdString(pesan));
        return;
    }

    long long total = dataTransaksi[jumlahTransaksi - 1].totalHarga;
    QString namaBarang = QString::fromStdString(dataBarang[idx].nama);
    perbaruiSemuaTampilan();
    if (simpanSemua()) {
        ui->statusbar->showMessage("Penjualan tercatat: " + QString::fromStdString(pesan));
        QMessageBox::information(
            this,
            "Penjualan Berhasil",
            QString::number(qty) + " unit " + namaBarang + " terjual.\n"
            "Total: " + formatRupiah(total) + "\n"
            "ID Transaksi: " + QString::fromStdString(pesan));
    }
}
