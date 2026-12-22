# GUI Sistem Inventaris Warung Madura

Perpaduan terbaik dari `InventarisMaduraUASSSSSSSSS` (kode ringkas, mudah dibaca, lebar kolom tabel rapi) dan `CobaLagi` (validasi aman, ID transaksi anti-bentrok, cek duplikat ID transaksi & hasil tulis file).

## Struktur File
- `CMakeLists.txt` : konfigurasi build CMake (`AUTOMOC`, `AUTOUIC`, `Qt6::Widgets`)
- `main.cpp` : titik awal aplikasi
- `data.h` / `data.cpp` : konstanta, struct (`Tanggal`, `Barang`, `Transaksi`), validasi, pencarian, selection sort, hapus, transaksi, statistik
- `berkas.h` / `berkas.cpp` : baca & tulis `data/barang.txt` (9 kolom) dan `data/transaksi.txt` (7 kolom)
- `mainwindow.ui` : desain tampilan Qt Designer
- `mainwindow.h` / `mainwindow.cpp` : penghubung widget `.ui` ke fungsi di `data.cpp` & `berkas.cpp`
- `data/` : file penyimpanan teks (`barang.txt`, `transaksi.txt`)

## Cara Build & Jalankan (Windows)
```powershell
cmake -S . -B build -G Ninja
cmake --build build
.\build\inventaris.exe
```
