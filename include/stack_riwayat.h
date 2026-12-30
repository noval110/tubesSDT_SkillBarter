#ifndef STACK_RIWAYAT_H
#define STACK_RIWAYAT_H

#include <string>
#include "queue_barter.h"
using namespace std;

// Jenis aksi yang bisa di-UNDO:
//   "CATATAN"         : catatan biasa, tidak mengubah data (tidak ada yang di-rollback)
//   "TAMBAH_PENGGUNA" : info1 = ID pengguna
//   "TAMBAH_SKILL"    : info1 = ID pengguna, info2 = ID skill
//   "HAPUS_SKILL"     : info1 = ID pengguna, info2 = ID skill, info3 = nama skill
//   "AJUKAN_BARTER"   : permintaan = data permintaan yang diajukan
//   "TERIMA_BARTER"   : permintaan = data permintaan, info1 = ID skill baru pemohon,
//                       info2 = ID skill baru tujuan
//   "TOLAK_BARTER"    : permintaan = data permintaan yang ditolak/dibatalkan
struct NodeRiwayat {
    string aksi;
    string jenis;
    string info1;
    string info2;
    string info3;
    PermintaanBarter permintaan;
    NodeRiwayat* next;
};

struct StackRiwayat {
    NodeRiwayat* top;
    int jumlah;
};

// I.S. Stack belum diinisialisasi.
// F.S. Stack kosong dengan top = nullptr.
void createStack(StackRiwayat &S);

// I.S. S mungkin kosong atau berisi riwayat.
// F.S. Catatan biasa (jenis "CATATAN") ditambahkan pada posisi top.
void pushStack(StackRiwayat &S, const string &aksi);

// I.S. S mungkin kosong atau berisi riwayat.
// F.S. Catatan aksi beserta data untuk UNDO ditambahkan pada posisi top.
void pushStackUndo(StackRiwayat &S, const string &aksi, const string &jenis,
                   const string &info1, const string &info2, const string &info3,
                   const PermintaanBarter &permintaan);

// I.S. S mungkin kosong atau berisi riwayat.
// F.S. Catatan paling atas diambil dan dihapus jika S tidak kosong.
bool popStack(StackRiwayat &S, string &aksiKeluar);

// I.S. S mungkin kosong atau berisi riwayat.
// F.S. Catatan paling atas (lengkap dengan data UNDO) diambil dan dihapus jika S tidak kosong.
bool popRiwayat(StackRiwayat &S, NodeRiwayat &keluar);

// I.S. S mungkin kosong atau berisi riwayat.
// F.S. Seluruh riwayat ditampilkan dari top ke bawah.
void tampilkanStack(const StackRiwayat &S);

// I.S. S mungkin berisi node.
// F.S. Seluruh node stack dihapus dan S kembali kosong.
void hapusStack(StackRiwayat &S);

#endif
