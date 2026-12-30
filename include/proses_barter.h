#ifndef PROSES_BARTER_H
#define PROSES_BARTER_H

#include <string>
#include "pengguna.h"
#include "queue_barter.h"
#include "stack_riwayat.h"
using namespace std;

// I.S. A berisi data pengguna, p berisi permintaan barter.
// F.S. Mengembalikan true jika kedua pengguna ada, berbeda, pemohon memiliki skill yang ditawarkan,
//      tujuan memiliki skill yang diminta, dan kedua pihak belum memiliki skill yang akan diterima.
//      Jika tidak valid, pesan berisi alasannya.
bool validasiPermintaan(const ArrayPengguna &A, const PermintaanBarter &p, string &pesan);

// I.S. p adalah permintaan hasil dequeue yang diterima.
// F.S. Jika masih valid, pemohon mendapat skill yang diminta dan tujuan mendapat skill yang ditawarkan
//      (skill baru berupa node baru di linked list). ID skill baru disimpan di idSkillPemohon dan
//      idSkillTujuan. Mengembalikan false (data tidak berubah) jika sudah tidak valid.
bool jalankanBarter(ArrayPengguna &A, const PermintaanBarter &p,
                    string &idSkillPemohon, string &idSkillTujuan, string &pesan);

// I.S. r adalah catatan hasil popRiwayat.
// F.S. Perubahan data akibat aksi pada r dibatalkan sesuai jenisnya (rollback).
//      Mengembalikan false jika data yang akan dibatalkan tidak ditemukan.
bool undoAksi(ArrayPengguna &A, QueueBarter &Q, const NodeRiwayat &r, string &pesan);

#endif
