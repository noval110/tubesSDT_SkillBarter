#ifndef RANKING_H
#define RANKING_H

#include <string>
#include "pengguna.h"
#include "transaksi.h"
using namespace std;

struct DataRanking {
    string id;
    string nama;
    int jumlahBarter;
};

struct DaftarRanking {
    DataRanking data[MAX_PENGGUNA];
    int jumlah;
};

// I.S. T mungkin kosong atau berisi transaksi.
// F.S. Mengembalikan banyaknya transaksi DITERIMA yang melibatkan ID tersebut
//      (sebagai pemohon atau tujuan). ID "-" milik pengguna terhapus selalu bernilai 0.
int hitungBarterDiterima(const ListTransaksi &T, const string &id);

// I.S. A berisi data pengguna, T berisi transaksi.
// F.S. R berisi salinan ID dan nama setiap pengguna beserta jumlah barternya. A tidak berubah.
void susunRanking(const ArrayPengguna &A, const ListTransaksi &T, DaftarRanking &R);

// I.S. R sudah disusun.
// F.S. R terurut dari jumlah barter terbanyak; jika seri, terurut menaik berdasarkan ID.
void urutkanRanking(DaftarRanking &R);

// I.S. R sudah terurut.
// F.S. Ranking pengguna ditampilkan.
void tampilkanRanking(const DaftarRanking &R);

#endif
