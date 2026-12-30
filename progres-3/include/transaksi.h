#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include <string>
#include "queue_barter.h"
using namespace std;

const string STATUS_DITERIMA = "DITERIMA";
const string STATUS_DITOLAK = "DITOLAK";
const string STATUS_DIBATALKAN = "DIBATALKAN SISTEM";
const string ID_TERHAPUS = "-";

struct NodeTransaksi {
    PermintaanBarter info;
    string status;
    NodeTransaksi* next;
};

struct ListTransaksi {
    NodeTransaksi* first;
    int jumlah;
};

// I.S. List transaksi belum diinisialisasi.
// F.S. List kosong dengan first = nullptr.
void createListTransaksi(ListTransaksi &L);

// I.S. L mungkin kosong atau berisi transaksi.
// F.S. Transaksi baru ditambahkan di akhir list.
void tambahTransaksi(ListTransaksi &L, const PermintaanBarter &data, const string &status);

// I.S. L mungkin kosong atau berisi transaksi.
// F.S. Transaksi dengan ID permintaan tersebut dihapus (dipakai saat UNDO terima/tolak barter).
//      Mengembalikan false jika ID tidak ditemukan.
bool hapusTransaksi(ListTransaksi &L, const string &idPermintaan);

// I.S. L mungkin kosong atau berisi transaksi.
// F.S. Transaksi ditampilkan dari yang paling lama. Jika idPengguna kosong, semua transaksi tampil;
//      jika tidak, hanya transaksi yang melibatkan pengguna tersebut.
void tampilkanTransaksi(const ListTransaksi &L, const string &idPengguna);

// I.S. L berisi transaksi, idPengguna adalah ID pengguna yang dihapus permanen.
// F.S. ID pengguna tersebut pada semua transaksi diganti "-", sedangkan namanya tetap.
void lepasIdTransaksi(ListTransaksi &L, const string &idPengguna);

// I.S. L mungkin berisi node.
// F.S. Seluruh node transaksi dihapus dan L kembali kosong.
void hapusSemuaTransaksi(ListTransaksi &L);

#endif
