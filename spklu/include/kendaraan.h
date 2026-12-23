// kendaraan.h - KendaraanListrik (abstrak) dan turunannya
// Konsep: abstraksi, enkapsulasi, pewarisan, polimorfisme dinamis
#pragma once
#include "util.h"

class KendaraanListrik {
private:
    string id_;
    double kapasitasKwh_;
    double energiKwh_;
protected:
    double tambahEnergi(double kwh);                       // invarian: 0 <= energi <= kapasitas
    void terimaDenganTaper(double kwh, double ambangSoc);
public:
    KendaraanListrik(string id, double kapasitasKwh, double socAwal);
    virtual ~KendaraanListrik();
    const string& getId() const { return id_; }
    double getEnergiKwh() const { return energiKwh_; }
    virtual void terimaArus(double kwh) = 0;
    virtual double getSOC() const = 0;
    virtual double getKapasitasBaterai() const = 0;
};

class MobilListrik : public KendaraanListrik {
public:
    using KendaraanListrik::KendaraanListrik;
    void terimaArus(double kwh) override { terimaDenganTaper(kwh, 80.0); }
    double getSOC() const override { return KendaraanListrik::getSOC(); }
    double getKapasitasBaterai() const override { return KendaraanListrik::getKapasitasBaterai(); }
};

class MotorListrik : public KendaraanListrik {
public:
    using KendaraanListrik::KendaraanListrik;
    void terimaArus(double kwh) override { terimaDenganTaper(kwh, 90.0); }
    double getSOC() const override { return KendaraanListrik::getSOC(); }
    double getKapasitasBaterai() const override { return KendaraanListrik::getKapasitasBaterai(); }
};

class BusListrik : public KendaraanListrik {
public:
    using KendaraanListrik::KendaraanListrik;
    void terimaArus(double kwh) override { terimaDenganTaper(kwh, 70.0); }
    double getSOC() const override { return KendaraanListrik::getSOC(); }
    double getKapasitasBaterai() const override { return KendaraanListrik::getKapasitasBaterai(); }
};
