#pragma once
#include "common.h"

inline int jalankan(const string& nama, int head, const Vec& path, bool cetak) {
    int total = 0;
    if (cetak) cout << "\n== " << nama << " ==\n";
    for (int x : path) {
        if (cetak) cout << head << " -> " << x << " = " << abs(x - head) << '\n';
        total += abs(x - head); head = x;
    }
    cout << nama << " total: " << total << '\n';
    return total;
}
inline void schedule() {
    Vec req = {98,183,37,122,14,124,65,67}; int head = 53, maks = 199, naik = 1;
    if (!pakaiDemo()) {
        maks = readInt("Silinder maksimum", 1, 100000);
        head = readInt("Posisi head", 0, maks);
        req = readList("Daftar request", 0, 0, maks);
    }
    naik = readInt("Arah awal (1=naik, 0=turun)", 0, 1);
    Vec s = req, sstf, sisa = req, a, b;
    sort(s.begin(), s.end());
    for (int pos = head; !sisa.empty();) {
        auto it = min_element(sisa.begin(), sisa.end(), [&](int x, int y) { return abs(x - pos) < abs(y - pos); });
        pos = *it; sstf.push_back(pos); sisa.erase(it);
    }
    // a = request searah, b = sisanya (keduanya urut naik)
    for (int x : s) ((naik ? x >= head : x <= head) ? a : b).push_back(x);
    if (!naik) { reverse(a.begin(), a.end()); reverse(b.begin(), b.end()); }
    int ujung = naik ? maks : 0, awal = maks - ujung;
    Vec bal(b.rbegin(), b.rend());
    auto gabung = [](Vec x, const Vec& y) { x.insert(x.end(), y.begin(), y.end()); return x; };
    Vec scan = a, cscan = a, look = gabung(a, bal), clook = gabung(a, b);
    if (!b.empty()) {
        scan.push_back(ujung); scan = gabung(scan, bal);
        cscan.push_back(ujung); cscan.push_back(awal); cscan = gabung(cscan, b);
    }
    jalankan("FCFS", head, req, true);
    jalankan("SSTF", head, sstf, true);
    jalankan("SCAN", head, scan, true);
    jalankan("C-SCAN", head, cscan, true);
    jalankan("LOOK", head, look, true);
    jalankan("C-LOOK", head, clook, true);
    cout << "\nRingkasan (lompatan balik C-SCAN/C-LOOK ikut dihitung):\n";
    jalankan("FCFS", head, req, false); jalankan("SSTF", head, sstf, false);
    jalankan("SCAN", head, scan, false); jalankan("C-SCAN", head, cscan, false);
    jalankan("LOOK", head, look, false); jalankan("C-LOOK", head, clook, false);
}
inline void storageMenu() {
    while (true) {
        cout << "\n[MASS STORAGE] 1.HDD/SSD 2.Disk Scheduling 3.RAID 4.Secondary Storage 0.Kembali\n";
        int c = readInt("Pilih", 0, 4);
        if (!c) return;
        if (c == 1) cout << "HDD: platter mekanis. Track = lingkaran, Sector = bagian terkecil track, Cylinder = track sejajar.\nSSD: flash NAND, tanpa head, seek time hampir nol.\n";
        if (c == 2) schedule();
        if (c == 3) cout << "RAID 0  : D1[A1 A3] D2[A2 A4]  (striping, tanpa cadangan)\n"
                            "RAID 1  : D1[A1 A2] D2[A1 A2]  (mirroring, kapasitas 50%)\n"
                            "RAID 5  : D1[A1 B1 Cp] D2[A2 Bp C1] D3[Ap B2 C2]  (paritas tersebar, tahan 1 disk rusak)\n"
                            "RAID 10 : (D1[A1] = D2[A1]) + (D3[A2] = D4[A2])  (mirror lalu stripe)\n";
        if (c == 4) cout << "Low-level format: membentuk sektor. High-level: menulis struktur file system.\nBoot block: bootstrap pemuat kernel.\nBad block: sektor rusak, dipetakan ke spare sector.\n";
    }
}
