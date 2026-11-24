#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
 
// ===== Kelas abstrak: KendaraanListrik (abstraksi + enkapsulasi) =====
class KendaraanListrik {
private:
    string id_;
    double kapasitasKwh_;
    double energiKwh_;
protected:
    double tambahEnergi(double kwh) {       // invarian: 0 <= energi <= kapasitas
        if (kwh <= 0) return 0.0;
        double diterima = min(kwh, kapasitasKwh_ - energiKwh_);
        energiKwh_ += diterima;
        return diterima;
    }
    void terimaDenganTaper(double kwh, double ambangSoc) {
        double soc = getSOC();
        double faktor = (soc <= ambangSoc) ? 1.0
                      : (100.0 - soc) / (100.0 - ambangSoc);
        tambahEnergi(kwh * faktor);
    }
public:
    KendaraanListrik(string id, double kapasitasKwh, double socAwal)
        : id_(move(id)), kapasitasKwh_(kapasitasKwh), energiKwh_(0.0) {
        if (kapasitasKwh_ <= 0) throw invalid_argument("kapasitas harus > 0");
        energiKwh_ = kapasitasKwh_ * clamp(socAwal, 0.0, 100.0) / 100.0;
    }
    virtual ~KendaraanListrik() {
        cout << "  [~KendaraanListrik] " << id_ << "\n";
    }
    const string& getId() const { return id_; }
    double getEnergiKwh() const { return energiKwh_; }
    virtual void terimaArus(double kwh) = 0;
    virtual double getSOC() const = 0;
    virtual double getKapasitasBaterai() const = 0;
};
// pure virtual boleh punya badan -> logika bersama tidak diduplikasi
double KendaraanListrik::getSOC() const {
    return 100.0 * energiKwh_ / kapasitasKwh_;
}
double KendaraanListrik::getKapasitasBaterai() const { return kapasitasKwh_; }
 
class MobilListrik : public KendaraanListrik {
public:
    using KendaraanListrik::KendaraanListrik;
    void terimaArus(double kwh) override { terimaDenganTaper(kwh, 80.0); }
    double getSOC() const override { return KendaraanListrik::getSOC(); }
    double getKapasitasBaterai() const override {
        return KendaraanListrik::getKapasitasBaterai();
    }
};
class MotorListrik : public KendaraanListrik {
public:
    using KendaraanListrik::KendaraanListrik;
    void terimaArus(double kwh) override { terimaDenganTaper(kwh, 90.0); }
    double getSOC() const override { return KendaraanListrik::getSOC(); }
    double getKapasitasBaterai() const override {
        return KendaraanListrik::getKapasitasBaterai();
    }
};
class BusListrik : public KendaraanListrik {
public:
    using KendaraanListrik::KendaraanListrik;
    void terimaArus(double kwh) override { terimaDenganTaper(kwh, 70.0); }
    double getSOC() const override { return KendaraanListrik::getSOC(); }
    double getKapasitasBaterai() const override {
        return KendaraanListrik::getKapasitasBaterai();
    }
};
 
// ===== Dispenser (abstrak) -> AGREGASI ke KendaraanListrik* =====
class DispenserPengisi {
private:
    string id_;
    double dayaKw_;                       // daya per konektor (kW)
    vector<KendaraanListrik*> slot_;                  // tidak dimiliki
public:
    DispenserPengisi(string id, double dayaKw)
        : id_(move(id)), dayaKw_(dayaKw) {}
    virtual ~DispenserPengisi() {
        cout << "  [~DispenserPengisi] " << id_ << "\n";
    }
    const string& getId() const { return id_; }
    double getDayaKw() const { return dayaKw_; }
    void pasangKendaraan(KendaraanListrik* k) { if (k) slot_.push_back(k); }
    void lepasKendaraan(KendaraanListrik* k) {
        slot_.erase(remove(slot_.begin(), slot_.end(), k), slot_.end());
    }
    int jumlahTerpasang() const { return (int)slot_.size(); }
    double bebanKw() const { return dayaKw_ * slot_.size(); }
    virtual double getTarifPerKwh() const = 0;
    double salurkan(double menit) {       // dispatch dinamis ke terimaArus()
        double total = 0.0;
        for (auto* k : slot_) {
            double sebelum = k->getEnergiKwh();
            k->terimaArus(dayaKw_ * menit / 60.0);  // dispatch dinamis
            total += k->getEnergiKwh() - sebelum;
        }
        return total;
    }
};
class FastChargingDC : public DispenserPengisi {
public:
    using DispenserPengisi::DispenserPengisi;
    double getTarifPerKwh() const override { return 3000.0; }  // contoh
};
class StandardChargingAC : public DispenserPengisi {
public:
    using DispenserPengisi::DispenserPengisi;
    double getTarifPerKwh() const override { return 2500.0; }  // contoh
};
 
// ===== Komponen KOMPOSISI =====
class TransformatorDaya {
    double kapasitasKw_;
public:
    explicit TransformatorDaya(double kw) : kapasitasKw_(kw) {
        cout << "  [TransformatorDaya dibuat]\n";
    }
    ~TransformatorDaya() { cout << "  [~TransformatorDaya]\n"; }
    double getKapasitasKw() const { return kapasitasKw_; }
};
class ProteksiArusLebih {
    bool trip_ = false;
public:
    ProteksiArusLebih() { cout << "  [ProteksiArusLebih dibuat]\n"; }
    ~ProteksiArusLebih() { cout << "  [~ProteksiArusLebih]\n"; }
    bool periksa(double bebanKw, double batasKw) {
        trip_ = bebanKw > batasKw;
        return !trip_;
    }
};
 
class StasiunSPKLU {
    string nama_;
    TransformatorDaya trafo_;     // komposisi: ikut dibuat dan dihancurkan
    ProteksiArusLebih proteksi_;
    vector<DispenserPengisi*> dispenser_;   // agregasi: tidak di-delete
public:
    StasiunSPKLU(string nama, double kapasitasKw)
        : nama_(move(nama)), trafo_(kapasitasKw) {
        cout << "  [StasiunSPKLU dibuat] " << nama_ << "\n";
    }
    ~StasiunSPKLU() { cout << "  [~StasiunSPKLU] " << nama_ << "\n"; }
    void tambahDispenser(DispenserPengisi* d) { dispenser_.push_back(d); }
    void simulasi(double menit) {
        double beban = 0.0;
        for (auto* d : dispenser_) beban += d->bebanKw();
        if (!proteksi_.periksa(beban, trafo_.getKapasitasKw())) {
            cout << "  !! PROTEKSI TRIP: beban " << beban << " kW > "
                 << trafo_.getKapasitasKw() << " kW\n";
            return;
        }
        for (auto* d : dispenser_)
            cout << "  " << d->getId() << " menyalurkan "
                 << d->salurkan(menit) << " kWh\n";
    }
};
 
int main() {
    FastChargingDC dc("DC-01", 60.0);       // hidup di luar scope stasiun
    StandardChargingAC ac("AC-01", 7.4);
    MobilListrik mobil("MOBIL-1", 40.0, 85.0);
    MotorListrik motor("MOTOR-1", 5.0, 60.0);
    BusListrik   bus("BUS-1", 300.0, 85.0);
    dc.pasangKendaraan(&mobil);
    dc.pasangKendaraan(&bus);
    ac.pasangKendaraan(&motor);
 
    cout << "== Polimorfisme: satu loop, satu pemanggilan ==\n";
    vector<KendaraanListrik*> semua = {&mobil, &motor, &bus};
    for (auto* k : semua) {
        double sebelum = k->getEnergiKwh();
        double soc = k->getSOC();
        k->terimaArus(1.0);               // pemanggilan sama untuk semua tipe
        cout << "  " << k->getId() << " SOC awal " << soc << "% | menerima "
             << k->getEnergiKwh() - sebelum << " dari 1 kWh\n";
    }
 
    cout << "== Komposisi: scope stasiun ==\n";
    {
        StasiunSPKLU stasiun("SPKLU-UNSOED", 200.0);
        stasiun.tambahDispenser(&dc);
        stasiun.tambahDispenser(&ac);
        stasiun.simulasi(1.0);
    }
    cout << "== Agregasi: setelah stasiun hancur ==\n";
    cout << "  " << dc.getId() << " & " << mobil.getId()
         << " masih hidup, SOC mobil "
         << mobil.getSOC() << "%\n";
    cout << "== Proteksi lebih arus ==\n";
    {
        StasiunSPKLU kecil("SPKLU-KECIL", 50.0);
        kecil.tambahDispenser(&dc);
        kecil.simulasi(1.0);
    }
    cout << "== Akhir main: objek stack dihancurkan ==\n";
    return 0;
}