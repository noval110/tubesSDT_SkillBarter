#include <iostream>
#include "rekomendasi.h"
#include "skill.h"
#include "minat.h"
using namespace std;

bool cariSkillCocok(const Pengguna &pemilik, const Pengguna &peminat, string &namaSkill) {
    bool ditemukan = false;
    NodeSkill* bantu = pemilik.firstSkill;

    namaSkill = "";
    while (bantu != nullptr && !ditemukan) {
        if (cariMinat(peminat, bantu->namaSkill) && !cariSkillNama(peminat, bantu->namaSkill)) {
            namaSkill = bantu->namaSkill;
            ditemukan = true;
        }
        bantu = bantu->next;
    }

    return ditemukan;
}

void susunRekomendasi(const ArrayPengguna &A, int posisi, DaftarRekomendasi &R) {
    int putaran;
    int i;
    bool dariPasangan, untukPasangan;
    Rekomendasi calon;

    R.jumlah = 0;
    R.jumlahDuaArah = 0;

    for (putaran = 1; putaran <= 2; putaran++) {
        for (i = 0; i < A.jumlah; i++) {
            if (i != posisi) {
                dariPasangan = cariSkillCocok(A.data[i], A.data[posisi], calon.skillDariPasangan);
                untukPasangan = cariSkillCocok(A.data[posisi], A.data[i], calon.skillUntukPasangan);

                if (dariPasangan && ((putaran == 1 && untukPasangan) || (putaran == 2 && !untukPasangan))) {
                    calon.idPasangan = A.data[i].id;
                    calon.namaPasangan = A.data[i].nama;
                    calon.kontakPasangan = A.data[i].kontak;
                    R.data[R.jumlah] = calon;
                    R.jumlah++;
                }
            }
        }
        if (putaran == 1) {
            R.jumlahDuaArah = R.jumlah;
        }
    }
}

void tampilkanRekomendasi(const DaftarRekomendasi &R, const Pengguna &P) {
    int i;

    cout << "\nREKOMENDASI UNTUK " << P.nama << " (" << P.id << ")" << endl;

    cout << "Cocok dua arah (bisa langsung diajukan):" << endl;
    if (R.jumlahDuaArah == 0) {
        cout << "Tidak ada.\n";
    }
    for (i = 0; i < R.jumlahDuaArah; i++) {
        cout << i + 1 << ". " << R.data[i].namaPasangan << " (" << R.data[i].idPasangan << ")"
             << " | Anda memberi: " << R.data[i].skillUntukPasangan
             << " | Anda menerima: " << R.data[i].skillDariPasangan << endl;
    }

    cout << "Cocok satu arah (hanya informasi):" << endl;
    if (R.jumlah == R.jumlahDuaArah) {
        cout << "Tidak ada.\n";
    }
    for (i = R.jumlahDuaArah; i < R.jumlah; i++) {
        cout << "- " << R.data[i].namaPasangan << " (" << R.data[i].idPasangan << ")"
             << " memiliki " << R.data[i].skillDariPasangan
             << ", tetapi belum meminati skill Anda. Kontak: " << R.data[i].kontakPasangan << endl;
    }
}
