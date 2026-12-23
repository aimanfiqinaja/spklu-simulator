# SPKLU: Simulator Manajemen dan Transaksi Berorientasi Objek

Proyek akhir mata kuliah Pemrograman Berorientasi Objek (Program Studi Teknik Komputer,
Fakultas Teknik, Universitas Jenderal Soedirman). Proyek memodelkan Stasiun Pengisian
Kendaraan Listrik Umum (SPKLU) untuk memperagakan asosiasi, agregasi, komposisi,
enkapsulasi, pewarisan, abstraksi, dan polimorfisme dinamis.

Ada dua produk yang saling melengkapi:

1. **Kerangka kode inti C++17** (folder `include/`, `src/`, `test/`): 12 kelas inti,
   ditambah modul emisi (4 kelas) sebagai modul tambahan.
2. **Simulator web** (`web/SPKLU-Simulator-lokal.html`): satu berkas HTML statis (HTML, CSS,
   JavaScript) yang menerjemahkan kelas-kelas C++ yang sama dan memuat uji otomatis U1-U11.

## Struktur

```
spklu/
├── include/   berkas header: deklarasi kelas dan antarmuka
├── src/       implementasi kelas
├── test/      main.cpp (uji U1-U11) dan demo.cpp (program demonstrasi)
├── docs/      laporan dan diagram UML (docs/uml/)
├── web/       simulator web (SPKLU-Simulator-lokal.html)
├── Makefile
└── README.md  cara membangun dan menjalankan
```

| Berkas | Isi |
|---|---|
| `include/kendaraan.h`, `src/kendaraan.cpp` | `KendaraanListrik` (abstrak), `MobilListrik`, `MotorListrik`, `BusListrik` |
| `include/dispenser.h`, `src/dispenser.cpp` | `DispenserPengisi` (abstrak), `FastChargingDC`, `StandardChargingAC` |
| `include/komponen.h`, `src/komponen.cpp` | `TransformatorDaya`, `ProteksiArusLebih` (komposisi) |
| `include/sesi.h`, `src/sesi.cpp` | `SesiPengisian` (asosiasi) |
| `include/pembayaran.h`, `src/pembayaran.cpp` | `GerbangPembayaran` (saldo, transaksi, struk) |
| `include/stasiun.h`, `src/stasiun.cpp` | `StasiunSPKLU` |
| `include/emisi.h`, `src/emisi.cpp` | modul emisi: `SumberEnergi`, `SumberJaringanPLN`, `PanelSurya`, `KalkulatorEmisi` |
| `include/util.h`, `src/util.cpp` | format rupiah dan angka |

## Membangun dan menjalankan

Kebutuhan: `g++` yang mendukung C++17 dan `make`.

```
make            # membangun build/uji dan build/demo
make test       # menjalankan uji U1-U11 (tambahkan -v lewat ./build/uji -v untuk rincian)
make demo       # menjalankan program demonstrasi
make sanitize   # uji dan demo dengan AddressSanitizer dan UBSan
make clean
```

Tanpa `make`:

```
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/*.cpp test/main.cpp -o uji && ./uji
```

## Simulator web

Buka `web/SPKLU-Simulator-lokal.html` pada peramban modern. Tidak memerlukan server atau
basis data. Tab **Uji U1-U11** menjalankan skenario uji otomatis terhadap kelas yang sama
dengan simulator.

## Catatan

- Tarif per kWh dan faktor emisi (FE) adalah **parameter contoh**, bukan nilai resmi.
  Data pengguna dan saldo bersifat fiktif.
- Uji U7 pada versi C++ memeriksa proteksi mode trip. Mode proporsional dan pengaturan
  reset manual hanya tersedia pada simulator web.
- Uji U11 pada versi C++ mencakup `KalkulatorEmisi` dan `SumberEnergi`. Pencatatan emisi
  per sesi hanya tersedia pada simulator web.
- JavaScript tidak memiliki destruktor deterministik, sehingga urutan destruktor pada
  simulator web diperagakan dengan metode `destroy()`. Bukti sesungguhnya ada pada versi C++.
