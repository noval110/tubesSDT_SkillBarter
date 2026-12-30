#include <iostream>
#include "transaksi.h"
using namespace std;

void createListTransaksi(ListTransaksi &L) {
    L.first = nullptr;
    L.jumlah = 0;
}

void tambahTransaksi(ListTransaksi &L, const PermintaanBarter &data, const string &status) {
    NodeTransaksi* baru = new NodeTransaksi;
    NodeTransaksi* bantu;

    baru->info = data;
    baru->status = status;
    baru->next = nullptr;

    if (L.first == nullptr) {
        L.first = baru;
    } else {
        bantu = L.first;
        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }
        bantu->next = baru;
    }
    L.jumlah++;
}

bool hapusTransaksi(ListTransaksi &L, const string &idPermintaan) {
    bool berhasil = false;
    NodeTransaksi* bantu = L.first;
    NodeTransaksi* sebelum = nullptr;

    while (bantu != nullptr && bantu->info.idPermintaan != idPermintaan) {
        sebelum = bantu;
        bantu = bantu->next;
    }

    if (bantu != nullptr) {
        if (sebelum == nullptr) {
            L.first = bantu->next;
        } else {
            sebelum->next = bantu->next;
        }
        delete bantu;
        L.jumlah--;
        berhasil = true;
    }

    return berhasil;
}

void tampilkanTransaksi(const ListTransaksi &L, const string &idPengguna) {
    NodeTransaksi* bantu = L.first;
    int nomor = 0;

    cout << "\nRIWAYAT TRANSAKSI (LINKED LIST)" << endl;
    while (bantu != nullptr) {
        if (idPengguna.empty() || bantu->info.idPemohon == idPengguna || bantu->info.idTujuan == idPengguna) {
            nomor++;
            cout << nomor << ". " << bantu->info.idPermintaan << " | "
                 << bantu->info.namaPemohon << " (" << bantu->info.idPemohon << ") -> "
                 << bantu->info.namaTujuan << " (" << bantu->info.idTujuan << ")"
                 << " | Menawarkan: " << bantu->info.skillDitawarkan
                 << " | Meminta: " << bantu->info.skillDiminta
                 << " | " << bantu->status << endl;
        }
        bantu = bantu->next;
    }
    if (nomor == 0) {
        cout << "Belum ada transaksi.\n";
    }
}

void lepasIdTransaksi(ListTransaksi &L, const string &idPengguna) {
    NodeTransaksi* bantu = L.first;

    while (bantu != nullptr) {
        if (bantu->info.idPemohon == idPengguna) {
            bantu->info.idPemohon = ID_TERHAPUS;
        }
        if (bantu->info.idTujuan == idPengguna) {
            bantu->info.idTujuan = ID_TERHAPUS;
        }
        bantu = bantu->next;
    }
}

void hapusSemuaTransaksi(ListTransaksi &L) {
    NodeTransaksi* hapus;

    while (L.first != nullptr) {
        hapus = L.first;
        L.first = L.first->next;
        delete hapus;
    }
    L.jumlah = 0;
}
