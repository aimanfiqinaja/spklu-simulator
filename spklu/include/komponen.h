// komponen.h - komponen stasiun yang terikat KOMPOSISI
#pragma once
#include "util.h"

class TransformatorDaya {
    double kapasitasKw_;
public:
    explicit TransformatorDaya(double kw);
    ~TransformatorDaya();
    double getKapasitasKw() const { return kapasitasKw_; }
};

class ProteksiArusLebih {
    bool trip_ = false;
public:
    ProteksiArusLebih();
    ~ProteksiArusLebih();
    bool periksa(double bebanKw, double batasKw);   // true = aman
    bool isTrip() const { return trip_; }
};
