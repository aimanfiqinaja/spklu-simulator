// pembayaran.h - GerbangPembayaran: verifikasi saldo, proses transaksi, cetak struk
#pragma once
#include "sesi.h"
#include <map>

class GerbangPembayaran {
    map<string, double> saldo_;              // data pengguna fiktif
public:
    GerbangPembayaran();
    ~GerbangPembayaran();
    void daftarkan(const string& nama, double saldo);
    double saldoDari(const string& nama) const;
    void isiSaldo(const string& nama, double jumlah);
    bool verifikasi(const string& nama, double estimasiRp, string* pesan = nullptr) const;
    void proses(SesiPengisian& sesi);                           // bayar min(biaya, saldo)
    void cetakStruk(const SesiPengisian& s, const string& namaStasiun) const;
};
