#ifndef PENYIMPANAN_H
#define PENYIMPANAN_H

#include <string>
#include <fstream>
#include "pengguna.h"
#include "queue_barter.h"
#include "transaksi.h"
using namespace std;

const string NAMA_FILE_DATA = "data_skillbarter.txt";
const string NAMA_FILE_RUSAK = "data_skillbarter_rusak.txt";
const string PENANDA_AWAL = "SKILLBARTER_DATA_V1";
const string PENANDA_AKHIR = "AKHIR_DATA";

// I.S. teks berisi string sembarang.
// F.S. Mengembalikan true jika teks berupa 1-9 digit angka, dan angka berisi nilainya.
bool ubahKeAngka(const string &teks, int &angka);

// I.S. file sudah dibuka untuk dibaca.
// F.S. Satu baris dibaca dan diubah menjadi angka. Mengembalikan false jika gagal.
bool bacaAngka(ifstream &file, int &angka);

// I.S. file sudah dibuka untuk ditulis.
// F.S. Tujuh field permintaan ditulis, satu field per baris.
void tulisPermintaan(ofstream &file, const PermintaanBarter &p);

// I.S. file sudah dibuka untuk dibaca.
// F.S. Tujuh field permintaan dibaca ke p. Mengembalikan false jika data terpotong.
bool bacaPermintaan(ifstream &file, PermintaanBarter &p);

// I.S. file sudah dibuka untuk dibaca, A sudah dibuat kosong.
// F.S. Seluruh pengguna beserta skill dan minatnya dibaca ke A. Mengembalikan false jika data rusak.
bool bacaDaftarPengguna(ifstream &file, ArrayPengguna &A);

// I.S. file sudah dibuka untuk dibaca, Q sudah dibuat kosong.
// F.S. Seluruh permintaan dibaca ke Q dari front ke rear. Mengembalikan false jika data rusak.
bool bacaDaftarQueue(ifstream &file, QueueBarter &Q);

// I.S. file sudah dibuka untuk dibaca, T sudah dibuat kosong.
// F.S. Seluruh transaksi dibaca ke T. Mengembalikan false jika data rusak.
bool bacaDaftarTransaksi(ifstream &file, ListTransaksi &T);

// I.S. A, Q, dan T berisi data program.
// F.S. Seluruh data ditulis ke file. Mengembalikan false jika file gagal dibuat atau ditulis.
bool simpanData(const string &namaFile, const ArrayPengguna &A, const QueueBarter &Q,
                const ListTransaksi &T, int nomorPermintaan);

// I.S. A, Q, dan T sudah dibuat kosong.
// F.S. Jika seluruh isi file benar, A, Q, T, dan nomorPermintaan berisi data dari file.
//      Jika tidak, mengembalikan false, parameter tidak berubah, dan memori sementara dibebaskan.
bool muatData(const string &namaFile, ArrayPengguna &A, QueueBarter &Q,
              ListTransaksi &T, int &nomorPermintaan);

// I.S. namaFile sembarang.
// F.S. Mengembalikan true jika file ada dan bisa dibuka.
bool cekFileAda(const string &namaFile);

// I.S. File data rusak ada di folder program.
// F.S. File berganti nama menjadi NAMA_FILE_RUSAK (file rusak yang lama diganti).
//      Mengembalikan false jika gagal mengganti nama.
bool pindahkanFileRusak();

#endif
