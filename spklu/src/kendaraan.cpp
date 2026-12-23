#include "kendaraan.h"
#include <algorithm>
#include <stdexcept>

KendaraanListrik::KendaraanListrik(string id, double kapasitasKwh, double socAwal)
    : id_(move(id)), kapasitasKwh_(kapasitasKwh), energiKwh_(0.0) {
    if (!(kapasitasKwh_ > 0)) throw invalid_argument("kapasitas harus > 0");
    if (!(socAwal >= 0.0 && socAwal <= 100.0)) throw invalid_argument("SOC awal harus 0-100");
    energiKwh_ = kapasitasKwh_ * socAwal / 100.0;
}

KendaraanListrik::~KendaraanListrik() {
    cout << "  [~KendaraanListrik] " << id_ << "\n";
}

double KendaraanListrik::tambahEnergi(double kwh) {
    if (!(kwh > 0)) return 0.0;                 // menolak nol, negatif, dan NaN
    double diterima = min(kwh, kapasitasKwh_ - energiKwh_);
    energiKwh_ += diterima;
    return diterima;
}

void KendaraanListrik::terimaDenganTaper(double kwh, double ambangSoc) {
    double soc = getSOC();
    double faktor = (soc <= ambangSoc) ? 1.0 : (100.0 - soc) / (100.0 - ambangSoc);
    tambahEnergi(kwh * faktor);
}

// pure virtual boleh punya badan -> logika bersama tidak diduplikasi
double KendaraanListrik::getSOC() const { return 100.0 * energiKwh_ / kapasitasKwh_; }
double KendaraanListrik::getKapasitasBaterai() const { return kapasitasKwh_; }
