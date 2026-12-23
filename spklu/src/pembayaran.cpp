#include "pembayaran.h"
#include <algorithm>
#include <stdexcept>

GerbangPembayaran::GerbangPembayaran() { cout << "  [GerbangPembayaran dibuat]\n"; }
GerbangPembayaran::~GerbangPembayaran() { cout << "  [~GerbangPembayaran]\n"; }

void GerbangPembayaran::daftarkan(const string& nama, double saldo) { saldo_[nama] = saldo; }

double GerbangPembayaran::saldoDari(const string& nama) const {
    auto it = saldo_.find(nama);
    return it == saldo_.end() ? 0.0 : it->second;
}

void GerbangPembayaran::isiSaldo(const string& nama, double jumlah) {
    if (!(jumlah > 0)) throw invalid_argument("jumlah isi saldo harus > 0");
    saldo_[nama] = saldoDari(nama) + jumlah;
}

bool GerbangPembayaran::verifikasi(const string& nama, double estimasiRp, string* pesan) const {
    double s = saldoDari(nama);
    bool ok = s + EPS >= estimasiRp;
    if (pesan)
        *pesan = ok ? "Saldo " + rp(s) + " cukup untuk estimasi " + rp(estimasiRp)
                    : "Saldo " + rp(s) + " kurang dari estimasi biaya " + rp(estimasiRp);
    return ok;
}

void GerbangPembayaran::proses(SesiPengisian& sesi) {
    double s = saldoDari(sesi.getPengguna());
    double bayar = min(sesi.getBiayaRp(), s);
    saldo_[sesi.getPengguna()] = s - bayar;
    sesi.catatPembayaran(bayar, s, s - bayar, sesi.getBiayaRp() - bayar);
}

void GerbangPembayaran::cetakStruk(const SesiPengisian& s, const string& namaStasiun) const {
    cout << "  ------------- STRUK " << namaStasiun << " -------------\n"
         << "  No sesi      : " << s.getId() << "\n"
         << "  Pengguna     : " << s.getPengguna() << "\n"
         << "  Kendaraan    : " << s.getKendaraan()->getId() << "\n"
         << "  Dispenser    : " << s.getDispenser()->getId() << " ("
         << s.getDispenser()->getDayaKw() << " kW)\n"
         << "  Mulai/selesai: menit " << angka(s.getMenitMulai(), 0) << " / "
         << (s.getMenitSelesai() < 0 ? string("-") : angka(s.getMenitSelesai(), 0)) << "\n"
         << "  SOC          : " << angka(s.getSocAwal(), 1) << "% -> " << angka(s.getSocAkhir(), 1) << "%\n"
         << "  Energi       : " << angka(s.getEnergiKwh(), 3) << " kWh\n"
         << "  Tarif        : " << rp(s.getTarif()) << "/kWh\n"
         << "  TOTAL        : " << rp(s.getBiayaRp()) << "\n"
         << "  Dibayar      : " << rp(s.getDibayarRp()) << "\n"
         << "  Kurang       : " << rp(s.getKurangRp()) << "\n"
         << "  Saldo        : " << rp(s.getSaldoSebelum()) << " -> " << rp(s.getSaldoSesudah()) << "\n"
         << "  Status       : " << s.getStatus()
         << (s.getAlasan().empty() ? "" : " (" + s.getAlasan() + ")") << "\n"
         << "  Catatan      : Tarif adalah parameter contoh. Data pengguna fiktif.\n";
}
