#include "dispenser.h"
#include <algorithm>

DispenserPengisi::DispenserPengisi(string id, double dayaKw)
    : id_(move(id)), dayaKw_(dayaKw) {}

DispenserPengisi::~DispenserPengisi() {
    cout << "  [~DispenserPengisi] " << id_ << "\n";
}

bool DispenserPengisi::pasangKendaraan(KendaraanListrik* k) {
    if (!k || adaKendaraan(k)) return false;
    slot_.push_back(k);
    return true;
}

void DispenserPengisi::lepasKendaraan(KendaraanListrik* k) {
    slot_.erase(remove(slot_.begin(), slot_.end(), k), slot_.end());
}

bool DispenserPengisi::adaKendaraan(const KendaraanListrik* k) const {
    return find(slot_.begin(), slot_.end(), k) != slot_.end();
}

vector<pair<KendaraanListrik*, double>> DispenserPengisi::salurkanRinci(double menit) {
    vector<pair<KendaraanListrik*, double>> hasil;
    for (auto* k : slot_) {
        double sebelum = k->getEnergiKwh();
        k->terimaArus(dayaKw_ * menit / 60.0);      // dispatch dinamis
        hasil.emplace_back(k, k->getEnergiKwh() - sebelum);
    }
    return hasil;
}

double DispenserPengisi::salurkan(double menit) {
    double total = 0.0;
    for (auto& h : salurkanRinci(menit)) total += h.second;
    return total;
}
