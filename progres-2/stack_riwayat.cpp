#include <iostream>
#include "stack_riwayat.h"
using namespace std;

void createStack(StackRiwayat &S) {
    S.top = nullptr;
    S.jumlah = 0;
}

void pushStack(StackRiwayat &S, const string &aksi) {
    PermintaanBarter kosong;
    pushStackUndo(S, aksi, "CATATAN", "", "", "", kosong);
}

void pushStackUndo(StackRiwayat &S, const string &aksi, const string &jenis,
                   const string &info1, const string &info2, const string &info3,
                   const PermintaanBarter &permintaan) {
    NodeRiwayat* baru = new NodeRiwayat;
    baru->aksi = aksi;
    baru->jenis = jenis;
    baru->info1 = info1;
    baru->info2 = info2;
    baru->info3 = info3;
    baru->permintaan = permintaan;
    baru->next = S.top;
    S.top = baru;
    S.jumlah++;
}

bool popStack(StackRiwayat &S, string &aksiKeluar) {
    NodeRiwayat keluar;
    bool berhasil = popRiwayat(S, keluar);

    if (berhasil) {
        aksiKeluar = keluar.aksi;
    }

    return berhasil;
}

bool popRiwayat(StackRiwayat &S, NodeRiwayat &keluar) {
    bool berhasil = false;
    NodeRiwayat* hapus;

    if (S.top != nullptr) {
        hapus = S.top;
        keluar = *hapus;
        keluar.next = nullptr;
        S.top = S.top->next;
        delete hapus;
        S.jumlah--;
        berhasil = true;
    }

    return berhasil;
}

void tampilkanStack(const StackRiwayat &S) {
    NodeRiwayat* bantu = S.top;
    int nomor = 1;

    cout << "\n========== RIWAYAT AKSI (STACK / LIFO) ==========" << endl;
    if (bantu == nullptr) {
        cout << "Belum ada riwayat aksi.\n";
    } else {
        while (bantu != nullptr) {
            cout << nomor << ". " << bantu->aksi;
            if (bantu->jenis != "CATATAN") {
                cout << "  [dapat di-UNDO]";
            }
            if (nomor == 1) {
                cout << "  <-- TOP";
            }
            cout << endl;
            bantu = bantu->next;
            nomor++;
        }
    }
}

void hapusStack(StackRiwayat &S) {
    NodeRiwayat* hapus;

    while (S.top != nullptr) {
        hapus = S.top;
        S.top = S.top->next;
        delete hapus;
    }
    S.jumlah = 0;
}
