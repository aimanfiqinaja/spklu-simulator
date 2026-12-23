#include "emisi.h"
#include <algorithm>
#include <stdexcept>

SumberEnergi::SumberEnergi(string nama, double fe) : nama_(move(nama)), fe_(fe) {
    if (fe_ < 0) throw invalid_argument("faktor emisi tidak boleh negatif");
}
SumberEnergi::~SumberEnergi() { cout << "  [~SumberEnergi] " << nama_ << "\n"; }

void SumberEnergi::aturFaktorEmisi(double v) {
    if (v < 0) throw invalid_argument("faktor emisi tidak boleh negatif");
    fe_ = v;
}

KalkulatorEmisi::KalkulatorEmisi() { cout << "  [KalkulatorEmisi dibuat]\n"; }
KalkulatorEmisi::~KalkulatorEmisi() { cout << "  [~KalkulatorEmisi]\n"; }

double KalkulatorEmisi::hitung(double energiKwh, const SumberEnergi* s) const {
    return s ? max(0.0, energiKwh) * s->getFaktorEmisi() : 0.0;     // Emisi = E x FE
}

const char* KalkulatorEmisi::label() {
    return "Faktor emisi (FE) adalah parameter contoh yang dapat diubah, bukan nilai resmi.";
}
