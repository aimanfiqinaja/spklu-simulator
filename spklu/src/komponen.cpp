#include "komponen.h"

TransformatorDaya::TransformatorDaya(double kw) : kapasitasKw_(kw) {
    cout << "  [TransformatorDaya dibuat]\n";
}
TransformatorDaya::~TransformatorDaya() { cout << "  [~TransformatorDaya]\n"; }

ProteksiArusLebih::ProteksiArusLebih() { cout << "  [ProteksiArusLebih dibuat]\n"; }
ProteksiArusLebih::~ProteksiArusLebih() { cout << "  [~ProteksiArusLebih]\n"; }

bool ProteksiArusLebih::periksa(double bebanKw, double batasKw) {
    trip_ = bebanKw > batasKw;
    return !trip_;
}
