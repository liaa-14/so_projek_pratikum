#pragma once
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
using Vec = vector<int>;
using Mat = vector<Vec>;

inline string readLine(const string& p) {
    cout << p << ": ";
    string s;
    if (!getline(cin, s)) exit(0);
    return s;
}
// Validasi: hanya bilangan bulat dalam rentang; n = jumlah angka (0 = bebas, maks 50)
inline Vec readList(const string& p, size_t n = 0, int lo = 0, int hi = 100000) {
    while (true) {
        stringstream ss(readLine(p));
        Vec v; int x; bool ok = true;
        while (ss >> x) { v.push_back(x); if (x < lo || x > hi) ok = false; }
        if (ok && ss.eof() && !v.empty() && v.size() <= 50 && (!n || v.size() == n)) return v;
        cout << "Input tidak valid (rentang " << lo << "-" << hi << (n ? ", jumlah " + to_string(n) : "") << ")\n";
    }
}
inline int readInt(const string& p, int lo, int hi) { return readList(p, 1, lo, hi)[0]; }
inline bool pakaiDemo() { return readInt("Data demo? (1=ya, 0=input sendiri)", 0, 1); }
inline void show(const Vec& v) { for (int x : v) cout << x << ' '; }
