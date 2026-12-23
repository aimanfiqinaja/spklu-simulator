#include "util.h"
#include <cmath>
#include <iomanip>
#include <sstream>

string rp(double v) {
    long long n = llround(v);
    string s = to_string(n < 0 ? -n : n), o;
    int c = 0;
    for (int i = (int)s.size() - 1; i >= 0; --i) {
        o.insert(o.begin(), s[i]);
        if (++c % 3 == 0 && i > 0) o.insert(o.begin(), '.');
    }
    return string(n < 0 ? "-" : "") + "Rp" + o;
}

string angka(double v, int desimal) {
    ostringstream os;
    os << fixed << setprecision(desimal) << v;
    return os.str();
}
