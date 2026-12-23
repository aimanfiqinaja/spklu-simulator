#include "sesi.h"
#include <iomanip>
#include <sstream>

int SesiPengisian::seq_ = 0;

SesiPengisian::SesiPengisian(string pengguna, KendaraanListrik* k, DispenserPengisi* d,
                             GerbangPembayaran* g, double targetSoc)
    : pengguna_(move(pengguna)), kendaraan_(k), dispenser_(d), gerbang_(g),
      targetSoc_(targetSoc), socAwal_(k->getSOC()), socAkhir_(k->getSOC()),
      tarif_(d->getTarifPerKwh()) {
    ostringstream os;
    os << "S-" << setw(3) << setfill('0') << ++seq_;
    id_ = os.str();
}

void SesiPengisian::catat(double kwh) {
    energiKwh_ += kwh;
    biayaRp_ = energiKwh_ * tarif_;
}

void SesiPengisian::aktifkan(double estimasi, double menit) {
    status_ = "AKTIF";
    estimasiRp_ = estimasi;
    menitMulai_ = menit;
}

void SesiPengisian::tolak(const string& alasan, double menit) {
    status_ = "DITOLAK";
    alasan_ = alasan;
    menitMulai_ = menitSelesai_ = menit;
    socAkhir_ = socAwal_;
}

void SesiPengisian::akhiri(const string& status, const string& alasan, double menit) {
    status_ = status;
    alasan_ = alasan;
    menitSelesai_ = menit;
    socAkhir_ = kendaraan_->getSOC();
}

void SesiPengisian::catatPembayaran(double dibayar, double sebelum, double sesudah, double kurang) {
    dibayarRp_ = dibayar;
    saldoSebelum_ = sebelum;
    saldoSesudah_ = sesudah;
    kurangRp_ = kurang;
}
