#include "stasiun.h"
#include <algorithm>

StasiunSPKLU::StasiunSPKLU(string nama, double kapasitasKw)
    : nama_(move(nama)), trafo_(kapasitasKw) {
    cout << "  [StasiunSPKLU dibuat] " << nama_ << "\n";
}

StasiunSPKLU::~StasiunSPKLU() { cout << "  [~StasiunSPKLU] " << nama_ << "\n"; }

SesiPengisian* StasiunSPKLU::sesiDari(KendaraanListrik* k) const {
    for (auto* s : sesi_) if (s->getKendaraan() == k) return s;
    return nullptr;
}

// Mulai sesi: validasi -> estimasi biaya = kWh dibutuhkan x tarif -> verifikasi saldo
bool StasiunSPKLU::mulaiSesi(SesiPengisian& sesi) {
    auto tolak = [&](const string& alasan) {
        sesi.tolak(alasan, menit_);
        cout << "  Sesi " << sesi.getId() << " DITOLAK | " << sesi.getKendaraan()->getId()
             << " | " << alasan << "\n";
        return false;
    };
    if (sesiDari(sesi.getKendaraan())) return tolak("kendaraan sudah punya sesi aktif");
    if (!sesi.getDispenser()->adaKendaraan(sesi.getKendaraan()))
        return tolak("kendaraan belum terpasang pada dispenser");
    double batas = min(sesi.getTargetSoc(), 100.0);
    double soc = sesi.getKendaraan()->getSOC();
    if (soc >= batas - EPS)
        return tolak("SOC sudah " + angka(soc, 1) + "% (target " + angka(sesi.getTargetSoc(), 0) + "%)");
    double butuhKwh = (batas - soc) / 100.0 * sesi.getKendaraan()->getKapasitasBaterai();
    double estimasi = butuhKwh * sesi.getTarif();
    string pesan;
    if (!sesi.getGerbang()->verifikasi(sesi.getPengguna(), estimasi, &pesan)) return tolak(pesan);
    sesi.aktifkan(estimasi, menit_);
    sesi_.push_back(&sesi);
    cout << "  Sesi " << sesi.getId() << " dimulai | " << sesi.getKendaraan()->getId() << " @ "
         << sesi.getDispenser()->getId() << " | estimasi " << rp(estimasi) << "\n";
    return true;
}

void StasiunSPKLU::hentikanSesi(SesiPengisian* s, const string& alasan, const string& status) {
    auto it = find(sesi_.begin(), sesi_.end(), s);
    if (it == sesi_.end()) return;
    sesi_.erase(it);
    s->akhiri(status, alasan, menit_);
    s->getGerbang()->proses(*s);
    cout << "  Sesi " << s->getId() << (status == "SELESAI" ? " selesai" : " dihentikan")
         << " (" << alasan << ") | " << angka(s->getEnergiKwh(), 2) << " kWh | "
         << rp(s->getBiayaRp()) << "\n";
}

void StasiunSPKLU::simulasi(double menit, bool catat) {
    menit_ += menit;
    double beban = 0.0;
    for (auto* d : dispenser_) beban += d->bebanKw();
    if (!proteksi_.periksa(beban, trafo_.getKapasitasKw())) {
        cout << "  !! PROTEKSI TRIP: beban " << beban << " kW > "
             << trafo_.getKapasitasKw() << " kW\n";
        return;
    }
    for (auto* d : dispenser_) {
        double total = 0.0;
        for (auto& h : d->salurkanRinci(menit)) {
            total += h.second;
            if (auto* s = sesiDari(h.first)) s->catat(h.second);
        }
        if (catat) cout << "  " << d->getId() << " menyalurkan " << total << " kWh\n";
    }
    vector<SesiPengisian*> salinan = sesi_;               // berhenti otomatis
    for (auto* s : salinan) {
        double batas = min(s->getTargetSoc(), 100.0);
        if (s->getKendaraan()->getSOC() >= batas - EPS)
            hentikanSesi(s, s->getTargetSoc() >= 100.0 ? "baterai penuh"
                             : "target " + angka(s->getTargetSoc(), 0) + "% tercapai", "SELESAI");
        else if (s->getBiayaRp() >= s->getGerbang()->saldoDari(s->getPengguna()) - EPS)
            hentikanSesi(s, "saldo habis");
    }
}
