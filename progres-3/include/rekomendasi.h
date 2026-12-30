#ifndef REKOMENDASI_H
#define REKOMENDASI_H

#include <string>
#include "pengguna.h"
using namespace std;

struct Rekomendasi {
    string idPasangan;
    string namaPasangan;
    string kontakPasangan;
    string skillDariPasangan;
    string skillUntukPasangan;
};

struct DaftarRekomendasi {
    Rekomendasi data[MAX_PENGGUNA];
    int jumlah;
    int jumlahDuaArah;
};

// I.S. pemilik dan peminat adalah dua pengguna yang berbeda.
// F.S. Mengembalikan true jika ada skill pemilik yang diminati dan belum dimiliki oleh peminat.
//      namaSkill berisi skill pertama yang cocok, atau string kosong jika tidak ada.
bool cariSkillCocok(const Pengguna &pemilik, const Pengguna &peminat, string &namaSkill);

// I.S. A berisi data pengguna, posisi adalah indeks pengguna yang mencari pasangan.
// F.S. R berisi maksimal satu rekomendasi per pasangan, hasil dua arah disimpan lebih dulu.
void susunRekomendasi(const ArrayPengguna &A, int posisi, DaftarRekomendasi &R);

// I.S. R sudah disusun untuk pengguna P.
// F.S. Hasil dua arah ditampilkan dengan nomor, lalu hasil satu arah sebagai informasi.
void tampilkanRekomendasi(const DaftarRekomendasi &R, const Pengguna &P);

#endif
