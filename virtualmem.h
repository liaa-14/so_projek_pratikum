#pragma once
#include "common.h"

inline int replace(const Vec& ref, int f, int alg, bool cetak) {   // alg: 0=FIFO 1=Optimal 2=LRU
    Vec fr; int fault = 0, tertua = 0;
    for (int i = 0; i < (int)ref.size(); i++) {
        bool hit = find(fr.begin(), fr.end(), ref[i]) != fr.end();
        if (!hit) {
            fault++;
            if ((int)fr.size() < f) fr.push_back(ref[i]);
            else if (alg == 0) {                       // FIFO: ganti bergiliran
                fr[tertua] = ref[i];
                tertua = (tertua + 1) % f;
            } else {
                int korban = 0, terjauh = -1;
                for (int k = 0; k < f; k++) {
                    int arah = alg == 1 ? 1 : -1;      // Optimal lihat depan, LRU lihat belakang
                    int j = i + arah, jarak = 1;
                    while (j >= 0 && j < (int)ref.size() && ref[j] != fr[k]) { j += arah; jarak++; }
                    if (j < 0 || j >= (int)ref.size()) jarak = ref.size() + 1;
                    if (jarak > terjauh) { terjauh = jarak; korban = k; }
                }
                fr[korban] = ref[i];
            }
        }
        if (cetak) { cout << ref[i] << " | "; show(fr); cout << (hit ? "| hit\n" : "| FAULT\n"); }
    }
    return fault;
}
inline void virtualMenu() {
    while (true) {
        cout << "\n[VIRTUAL MEMORY] 1.Paging 2.Segmentasi 3.Page Replacement 4.Thrashing 0.Kembali\n";
        int c = readInt("Pilih", 0, 4);
        if (!c) return;
        if (c == 1) {
            int size = readInt("Ukuran page", 1, 65536);
            Vec pt = readList("Page table (frame tiap page, -1 = tidak di memori)", 0, -1);
            int la = readInt("Alamat logika", 0, 1000000), p = la / size, d = la % size;
            cout << "p=" << p << " d=" << d << '\n';
            if (p >= (int)pt.size()) cout << "TRAP: page di luar tabel.\n";
            else if (pt[p] < 0) cout << "PAGE FAULT: trap -> cari frame -> baca disk -> update tabel -> restart.\n";
            else cout << "Fisik = " << pt[p] << " x " << size << " + " << d << " = " << (long long)pt[p] * size + d << '\n';
        } else if (c == 2) {
            int base = readInt("Segment base", 0, 100000), lim = readInt("Segment limit", 1, 100000), d = readInt("Offset", 0, 100000);
            if (d < lim) cout << "Fisik = " << base + d << '\n'; else cout << "TRAP: Segmentation Fault\n";
        } else if (c == 3) {
            Vec ref = {7,0,1,2,0,3,0,4,2,3,0,3,2,1,2,0,1,7,0,1}; int f = 3;
            if (!pakaiDemo()) { ref = readList("Reference string", 0, 0); f = readInt("Jumlah frame", 1, 10); }
            cout << "Demand paging: page dimuat hanya saat diakses.\n";
            const char* nama[] = {"FIFO", "Optimal", "LRU"}; int h[3];
            for (int a = 0; a < 3; a++) { cout << "\n== " << nama[a] << " ==\n"; h[a] = replace(ref, f, a, true); }
            cout << "\nRingkasan page fault:\n";
            for (int a = 0; a < 3; a++) cout << nama[a] << ": " << h[a] << '\n';
        } else {
            Vec ref = {1,2,3,4,1,2,3,4,1,2,3,4};
            for (int f = 2; f <= 4; f++) cout << f << " frame (LRU): " << replace(ref, f, 2, false) << "/12 fault\n";
            cout << "Frame < halaman aktif -> thrashing: sibuk paging, utilisasi CPU turun.\n";
        }
    }
}
