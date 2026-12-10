#pragma once
#include "common.h"
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <shared_mutex>
#include <thread>

struct Semaphore {
    int count; mutex m; condition_variable cv;
    Semaphore(int c) : count(c) {}
    void wait() { unique_lock<mutex> l(m); cv.wait(l, [&]{ return count > 0; }); count--; }
    void signal() { { lock_guard<mutex> l(m); count++; } cv.notify_one(); }
};

inline void syncMenu() {
    while (true) {
        cout << "\n[SINKRONISASI] 1.Race vs Mutex 2.Semaphore 3.Producer-Consumer 4.Readers-Writers 5.Dining Philosophers 0.Kembali\n";
        int c = readInt("Pilih", 0, 5);
        if (!c) return;
        mutex io, m;
        vector<thread> t;
        auto log = [&](const string& s) { lock_guard<mutex> l(io); cout << s << '\n'; };
        if (c == 1) {
            int n = readInt("Jumlah thread", 2, 20), k = readInt("Increment per thread", 1, 10000);
            for (bool lock : {false, true}) {
                atomic<int> counter{0};
                vector<thread> w;
                for (int i = 0; i < n; i++) w.emplace_back([&] {
                    for (int j = 0; j < k; j++) {
                        unique_lock<mutex> l(m, defer_lock);
                        if (lock) l.lock();
                        int x = counter.load();   // baca
                        this_thread::yield();     // beri kesempatan thread lain menyela
                        counter.store(x + 1);     // tulis
                    }
                });
                for (auto& x : w) x.join();
                cout << (lock ? "Dengan mutex : " : "Tanpa mutex  : ") << counter << " (harapan " << n * k << ")\n";
            }
        } else if (c == 2) {
            int n = readInt("Jumlah thread", 1, 20), r = readInt("Jumlah resource", 1, 10);
            Semaphore s(r); int aktif = 0;
            for (int i = 1; i <= n; i++) t.emplace_back([&, i] {
                s.wait();
                { lock_guard<mutex> l(io); cout << "T" << i << " wait()   -> dipakai " << ++aktif << "/" << r << '\n'; }
                this_thread::sleep_for(chrono::milliseconds(200));
                { lock_guard<mutex> l(io); cout << "T" << i << " signal() -> dipakai " << --aktif << "/" << r << '\n'; }
                s.signal();
            });
            for (auto& x : t) x.join();
        } else if (c == 3) {
            int cap = readInt("Kapasitas buffer", 1, 10), n = readInt("Jumlah item", 1, 30);
            Semaphore empty(cap), full(0); Vec buf; int total = 0;
            auto isi = [&] { string s = "[ "; for (int x : buf) s += to_string(x) + " "; return s + "]"; };
            thread p([&] { for (int i = 1; i <= n; i++) {
                empty.wait(); { lock_guard<mutex> l(m); buf.push_back(i); log("Producer +" + to_string(i) + " " + isi()); } full.signal(); } });
            thread q([&] { for (int i = 1; i <= n; i++) {
                this_thread::sleep_for(chrono::milliseconds(50));
                full.wait(); { lock_guard<mutex> l(m); int x = buf.front(); buf.erase(buf.begin()); total += x; log("Consumer -" + to_string(x) + " " + isi()); } empty.signal(); } });
            p.join(); q.join();
            cout << "Total nilai dikonsumsi: " << total << '\n';
        } else if (c == 4) {
            shared_mutex rw; int data = 0;
            for (int i = 1; i <= 6; i++) t.emplace_back([&, i] {
                if (i % 3 == 0) { unique_lock<shared_mutex> l(rw); data += 10; log("Writer " + to_string(i) + " menulis " + to_string(data) + " (eksklusif)"); }
                else { shared_lock<shared_mutex> l(rw); log("Reader " + to_string(i) + " membaca " + to_string(data)); }
            });
            for (auto& x : t) x.join();
        } else {
            mutex fork[5];
            for (int i = 0; i < 5; i++) t.emplace_back([&, i] {
                int a = min(i, (i + 1) % 5), b = max(i, (i + 1) % 5);  // urutan konsisten
                lock_guard<mutex> x(fork[a]), y(fork[b]);
                log("Filsuf " + to_string(i) + " makan (garpu " + to_string(a) + "," + to_string(b) + ")");
            });
            for (auto& x : t) x.join();
            cout << "Semua selesai tanpa deadlock.\n";
        }
    }
}
