#ifndef MINAT_H
#define MINAT_H

#include <string>
#include "pengguna.h"
using namespace std;

struct NodeMinat {
    string namaSkill;
    NodeMinat* next;
};

// I.S. Pengguna memiliki linked list minat atau list kosong.
// F.S. Mengembalikan true jika ada minat dengan nama yang sama (huruf besar/kecil diabaikan).
bool cariMinat(const Pengguna &P, const string &namaSkill);

// I.S. Pengguna sudah tersedia, posisi dihitung mulai dari 0.
// F.S. Node minat disisipkan pada posisi tersebut, atau di akhir list jika posisi melebihi panjang list.
//      Kepemilikan skill tidak diperiksa (dipakai oleh tambahMinat, UNDO hapus minat, dan muat file).
//      Mengembalikan false jika nama kosong atau minat sudah ada.
bool sisipMinat(Pengguna &P, const string &namaSkill, int posisi);

// I.S. Pengguna sudah tersedia.
// F.S. Minat baru ditambahkan di akhir linked list. Mengembalikan false dan pesan berisi alasannya
//      jika nama kosong, minat sudah ada, atau skill sudah dimiliki pengguna.
bool tambahMinat(Pengguna &P, const string &namaSkill, string &pesan);

// I.S. Pengguna memiliki linked list minat atau list kosong.
// F.S. Node minat dengan nama tersebut dihapus (huruf besar/kecil diabaikan). namaTerhapus dan posisi
//      berisi data node yang dihapus untuk keperluan UNDO. Mengembalikan false jika tidak ditemukan.
bool hapusMinat(Pengguna &P, const string &namaSkill, string &namaTerhapus, int &posisi);

// I.S. Pengguna memiliki linked list minat atau list kosong.
// F.S. Seluruh minat ditampilkan. Minat yang skill-nya sudah dimiliki diberi tanda "sudah dikuasai".
void tampilkanMinat(const Pengguna &P);

// I.S. Pengguna mungkin memiliki linked list minat.
// F.S. Seluruh node minat dihapus dan firstMinat menjadi nullptr.
void hapusSemuaMinat(Pengguna &P);

#endif
