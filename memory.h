#pragma once
#include "common.h"

inline void memoryMenu() {
    vector<string> lokasi = {"RAM", "RAM", "RAM"};
    while (true) {
        cout << "\n[MEMORI UTAMA] 1.Translasi 2.Swapping 3.Alokasi 4.Compaction 0.Kembali\n";
        int c = readInt("Pilih", 0, 4);
        if (!c) return;
        if (c == 1) {
            int base = readInt("Base", 0, 100000), lim = readInt("Limit", 1, 100000), la = readInt("Alamat logika", 0, 100000);
            if (la < lim) cout << "Valid. Fisik = " << base << " + " << la << " = " << base + la << '\n';
            else cout << "TRAP: alamat logika >= limit.\n";
        } else if (c == 2) {
            for (int i = 0; i < 3; i++) cout << "P" << i + 1 << ": " << lokasi[i] << "  ";
            cout << '\n';
            int p = readInt("Pilih proses (1-3)", 1, 3) - 1;
            bool out = lokasi[p] == "RAM";
            lokasi[p] = out ? "Backing Store" : "RAM";
            cout << (out ? "Swap-out" : "Swap-in") << " P" << p + 1 << " -> " << lokasi[p] << '\n';
        } else if (c == 3) {
            Vec blok = {100,500,200,300,600}, pr = {212,417,112,426};
            if (!pakaiDemo()) { blok = readList("Ukuran blok (pisah spasi)", 0, 1); pr = readList("Ukuran proses", 0, 1); }
            const char* nama[] = {"First Fit", "Best Fit", "Worst Fit"};
            for (int m = 0; m < 3; m++) {
                Vec sisa = blok; int gagal = 0, total = 0;
                cout << "\n== " << nama[m] << " ==\n";
                for (size_t i = 0; i < pr.size(); i++) {
                    int pilih = -1;
                    for (size_t b = 0; b < sisa.size(); b++) {
                        if (sisa[b] < pr[i]) continue;
                        if (pilih < 0 || (m == 1 && sisa[b] < sisa[pilih]) || (m == 2 && sisa[b] > sisa[pilih])) pilih = b;
                    }
                    cout << "P" << i + 1 << " (" << pr[i] << ") -> ";
                    if (pilih < 0) { cout << "GAGAL\n"; gagal = max(gagal, pr[i]); }
                    else { sisa[pilih] -= pr[i]; cout << "Blok " << pilih + 1 << ", sisa " << sisa[pilih] << '\n'; }
                }
                for (int s : sisa) total += s;
                cout << "Sisa tiap blok: "; show(sisa); cout << "(total " << total << ")\n";
                if (gagal && total >= gagal) cout << "Fragmentasi EKSTERNAL: total cukup tetapi terpecah.\n";
                cout << "Jika partisi tetap, sisa di blok terisi = fragmentasi INTERNAL.\n";
            }
        } else {
            Vec u = readList("Peta memori, positif=proses, negatif=hole (contoh: 200 -100 300 -150)", 0, -100000);
            int bebas = 0;
            cout << "Sesudah: ";
            for (int x : u) if (x < 0) bebas -= x; else cout << "[P " << x << "]";
            cout << "[HOLE " << bebas << "]\nSyarat: execution-time binding.\n";
        }
    }
}
