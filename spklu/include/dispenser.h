// dispenser.h - DispenserPengisi (abstrak) dan turunannya
// Konsep: AGREGASI ke KendaraanListrik* (kendaraan tidak dimiliki)
#pragma once
#include "kendaraan.h"
#include <utility>
#include <vector>

class DispenserPengisi {
private:
    string id_;
    double dayaKw_;                          // daya per konektor (kW)
    vector<KendaraanListrik*> slot_;         // tidak dimiliki
public:
    DispenserPengisi(string id, double dayaKw);
    virtual ~DispenserPengisi();
    const string& getId() const { return id_; }
    double getDayaKw() const { return dayaKw_; }
    int jumlahTerpasang() const { return (int)slot_.size(); }
    double bebanKw() const { return dayaKw_ * slot_.size(); }
    virtual double getTarifPerKwh() const = 0;

    bool pasangKendaraan(KendaraanListrik* k);       // false bila null atau sudah terpasang
    void lepasKendaraan(KendaraanListrik* k);
    bool adaKendaraan(const KendaraanListrik* k) const;
    // energi yang diterima tiap kendaraan pada satu langkah waktu
    vector<pair<KendaraanListrik*, double>> salurkanRinci(double menit);
    double salurkan(double menit);
};

class FastChargingDC : public DispenserPengisi {
public:
    using DispenserPengisi::DispenserPengisi;
    double getTarifPerKwh() const override { return 3000.0; }  // parameter contoh
};

class StandardChargingAC : public DispenserPengisi {
public:
    using DispenserPengisi::DispenserPengisi;
    double getTarifPerKwh() const override { return 2500.0; }  // parameter contoh
};
