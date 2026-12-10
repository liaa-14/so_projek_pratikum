#include "sync.h"
#include "deadlock.h"
#include "memory.h"
#include "virtualmem.h"
#include "storage.h"
#include "filesystem.h"

int main() {
    while (true) {
        cout << "\n=== KAIBA CORP - OS Resource Management Simulator ===\n"
                "1. Process Synchronization\n2. Deadlock Management\n3. Main Memory\n"
                "4. Virtual Memory\n5. Mass Storage\n6. File System\n0. Keluar\n";
        switch (readInt("Pilih", 0, 6)) {
            case 1: syncMenu(); break;
            case 2: deadlockMenu(); break;
            case 3: memoryMenu(); break;
            case 4: virtualMenu(); break;
            case 5: storageMenu(); break;
            case 6: fileMenu(); break;
            default: return 0;
        }
    }
}
