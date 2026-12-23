// emisi.h - modul tambahan estimasi emisi: Emisi = E x FE
// Faktor emisi (FE) adalah parameter contoh, bukan nilai resmi.
#pragma once
#include "util.h"

class SumberEnergi {
    string nama_;
    double fe_;                               // kg CO2/kWh
public:
    SumberEnergi(string nama, double fe);
    virtual ~SumberEnergi();
    const string& getNama() const { return nama_; }
    double getFaktorEmisi() const { return fe_; }
    void aturFaktorEmisi(double v);           // negatif ditolak
    virtual string deskripsi() const = 0;
};

class SumberJaringanPLN : public SumberEnergi {
public:
    explicit SumberJaringanPLN(string nama = "Jaringan PLN", double fe = 0.87)
        : SumberEnergi(move(nama), fe) {}
    string deskripsi() const override { return "Jaringan PLN (bauran batu bara dominan)"; }
};

class PanelSurya : public SumberEnergi {
public:
    explicit PanelSurya(string nama = "Panel Surya", double fe = 0.041)
        : SumberEnergi(move(nama), fe) {}
    string deskripsi() const override { return "Panel surya atap (emisi siklus hidup)"; }
};

class KalkulatorEmisi {
public:
    KalkulatorEmisi();
    ~KalkulatorEmisi();
    double hitung(double energiKwh, const SumberEnergi* s) const;
    static const char* label();
};
