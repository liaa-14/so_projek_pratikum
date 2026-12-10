#pragma once
#include "common.h"
#include <ctime>
#include <map>

const int NB = 32, BS = 10;   // 32 blok, 10 byte per blok
struct File { int inode, izin, metode, index; string isi, waktu; Vec blok; };
struct Disk {
    map<string, File> files; vector<bool> used = vector<bool>(NB, false); int nextInode = 1;
    void lepas(File& f) {
        for (int b : f.blok) used[b] = false;
        if (f.index >= 0) used[f.index] = false;
        f.blok.clear(); f.index = -1;
    }
    // metode: 1=contiguous, 2=linked, 3=indexed. Gagal = file lama tetap utuh
    bool tulis(File& f, const string& isi) {
        File lama = f; lepas(f);
        int n = (isi.size() + BS - 1) / BS;
        if (f.metode == 1) {
            for (int s = 0; s + n <= NB && (int)f.blok.size() < n; s++) {
                f.blok.clear();
                for (int i = s; i < s + n && !used[i]; i++) f.blok.push_back(i);
            }
        } else {
            Vec kosong;
            for (int i = 0; i < NB; i++) if (!used[i]) kosong.push_back(i);
            int perlu = n + (f.metode == 3 && n ? 1 : 0);
            if ((int)kosong.size() >= perlu) {
                if (perlu > n) f.index = kosong[n];
                f.blok.assign(kosong.begin(), kosong.begin() + n);
            }
        }
        bool ok = (int)f.blok.size() == n;
        if (!ok) f = lama; else f.isi = isi;
        for (int b : f.blok) used[b] = true;
        if (f.index >= 0) used[f.index] = true;
        time_t t = time(nullptr); f.waktu = ctime(&t); f.waktu.pop_back();
        return ok;
    }
};
inline void freeSpace(const Disk& d) {
    Vec k;
    cout << "Bit vector (1=kosong): ";
    for (int i = 0; i < NB; i++) { cout << !d.used[i]; if (!d.used[i]) k.push_back(i); }
    cout << "\nLinked list: "; for (int x : k) cout << x << "->"; cout << "NULL\nGrouping (3 alamat/blok): ";
    for (size_t i = 0; i < k.size(); i += 4) { cout << "blok " << k[i] << " {"; for (size_t j = i + 1; j < min(i + 4, k.size()); j++) cout << ' ' << k[j]; cout << " } "; }
    cout << "\nCounting (awal,jumlah): ";
    for (size_t i = 0, j; i < k.size(); i = j) { for (j = i + 1; j < k.size() && k[j] == k[j - 1] + 1; j++); cout << '(' << k[i] << ',' << j - i << ") "; }
    cout << '\n';
}
inline void fileMenu() {
    static Disk d;
    while (true) {
        cout << "\n[FILE SYSTEM] 1.Create 2.Read 3.Write 4.Rename 5.Copy 6.Truncate 7.Delete 8.Chmod 9.List 10.Akses 11.Ruang kosong 12.Direktori 0.Kembali\n";
        int c = readInt("Pilih", 0, 12);
        if (!c) return;
        if (c == 9) {
            for (auto& [n, f] : d.files) {
                cout << n << " | inode " << f.inode << " | " << f.isi.size() << " B | izin " << (f.izin & 4 ? 'r' : '-') << (f.izin & 2 ? 'w' : '-') << (f.izin & 1 ? 'x' : '-')
                     << " | " << f.waktu << " | " << (f.metode == 1 ? "contiguous: " : f.metode == 2 ? "linked: " : "indexed: ");
                if (f.index >= 0) cout << "[index " << f.index << "] ";
                for (int b : f.blok) cout << b << (f.metode == 2 ? "->" : " ");
                cout << '\n';
            }
            if (d.files.empty()) cout << "(kosong)\n";
            continue;
        }
        if (c == 11) { freeSpace(d); continue; }
        if (c == 12) {
            cout << "Single-level : root{a,b,c}\nTwo-level    : MFD{user1{a}, user2{a}}\nTree         : /home/kaiba/{docs/a, src/b}\nAcyclic-graph: dirA/x dan dirB/x menunjuk file yang sama (link)\n";
            continue;
        }
        string n = readLine("Nama file (boleh path, mis. docs/a.txt)");
        if (n.empty()) { cout << "Nama kosong.\n"; continue; }
        bool ada = d.files.count(n);
        if (c == 1) {
            if (ada) { cout << "File sudah ada.\n"; continue; }
            int m = readInt("Alokasi 1=contiguous 2=linked 3=indexed", 1, 3);
            d.files[n] = {d.nextInode++, 6, m, -1, "", "", {}};
            d.tulis(d.files[n], "");
            cout << "Dibuat.\n"; continue;
        }
        if (!ada) { cout << "File tidak ditemukan.\n"; continue; }
        File& f = d.files[n];
        int butuh = (c == 2 || c == 5 || c == 10) ? 4 : (c == 3 || c == 6 || c == 7) ? 2 : 0;
        if ((f.izin & butuh) != butuh) { cout << "Permission denied.\n"; continue; }
        if (c == 2) cout << "Isi: " << f.isi << '\n';
        if (c == 3) cout << (d.tulis(f, readLine("Isi baru")) ? "Tersimpan.\n" : "Blok tidak cukup.\n");
        if (c == 4 || c == 5) {
            string b = readLine("Nama baru");
            if (b.empty() || d.files.count(b)) { cout << "Nama tidak valid / sudah dipakai.\n"; continue; }
            if (c == 4) { File x = f; d.files.erase(n); d.files[b] = x; }
            else {
                File x = {d.nextInode++, f.izin, f.metode, -1, "", "", {}};
                if (!d.tulis(x, f.isi)) { cout << "Blok tidak cukup.\n"; continue; }
                d.files[b] = x;
            }
            cout << "Berhasil.\n";
        }
        if (c == 6) { d.tulis(f, ""); cout << "Ukuran jadi 0.\n"; }
        if (c == 7) { d.lepas(f); d.files.erase(n); cout << "Dihapus.\n"; }
        if (c == 8) { f.izin = readInt("Izin 0-7 (r=4 w=2 x=1)", 0, 7); cout << "Izin diubah.\n"; }
        if (c == 10) {
            if (f.isi.empty()) { cout << "File kosong.\n"; continue; }
            int r = readInt("Nomor record/blok", 0, (f.isi.size() - 1) / BS);
            cout << "Data: " << f.isi.substr(r * BS, BS) << "\nPosisi byte " << r * BS << "\nSequential: " << r + 1 << " kali baca\nDirect: 1 kali baca\nIndexed: index[" << r << "] -> blok " << f.blok[r] << '\n';
        }
    }
}
