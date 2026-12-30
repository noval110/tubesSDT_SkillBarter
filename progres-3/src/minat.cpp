#include <iostream>
#include "minat.h"
#include "skill.h"
using namespace std;

bool cariMinat(const Pengguna &P, const string &namaSkill) {
    bool ditemukan = false;
    NodeMinat* bantu = P.firstMinat;
    string dicari = ubahKeHurufKecil(namaSkill);

    while (bantu != nullptr && !ditemukan) {
        if (ubahKeHurufKecil(bantu->namaSkill) == dicari) {
            ditemukan = true;
        }
        bantu = bantu->next;
    }

    return ditemukan;
}

bool sisipMinat(Pengguna &P, const string &namaSkill, int posisi) {
    bool berhasil = false;
    NodeMinat* baru;
    NodeMinat* bantu;
    int i = 0;

    if (!namaSkill.empty() && !cariMinat(P, namaSkill)) {
        baru = new NodeMinat;
        baru->namaSkill = namaSkill;

        if (P.firstMinat == nullptr || posisi <= 0) {
            baru->next = P.firstMinat;
            P.firstMinat = baru;
        } else {
            bantu = P.firstMinat;
            while (bantu->next != nullptr && i < posisi - 1) {
                bantu = bantu->next;
                i++;
            }
            baru->next = bantu->next;
            bantu->next = baru;
        }
        berhasil = true;
    }

    return berhasil;
}

bool tambahMinat(Pengguna &P, const string &namaSkill, string &pesan) {
    bool berhasil = false;
    int jumlah = 0;
    NodeMinat* bantu = P.firstMinat;

    if (namaSkill.empty()) {
        pesan = "Nama skill tidak boleh kosong.";
    } else if (cariMinat(P, namaSkill)) {
        pesan = "Minat \"" + namaSkill + "\" sudah ada di daftar " + P.nama + ".";
    } else if (cariSkillNama(P, namaSkill)) {
        pesan = P.nama + " sudah memiliki skill \"" + namaSkill + "\".";
    } else {
        while (bantu != nullptr) {
            jumlah++;
            bantu = bantu->next;
        }
        berhasil = sisipMinat(P, namaSkill, jumlah);
    }

    return berhasil;
}

bool hapusMinat(Pengguna &P, const string &namaSkill, string &namaTerhapus, int &posisi) {
    bool berhasil = false;
    NodeMinat* bantu = P.firstMinat;
    NodeMinat* sebelum = nullptr;
    string dicari = ubahKeHurufKecil(namaSkill);
    int i = 0;

    while (bantu != nullptr && ubahKeHurufKecil(bantu->namaSkill) != dicari) {
        sebelum = bantu;
        bantu = bantu->next;
        i++;
    }

    if (bantu != nullptr) {
        namaTerhapus = bantu->namaSkill;
        posisi = i;
        if (sebelum == nullptr) {
            P.firstMinat = bantu->next;
        } else {
            sebelum->next = bantu->next;
        }
        delete bantu;
        berhasil = true;
    }

    return berhasil;
}

void tampilkanMinat(const Pengguna &P) {
    NodeMinat* bantu = P.firstMinat;
    int nomor = 1;

    cout << "\nSkill yang ingin dipelajari " << P.nama << " (" << P.id << ")" << endl;
    if (bantu == nullptr) {
        cout << "Belum ada minat yang terdaftar.\n";
    } else {
        while (bantu != nullptr) {
            cout << nomor << ". " << bantu->namaSkill;
            if (cariSkillNama(P, bantu->namaSkill)) {
                cout << " (sudah dikuasai)";
            }
            cout << endl;
            bantu = bantu->next;
            nomor++;
        }
    }
}

void hapusSemuaMinat(Pengguna &P) {
    NodeMinat* hapus;

    while (P.firstMinat != nullptr) {
        hapus = P.firstMinat;
        P.firstMinat = P.firstMinat->next;
        delete hapus;
    }
}
