// stasiun.h - StasiunSPKLU
// KOMPOSISI: TransformatorDaya dan ProteksiArusLebih (ikut dibuat dan dihancurkan)
// AGREGASI : DispenserPengisi* (tidak di-delete), ASOSIASI: SesiPengisian*
#pragma once
#include "komponen.h"
#include "pembayaran.h"
#include "sesi.h"
#include <vector>

class StasiunSPKLU {
    string nama_;
    TransformatorDaya trafo_;
    ProteksiArusLebih proteksi_;
    vector<DispenserPengisi*> dispenser_;
    vector<SesiPengisian*> sesi_;
    double menit_ = 0.0;                      // jam simulasi
    SesiPengisian* sesiDari(KendaraanListrik* k) const;
public:
    StasiunSPKLU(string nama, double kapasitasKw);
    ~StasiunSPKLU();
    const string& getNama() const { return nama_; }
    double getKapasitasKw() const { return trafo_.getKapasitasKw(); }
    bool isTrip() const { return proteksi_.isTrip(); }
    int jumlahDispenser() const { return (int)dispenser_.size(); }
    int jumlahSesiAktif() const { return (int)sesi_.size(); }
    void tambahDispenser(DispenserPengisi* d) { dispenser_.push_back(d); }

    bool mulaiSesi(SesiPengisian& sesi);
    void hentikanSesi(SesiPengisian* s, const string& alasan, const string& status = "DIHENTIKAN");
    void simulasi(double menit, bool catat = true);
};
