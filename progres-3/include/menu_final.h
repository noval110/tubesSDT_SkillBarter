#ifndef MENU_FINAL_H
#define MENU_FINAL_H

#include <string>
#include "pengguna.h"
#include "queue_barter.h"
#include "stack_riwayat.h"
#include "transaksi.h"
using namespace std;

// I.S. teks berisi string sembarang.
// F.S. Mengembalikan teks tanpa spasi/tab di awal dan akhir.
string buangSpasi(const string &teks);

// I.S. label adalah tulisan yang ditampilkan sebelum pengguna mengetik.
// F.S. Mengembalikan satu baris input tanpa spasi di awal dan akhir (kosong jika tidak ada input).
string bacaInput(const string &label);

// I.S. A berisi data pengguna.
// F.S. Meminta ID pengguna lalu mengembalikan indeksnya, atau -1 beserta pesan jika ID kosong/tidak ada.
int pilihPengguna(const ArrayPengguna &A);

// I.S. A sudah berisi pengguna dari isiDataContoh.
// F.S. Minat contoh ditambahkan supaya rekomendasi dua arah dan satu arah bisa didemokan.
void isiMinatContoh(ArrayPengguna &A);

// I.S. A berisi data pengguna, S mungkin kosong.
// F.S. (Menu 15) Minat baru ditambahkan dan dicatat di S, atau tampil pesan alasan gagal.
void menuTambahMinat(ArrayPengguna &A, StackRiwayat &S);

// I.S. A berisi data pengguna.
// F.S. (Menu 16) Minat milik pengguna yang dipilih ditampilkan.
void menuTampilkanMinat(const ArrayPengguna &A);

// I.S. A berisi data pengguna, S mungkin kosong.
// F.S. (Menu 17) Minat yang dipilih dihapus dan dicatat di S, atau tampil pesan alasan gagal.
void menuHapusMinat(ArrayPengguna &A, StackRiwayat &S);

// I.S. A berisi data pengguna, idBaru adalah ID permintaan yang dibuat dari nomorPermintaan.
// F.S. (Menu 18) Rekomendasi ditampilkan. Jika pengguna memilih hasil dua arah dan permintaannya valid,
//      permintaan masuk ke Q, dicatat di S, dan nomorPermintaan bertambah 1.
void menuRekomendasi(const ArrayPengguna &A, QueueBarter &Q, StackRiwayat &S,
                     int &nomorPermintaan, const string &idBaru);

// I.S. A berisi data pengguna, T mungkin kosong.
// F.S. (Menu 19) Semua transaksi atau transaksi milik satu pengguna ditampilkan.
void menuRiwayatTransaksi(const ArrayPengguna &A, const ListTransaksi &T);

// I.S. A berisi data pengguna, T mungkin kosong.
// F.S. (Menu 20) Ranking ditampilkan dari salinan data, urutan A tidak berubah.
void menuRanking(const ArrayPengguna &A, const ListTransaksi &T);

// I.S. A berisi data pengguna, Q dan S mungkin kosong.
// F.S. (Menu 21) Nama/kontak diganti (input kosong = nilai lama), nama di Q ikut diperbarui,
//      dan data lama dicatat di S untuk UNDO.
void menuEditPengguna(ArrayPengguna &A, QueueBarter &Q, StackRiwayat &S);

// I.S. A berisi data pengguna, Q, S, dan T mungkin kosong.
// F.S. (Menu 22) Ditolak jika pengguna masih ada di Q. Jika pengguna mengetik "ya", datanya dihapus
//      permanen, ID-nya di T menjadi "-", dan S dikosongkan.
void menuHapusPengguna(ArrayPengguna &A, const QueueBarter &Q, StackRiwayat &S, ListTransaksi &T);

// I.S. A, Q, T, dan nomorPermintaan berisi data program.
// F.S. (Menu 23 dan saat keluar) Data disimpan ke file, lalu tampil pesan berhasil atau gagal.
void menuSimpanData(const ArrayPengguna &A, const QueueBarter &Q, const ListTransaksi &T,
                    int nomorPermintaan);

// I.S. Program baru dibuka; A, Q, dan T sudah dibuat kosong.
// F.S. Mengembalikan true jika data berhasil dimuat dari file. Mengembalikan false jika file tidak ada
//      atau rusak (file rusak diganti namanya), sehingga program perlu memakai data contoh.
bool muatDataAwal(ArrayPengguna &A, QueueBarter &Q, ListTransaksi &T, int &nomorPermintaan);

#endif
