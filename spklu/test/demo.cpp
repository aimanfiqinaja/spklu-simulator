// demo.cpp - program demonstrasi konsol: polimorfisme, komposisi, agregasi,
// sesi pengisian, pembayaran, dan proteksi arus lebih.
#include "dispenser.h"
#include "kendaraan.h"
#include "pembayaran.h"
#include "sesi.h"
#include "stasiun.h"
#include <vector>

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
    cout << "== Sesi pengisian + pembayaran ==\n";
    {
        GerbangPembayaran gerbang;
        gerbang.daftarkan("Aiman", 500000.0);
        gerbang.daftarkan("Budi", 20000.0);
        StasiunSPKLU stasiun("SPKLU-UNSOED", 200.0);
        stasiun.tambahDispenser(&dc);
        stasiun.tambahDispenser(&ac);

        SesiPengisian s1("Aiman", &mobil, &dc, &gerbang, 95.0);
        SesiPengisian s2("Budi", &motor, &ac, &gerbang, 95.0);
        SesiPengisian s3("Budi", &bus, &dc, &gerbang, 100.0);  // saldo tidak cukup
        stasiun.mulaiSesi(s1);
        stasiun.mulaiSesi(s2);
        stasiun.mulaiSesi(s3);
        dc.lepasKendaraan(&bus);              // bus tidak ditagih -> dilepas dari slot
        for (int i = 0; i < 240 && stasiun.jumlahSesiAktif() > 0; ++i) stasiun.simulasi(1.0, false);
        gerbang.cetakStruk(s1, stasiun.getNama());
        gerbang.cetakStruk(s2, stasiun.getNama());
        gerbang.cetakStruk(s3, stasiun.getNama());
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