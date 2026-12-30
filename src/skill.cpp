#include <iostream>
#include <cctype>
#include "skill.h"
using namespace std;

string ubahKeHurufKecil(const string &teks) {
    string hasil = teks;
    size_t i;

    for (i = 0; i < hasil.size(); i++) {
        hasil[i] = static_cast<char>(tolower(static_cast<unsigned char>(hasil[i])));
    }

    return hasil;
}

bool tambahSkill(Pengguna &P, const string &idSkill, const string &namaSkill) {
    bool berhasil = false;
    NodeSkill* baru;
    NodeSkill* bantu;

    if (!cariSkill(P, idSkill)) {
        baru = new NodeSkill;
        baru->idSkill = idSkill;
        baru->namaSkill = namaSkill;
        baru->next = nullptr;

        if (P.firstSkill == nullptr) {
            P.firstSkill = baru;
        } else {
            bantu = P.firstSkill;
            while (bantu->next != nullptr) {
                bantu = bantu->next;
            }
            bantu->next = baru;
        }
        berhasil = true;
    }

    return berhasil;
}

bool cariSkill(const Pengguna &P, const string &idSkill) {
    bool ditemukan = false;
    NodeSkill* bantu = P.firstSkill;

    while (bantu != nullptr && !ditemukan) {
        if (bantu->idSkill == idSkill) {
            ditemukan = true;
        }
        bantu = bantu->next;
    }

    return ditemukan;
}

bool cariSkillNama(const Pengguna &P, const string &namaSkill) {
    bool ditemukan = false;
    NodeSkill* bantu = P.firstSkill;
    string dicari = ubahKeHurufKecil(namaSkill);

    while (bantu != nullptr && !ditemukan) {
        if (ubahKeHurufKecil(bantu->namaSkill) == dicari) {
            ditemukan = true;
        }
        bantu = bantu->next;
    }

    return ditemukan;
}

bool hapusSkill(Pengguna &P, const string &idSkill, string &namaTerhapus) {
    bool berhasil = false;
    NodeSkill* bantu = P.firstSkill;
    NodeSkill* sebelum = nullptr;

    while (bantu != nullptr && bantu->idSkill != idSkill) {
        sebelum = bantu;
        bantu = bantu->next;
    }

    if (bantu != nullptr) {
        namaTerhapus = bantu->namaSkill;
        if (sebelum == nullptr) {
            // Delete first: node yang dihapus adalah node pertama.
            P.firstSkill = bantu->next;
        } else {
            // Delete middle/last: sambungkan node sebelumnya ke node sesudahnya.
            sebelum->next = bantu->next;
        }
        delete bantu;
        berhasil = true;
    }

    return berhasil;
}

void tampilkanSkill(const Pengguna &P) {
    NodeSkill* bantu = P.firstSkill;
    int nomor = 1;

    cout << "\nSkill milik " << P.nama << " (" << P.id << ")" << endl;
    if (bantu == nullptr) {
        cout << "Belum ada skill yang terdaftar.\n";
    } else {
        while (bantu != nullptr) {
            cout << nomor << ". " << bantu->idSkill << " - "
                 << bantu->namaSkill << endl;
            bantu = bantu->next;
            nomor++;
        }
    }
}

void hapusSemuaSkill(Pengguna &P) {
    NodeSkill* hapus;

    while (P.firstSkill != nullptr) {
        hapus = P.firstSkill;
        P.firstSkill = P.firstSkill->next;
        delete hapus;
    }
}
