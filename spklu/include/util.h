// util.h - fungsi bantu bersama (format rupiah dan angka)
#pragma once
#include <iostream>
#include <string>
using namespace std;

inline constexpr double EPS = 1e-9;

string rp(double v);               // 12345 -> "Rp12.345"
string angka(double v, int desimal);
