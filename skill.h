#ifndef SKILL_H
#define SKILL_H

#include <string>
#include "pengguna.h"
using namespace std;

struct NodeSkill {
    string idSkill;
    string namaSkill;
    NodeSkill* next;
};

// I.S. teks berisi string sembarang.
// F.S. Mengembalikan teks yang seluruh hurufnya menjadi huruf kecil.
string ubahKeHurufKecil(const string &teks);

// I.S. Pengguna sudah tersedia.
// F.S. Skill baru ditambahkan di akhir linked list jika ID skill belum digunakan.
bool tambahSkill(Pengguna &P, const string &idSkill, const string &namaSkill);

// I.S. Pengguna memiliki linked list skill.
// F.S. Mengembalikan true jika ID skill ditemukan.
bool cariSkill(const Pengguna &P, const string &idSkill);

// I.S. Pengguna memiliki linked list skill.
// F.S. Mengembalikan true jika ada skill dengan nama yang sama (huruf besar/kecil diabaikan).
bool cariSkillNama(const Pengguna &P, const string &namaSkill);

// I.S. Pengguna memiliki linked list skill.
// F.S. Node skill dengan ID tersebut dihapus (bisa di awal, tengah, atau akhir list).
//      namaTerhapus berisi nama skill yang dihapus. Mengembalikan false jika ID tidak ada.
bool hapusSkill(Pengguna &P, const string &idSkill, string &namaTerhapus);

// I.S. Pengguna memiliki linked list skill atau list kosong.
// F.S. Seluruh skill pengguna ditampilkan.
void tampilkanSkill(const Pengguna &P);

// I.S. Pengguna mungkin memiliki linked list skill.
// F.S. Seluruh node skill dihapus dan firstSkill menjadi nullptr.
void hapusSemuaSkill(Pengguna &P);

#endif
