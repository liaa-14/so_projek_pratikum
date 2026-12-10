#pragma once
#include "common.h"

inline Mat readMat(const string& name, int n, int r) {
    Mat a;
    for (int i = 0; i < n; i++) a.push_back(readList(name + " P" + to_string(i), r));
    return a;
}
// Inti Banker & detection: cari proses yang kebutuhannya <= work, ulangi sampai buntu
inline Vec solve(const Mat& alloc, const Mat& need, Vec work, vector<bool>& done) {
    Vec seq; bool maju = true;
    while (maju) {
        maju = false;
        for (size_t i = 0; i < alloc.size(); i++) {
            if (done[i]) continue;
            bool ok = true;
            for (size_t j = 0; j < work.size(); j++) ok &= need[i][j] <= work[j];
            if (!ok) continue;
            for (size_t j = 0; j < work.size(); j++) work[j] += alloc[i][j];
            done[i] = maju = true; seq.push_back(i);
            cout << "  P" << i << " selesai, work = "; show(work); cout << '\n';
        }
    }
    return seq;
}
inline void deadlockMenu() {
    while (true) {
        cout << "\n[DEADLOCK] 1.Coffman 2.Prevention 3.Banker 4.Detection+Recovery 0.Kembali\n";
        int c = readInt("Pilih", 0, 4);
        if (!c) return;
        if (c == 1) cout << "Mutual Exclusion: resource dipakai satu proses.\nHold and Wait: memegang sambil menunggu.\nNo Preemption: tidak bisa diambil paksa.\nCircular Wait: saling menunggu melingkar.\n";
        if (c == 2) {
            int a = readInt("Resource pertama yang diminta P1 (1-5)", 1, 5), b = readInt("Resource kedua (1-5)", 1, 5);
            if (a == b) { cout << "Harus berbeda.\n"; continue; }
            cout << "Tanpa aturan: P1 pegang R" << a << " tunggu R" << b << ", P2 pegang R" << b << " tunggu R" << a << " -> DEADLOCK\n";
            cout << "Dengan urutan: P1 dan P2 wajib lock R" << min(a, b) << " lalu R" << max(a, b) << ". P2 menunggu, P1 selesai, P2 jalan -> circular wait hilang.\n";
        }
        if (c < 3) continue;
        Mat al, mx; Vec av;
        if (pakaiDemo()) {
            al = {{0,1,0},{2,0,0},{3,0,2},{2,1,1},{0,0,2}};
            if (c == 3) {
                mx = {{7,5,3},{3,2,2},{9,0,2},{2,2,2},{4,3,3}};
                av = readInt("1=kasus safe, 2=kasus unsafe", 1, 2) == 1 ? Vec{3,3,2} : Vec{1,0,0};
            } else {
                al[2] = {3,0,3};
                mx = {{0,0,0},{2,0,2},{0,0,1},{1,0,0},{0,0,2}};   // matriks Request
                av = {0,0,0};
            }
        } else {
            int n = readInt("Jumlah proses", 1, 10), r = readInt("Jumlah jenis resource", 1, 5);
            al = readMat("Allocation", n, r);
            mx = readMat(c == 3 ? "Maximum" : "Request", n, r);
            av = readList("Available", r);
        }
        size_t n = al.size();
        cout << "Proses | Allocation | " << (c == 3 ? "Maximum" : "Request") << '\n';
        for (size_t i = 0; i < n; i++) { cout << "P" << i << "     | "; show(al[i]); cout << "     | "; show(mx[i]); cout << '\n'; }
        cout << "Available: "; show(av); cout << '\n';
        vector<bool> done(n, false);
        if (c == 3) {
            Mat need = mx; bool valid = true;
            for (size_t i = 0; i < n; i++) for (size_t j = 0; j < av.size(); j++) { need[i][j] -= al[i][j]; valid &= need[i][j] >= 0; }
            if (!valid) { cout << "Data salah: Allocation melebihi Maximum.\n"; continue; }
            for (size_t i = 0; i < n; i++) { cout << "Need P" << i << ": "; show(need[i]); cout << '\n'; }
            Vec s = solve(al, need, av, done);
            if (s.size() == n) { cout << "SAFE. Safe sequence: "; for (int p : s) cout << "P" << p << ' '; cout << '\n'; }
            else cout << "UNSAFE: tidak ada safe sequence.\n";
            continue;
        }
        for (size_t i = 0; i < n; i++) done[i] = al[i] == Vec(av.size(), 0);  // tidak memegang apa pun
        while (true) {
            solve(al, mx, av, done);
            Vec dl;
            for (size_t i = 0; i < n; i++) if (!done[i]) dl.push_back(i);
            if (dl.empty()) { cout << "Tidak ada deadlock.\n"; break; }
            cout << "DEADLOCK pada proses: "; show(dl); cout << '\n';
            int v = readInt("Recovery: nomor proses yang dihentikan (-1 = batal)", -1, n - 1);
            if (v < 0) break;
            if (done[v]) { cout << "Proses itu tidak deadlock.\n"; continue; }
            // resource korban + resource proses yang sudah selesai dikembalikan
            for (size_t j = 0; j < av.size(); j++) { av[j] += al[v][j]; al[v][j] = 0; mx[v][j] = 0; }
            cout << "P" << v << " dihentikan, resource dilepas.\n";
        }
    }
}
