// sesi.h - SesiPengisian: ASOSIASI (hanya menyimpan referensi, tidak memiliki)
#pragma once
#include "dispenser.h"
#include "kendaraan.h"

class GerbangPembayaran;

class SesiPengisian {
    static int seq_;
    string id_, pengguna_, status_ = "MENUNGGU", alasan_;
    KendaraanListrik* kendaraan_;
    DispenserPengisi* dispenser_;
    GerbangPembayaran* gerbang_;
    double targetSoc_, socAwal_, socAkhir_, tarif_;
    double energiKwh_ = 0, biayaRp_ = 0, estimasiRp_ = 0;
    double dibayarRp_ = 0, kurangRp_ = 0, saldoSebelum_ = 0, saldoSesudah_ = 0;
    double menitMulai_ = 0, menitSelesai_ = -1;
public:
    SesiPengisian(string pengguna, KendaraanListrik* k, DispenserPengisi* d,
                  GerbangPembayaran* g, double targetSoc = 100.0);

    void catat(double kwh);                                  // Biaya = E x tarif
    void aktifkan(double estimasi, double menit);
    void tolak(const string& alasan, double menit);
    void akhiri(const string& status, const string& alasan, double menit);
    void catatPembayaran(double dibayar, double sebelum, double sesudah, double kurang);

    bool aktif() const { return status_ == "AKTIF"; }
    const string& getId() const { return id_; }
    const string& getPengguna() const { return pengguna_; }
    const string& getStatus() const { return status_; }
    const string& getAlasan() const { return alasan_; }
    KendaraanListrik* getKendaraan() const { return kendaraan_; }
    DispenserPengisi* getDispenser() const { return dispenser_; }
    GerbangPembayaran* getGerbang() const { return gerbang_; }
    double getTargetSoc() const { return targetSoc_; }
    double getSocAwal() const { return socAwal_; }
    double getSocAkhir() const { return socAkhir_; }
    double getTarif() const { return tarif_; }
    double getEnergiKwh() const { return energiKwh_; }
    double getBiayaRp() const { return biayaRp_; }
    double getEstimasiRp() const { return estimasiRp_; }
    double getDibayarRp() const { return dibayarRp_; }
    double getKurangRp() const { return kurangRp_; }
    double getSaldoSebelum() const { return saldoSebelum_; }
    double getSaldoSesudah() const { return saldoSesudah_; }
    double getMenitMulai() const { return menitMulai_; }
    double getMenitSelesai() const { return menitSelesai_; }
};
