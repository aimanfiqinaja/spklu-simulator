// main.cpp - skenario uji U1-U11 untuk kerangka kode inti C++17
// Setiap uji membangun objeknya sendiri dan log konstruktor/destruktor ditangkap
// (tidak dicetak) agar urutannya dapat diperiksa. Keluar dengan kode 1 bila ada yang gagal.
#include "dispenser.h"
#include "emisi.h"
#include "kendaraan.h"
#include "pembayaran.h"
#include "sesi.h"
#include "stasiun.h"
#include <cmath>
#include <functional>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <vector>

struct Cek { string ket; bool lulus; };
struct Uji { string id, judul, cpmk; function<string()> jalan; };

static vector<Cek> hasil;
static void cek(const string& ket, bool kondisi) { hasil.push_back({ket, kondisi}); }
static bool dekat(double a, double b, double e = 1e-4) { return fabs(a - b) <= e; }

// menjalankan f dengan cout dialihkan ke string
template <class F> static string tangkap(F f) {
    ostringstream os;
    streambuf* lama = cout.rdbuf(os.rdbuf());
    try { f(); } catch (...) { cout.rdbuf(lama); throw; }
    cout.rdbuf(lama);
    return os.str();
}
static bool urut(const string& log, const vector<string>& pola) {
    size_t pos = 0;
    for (auto& p : pola) {
        size_t j = log.find(p, pos);
        if (j == string::npos) return false;
        pos = j + p.size();
    }
    return true;
}
template <class F> static bool melempar(F f) {
    try { f(); } catch (const exception&) { return true; }
    return false;
}

struct Rakitan {
    FastChargingDC dc{"DC-01", 60.0};
    StandardChargingAC ac{"AC-01", 7.4};
    MobilListrik mobil{"MOBIL-1", 40.0, 85.0};
    MotorListrik motor{"MOTOR-1", 5.0, 60.0};
    BusListrik bus{"BUS-1", 300.0, 85.0};
};

static string u1() {
    string log = tangkap([] {
        StasiunSPKLU st("SPKLU-UNSOED", 200.0);
        cek("Kapasitas transformator = 200 kW", st.getKapasitasKw() == 200.0);
    });
    cek("Urutan log: TransformatorDaya, ProteksiArusLebih, StasiunSPKLU dibuat",
        urut(log, {"[TransformatorDaya dibuat]", "[ProteksiArusLebih dibuat]", "[StasiunSPKLU dibuat]"}));
    return "";
}
static string u2() {
    tangkap([] {
        Rakitan o; StasiunSPKLU st("S", 200.0);
        st.tambahDispenser(&o.dc); st.tambahDispenser(&o.ac);
        o.dc.pasangKendaraan(&o.mobil); o.dc.pasangKendaraan(&o.bus); o.ac.pasangKendaraan(&o.motor);
        cek("2 dispenser terdaftar pada stasiun", st.jumlahDispenser() == 2);
        cek("DC-01 menampung 2 kendaraan, AC-01 menampung 1", o.dc.jumlahTerpasang() == 2 && o.ac.jumlahTerpasang() == 1);
        cek("Pemasangan ganda ditolak (tidak ada duplikat slot)",
            o.dc.pasangKendaraan(&o.mobil) == false && o.dc.jumlahTerpasang() == 2);
        o.dc.lepasKendaraan(&o.bus);
        cek("lepasKendaraan() mengurangi slot tanpa menghancurkan objek",
            o.dc.jumlahTerpasang() == 1 && o.bus.getId() == "BUS-1");
    });
    return "";
}
static string u3() {
    tangkap([] {
        Rakitan o; vector<double> d;
        for (KendaraanListrik* k : {static_cast<KendaraanListrik*>(&o.mobil), static_cast<KendaraanListrik*>(&o.motor),
                                    static_cast<KendaraanListrik*>(&o.bus)}) {
            double s = k->getEnergiKwh(); k->terimaArus(1.0); d.push_back(k->getEnergiKwh() - s);
        }
        cek("MobilListrik (SOC 85%, ambang 80%) menerima 0,75 kWh", dekat(d[0], 0.75));
        cek("MotorListrik (SOC 60%, ambang 90%) menerima 1,00 kWh", dekat(d[1], 1.0));
        cek("BusListrik (SOC 85%, ambang 70%) menerima 0,50 kWh", dekat(d[2], 0.5));
        cek("Pemanggilan sama, hasil berbeda (dynamic binding)", d[0] != d[1] && d[1] != d[2] && d[0] != d[2]);
        cek("Kelas abstrak KendaraanListrik tidak dapat diinstansiasi", is_abstract<KendaraanListrik>::value);
    });
    return "";
}
static string u4() {
    string ringkas;
    tangkap([&] {
        Rakitan o;
        for (KendaraanListrik* k : {static_cast<KendaraanListrik*>(&o.mobil), static_cast<KendaraanListrik*>(&o.motor),
                                    static_cast<KendaraanListrik*>(&o.bus)}) k->terimaArus(1.0);
        o.dc.pasangKendaraan(&o.mobil); o.dc.pasangKendaraan(&o.bus); o.ac.pasangKendaraan(&o.motor);
        double dcKwh = o.dc.salurkan(1.0), acKwh = o.ac.salurkan(1.0);
        ringkas = "DC-01 " + angka(dcKwh, 5) + " kWh, AC-01 " + angka(acKwh, 5) + " kWh";
        cek("DC-01 menyalurkan " + angka(dcKwh, 5) + " kWh (acuan 1,15069)", dekat(dcKwh, 1.15069, 2e-5));
        cek("AC-01 menyalurkan " + angka(acKwh, 5) + " kWh (acuan 0,12333)", dekat(acKwh, 0.123333, 2e-5));
        double soc0 = o.mobil.getSOC();
        for (int m = 0; m < 10; ++m) o.dc.salurkan(1.0);
        cek("SOC mobil naik dan tetap <= 100%", o.mobil.getSOC() > soc0 && o.mobil.getSOC() <= 100.0);
    });
    return ringkas;
}
static string u5() {
    tangkap([] {
        cek("Kapasitas 0 ditolak", melempar([] { MobilListrik("X", 0, 50); }));
        cek("Kapasitas negatif ditolak", melempar([] { MobilListrik("X", -5, 50); }));
        cek("SOC awal 120% ditolak", melempar([] { MobilListrik("X", 40, 120); }));
        cek("SOC awal -1% ditolak", melempar([] { MobilListrik("X", 40, -1); }));
        MobilListrik m("M", 40, 50); double e0 = m.getEnergiKwh();
        m.terimaArus(-3.0); m.terimaArus(NAN);
        cek("Energi negatif/NaN ditolak, energi tidak berubah", m.getEnergiKwh() == e0);
        m.terimaArus(1e6);
        cek("Energi tidak pernah melebihi kapasitas", m.getEnergiKwh() <= m.getKapasitasBaterai() + EPS && m.getSOC() <= 100.0 + EPS);
    });
    return "";
}
static string u6() {
    string ringkas;
    tangkap([&] {
        Rakitan o; GerbangPembayaran g; g.daftarkan("U", 1e7);
        StasiunSPKLU st("S", 200.0); st.tambahDispenser(&o.ac); o.ac.pasangKendaraan(&o.motor);
        SesiPengisian s("U", &o.motor, &o.ac, &g, 100.0);
        st.mulaiSesi(s);
        int m = 0;
        while (st.jumlahSesiAktif() > 0 && m < 5000) { st.simulasi(1.0, false); ++m; }
        ringkas = "sesi berakhir setelah " + to_string(m) + " menit, SOC " + angka(o.motor.getSOC(), 2) + "%";
        cek("Sesi berakhir otomatis (" + to_string(m) + " menit)", s.getStatus() == "SELESAI");
        cek("SOC akhir " + angka(o.motor.getSOC(), 2) + "% mendekati penuh", o.motor.getSOC() >= 99.5);
        cek("Energi tersimpan <= kapasitas 5 kWh", o.motor.getEnergiKwh() <= 5.0 + EPS);
        double e = s.getEnergiKwh();
        for (int i = 0; i < 5; ++i) st.simulasi(1.0, false);
        cek("Setelah selesai tidak ada energi tambahan pada sesi", s.getEnergiKwh() == e);
        cek("Energi sesi = selisih energi baterai", dekat(s.getEnergiKwh(), o.motor.getEnergiKwh() - 5.0 * 0.6, 1e-9));
    });
    return ringkas;
}
static string u7() {
    tangkap([] {
        Rakitan o; StasiunSPKLU kecil("SPKLU-KECIL", 50.0); kecil.tambahDispenser(&o.dc);
        o.dc.pasangKendaraan(&o.mobil); o.dc.pasangKendaraan(&o.bus);
        double e0 = o.mobil.getEnergiKwh() + o.bus.getEnergiKwh();
        kecil.simulasi(1.0, false);
        cek("Beban 120 kW > kapasitas 50 kW sehingga proteksi trip", o.dc.bebanKw() == 120.0 && kecil.isTrip());
        cek("Tidak ada energi tersalur saat trip", o.mobil.getEnergiKwh() + o.bus.getEnergiKwh() == e0);
        StasiunSPKLU besar("SPKLU-BESAR", 200.0); besar.tambahDispenser(&o.dc);
        besar.simulasi(1.0, false);
        cek("Beban 120 kW <= 200 kW sehingga tidak trip", !besar.isTrip());
    });
    return "";
}
static string u8() {
    string log = tangkap([] { StasiunSPKLU st("SPKLU-UNSOED", 200.0); });
    cek("Urutan: ~StasiunSPKLU, ~ProteksiArusLebih, ~TransformatorDaya",
        urut(log, {"[~StasiunSPKLU]", "[~ProteksiArusLebih]", "[~TransformatorDaya]"}));
    size_t n = 0, pos = 0;
    while ((pos = log.find("[~", pos)) != string::npos) { ++n; pos += 2; }
    cek("Bagian komposisi dihancurkan bersama wadahnya (3 dari 3)", n == 3);
    return "";
}
static string u9() {
    tangkap([] {
        Rakitan o; double soc = o.mobil.getSOC();
        string log = tangkap([&] {
            StasiunSPKLU st("S", 200.0); st.tambahDispenser(&o.dc); o.dc.pasangKendaraan(&o.mobil);
        });
        cek("Tidak ada destruktor dispenser/kendaraan saat stasiun hancur",
            log.find("[~DispenserPengisi]") == string::npos && log.find("[~KendaraanListrik]") == string::npos);
        cek("DC-01 masih hidup dan dapat diakses", o.dc.getDayaKw() == 60.0);
        cek("MOBIL-1 masih hidup, SOC tetap", o.mobil.getSOC() == soc);
        cek("Dispenser masih menyimpan referensi kendaraan", o.dc.jumlahTerpasang() == 1);
        tangkap([&] {
            StasiunSPKLU s2("S2", 100.0); s2.tambahDispenser(&o.dc);
            cek("Dispenser dapat dipasang ke stasiun lain", s2.jumlahDispenser() == 1);
        });
    });
    return "";
}
static string u10() {
    string ringkas;
    string struk;
    tangkap([&] {
        Rakitan o; GerbangPembayaran g; g.daftarkan("U", 100000.0); g.daftarkan("Miskin", 5000.0);
        StasiunSPKLU st("SPKLU-UNSOED", 200.0); st.tambahDispenser(&o.dc); o.dc.pasangKendaraan(&o.mobil);
        SesiPengisian s("U", &o.mobil, &o.dc, &g, 100.0);
        cek("Saldo Rp100.000 cukup, sesi dimulai", st.mulaiSesi(s));
        int m = 0;
        while (st.jumlahSesiAktif() > 0 && m < 3000) { st.simulasi(1.0, false); ++m; }
        ostringstream os; streambuf* lama = cout.rdbuf(os.rdbuf()); g.cetakStruk(s, st.getNama()); cout.rdbuf(lama);
        struk = os.str();
        ringkas = "total " + rp(s.getBiayaRp()) + " untuk " + angka(s.getEnergiKwh(), 3) + " kWh";
        cek("Total = E x tarif = " + angka(s.getEnergiKwh(), 3) + " kWh x Rp3.000 = " + rp(s.getBiayaRp()),
            dekat(s.getBiayaRp(), s.getEnergiKwh() * 3000.0, 1e-6));
        cek("Saldo berkurang tepat sebesar total", dekat(g.saldoDari("U"), 100000.0 - s.getBiayaRp(), 1e-6));
        cek("Struk memuat kWh, tarif, dan total",
            struk.find("Energi") != string::npos && struk.find("Tarif") != string::npos && struk.find("TOTAL") != string::npos);
        o.dc.pasangKendaraan(&o.bus);
        SesiPengisian t("Miskin", &o.bus, &o.dc, &g, 100.0);
        cek("Saldo kurang ditolak (status DITOLAK)", !st.mulaiSesi(t) && t.getStatus() == "DITOLAK");
        cek("Saldo tidak berubah dan tidak ada energi tersalur",
            g.saldoDari("Miskin") == 5000.0 && t.getEnergiKwh() == 0.0 && o.bus.getSOC() == 85.0);
    });
    return ringkas;
}
static string u11() {
    tangkap([] {
        KalkulatorEmisi kal; SumberJaringanPLN pln("PLN"); PanelSurya pv("PV");
        double a = kal.hitung(10.0, &pln), b = kal.hitung(10.0, &pv);
        cek("10 kWh x 0,87 = 8,70 kg CO2 (jaringan PLN)", dekat(a, 8.7));
        cek("10 kWh x 0,041 = 0,410 kg CO2 (panel surya)", dekat(b, 0.41));
        cek("Emisi berbeda menurut sumber listrik", a > b * 10);
        cek("Label parameter contoh tersedia", string(KalkulatorEmisi::label()).find("parameter contoh") != string::npos);
        pln.aturFaktorEmisi(0.5);
        cek("FE dapat diubah (parameter)", dekat(kal.hitung(10.0, &pln), 5.0));
        cek("FE negatif ditolak", melempar([&] { pln.aturFaktorEmisi(-1.0); }));
    });
    return "";
}

int main(int argc, char** argv) {
    bool verbose = argc > 1 && string(argv[1]) == "-v";
    vector<Uji> daftar = {
        {"U1", "Perakitan stasiun (komposisi)", "01", u1},
        {"U2", "Pasang dispenser dan kendaraan (agregasi)", "01", u2},
        {"U3", "Polimorfisme dinamis", "02", u3},
        {"U4", "Pengisian simultan DC dan AC", "02", u4},
        {"U5", "Enkapsulasi dan validasi", "02", u5},
        {"U6", "Berhenti otomatis di 100%", "02", u6},
        {"U7", "Proteksi arus lebih", "01", u7},
        {"U8", "Bukti komposisi", "01", u8},
        {"U9", "Bukti agregasi", "01", u9},
        {"U10", "Transaksi dan struk", "01", u10},
        {"U11", "Emisi (modul tambahan)", "02", u11}};
    int lulus = 0, periksa = 0;
    for (auto& u : daftar) {
        hasil.clear();
        string info = u.jalan();
        int ok = 0;
        for (auto& c : hasil) ok += c.lulus;
        bool semua = ok == (int)hasil.size() && !hasil.empty();
        lulus += semua; periksa += (int)hasil.size();
        cout << u.id << "  " << u.judul << "  [CPMK-" << u.cpmk << "]  " << (semua ? "LULUS" : "GAGAL")
             << "  (" << ok << "/" << hasil.size() << ")\n";
        if (!info.empty()) cout << "      " << info << "\n";
        for (auto& c : hasil)
            if (verbose || !c.lulus) cout << "      " << (c.lulus ? "ok  " : "GAGAL ") << c.ket << "\n";
    }
    cout << "\nTOTAL " << lulus << "/" << daftar.size() << " skenario lulus, " << periksa << " pemeriksaan\n";
    return lulus == (int)daftar.size() ? 0 : 1;
}
