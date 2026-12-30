#ifndef QUEUE_BARTER_H
#define QUEUE_BARTER_H

#include <string>
using namespace std;

struct PermintaanBarter {
    string idPermintaan;
    string idPemohon;
    string namaPemohon;
    string idTujuan;
    string namaTujuan;
    string skillDitawarkan;
    string skillDiminta;
};

struct NodeQueue {
    PermintaanBarter info;
    NodeQueue* next;
};

struct QueueBarter {
    NodeQueue* front;
    NodeQueue* rear;
    int jumlah;
};

// I.S. Queue belum diinisialisasi.
// F.S. Queue kosong dengan front dan rear = nullptr.
void createQueue(QueueBarter &Q);

// I.S. Q mungkin kosong atau berisi permintaan.
// F.S. Permintaan baru ditambahkan pada bagian rear.
void enqueue(QueueBarter &Q, const PermintaanBarter &data);

// I.S. Q mungkin kosong atau berisi permintaan.
// F.S. Permintaan paling depan diambil dan dihapus jika Q tidak kosong.
bool dequeue(QueueBarter &Q, PermintaanBarter &dataKeluar);

// I.S. Q mungkin kosong atau berisi permintaan.
// F.S. Permintaan dikembalikan ke posisi front (dipakai saat UNDO proses barter).
void enqueueDepan(QueueBarter &Q, const PermintaanBarter &data);

// I.S. Q mungkin kosong atau berisi permintaan.
// F.S. Permintaan dengan ID tersebut dihapus dari posisi mana pun (dipakai saat UNDO pengajuan).
//      Mengembalikan false jika ID tidak ditemukan.
bool hapusPermintaan(QueueBarter &Q, const string &idPermintaan);

// I.S. Q mungkin kosong atau berisi permintaan.
// F.S. Seluruh isi antrean ditampilkan dari front ke rear.
void tampilkanQueue(const QueueBarter &Q);

// I.S. Q mungkin berisi node.
// F.S. Seluruh node queue dihapus dan Q kembali kosong.
void hapusQueue(QueueBarter &Q);

// I.S. Q mungkin kosong atau berisi permintaan.
// F.S. Mengembalikan true jika pengguna menjadi pemohon atau tujuan pada salah satu permintaan.
bool cekPenggunaDiQueue(const QueueBarter &Q, const string &idPengguna);

// I.S. Q mungkin kosong atau berisi permintaan.
// F.S. Nama pengguna dengan ID tersebut pada seluruh permintaan di Q diganti menjadi namaBaru.
void perbaruiNamaDiQueue(QueueBarter &Q, const string &idPengguna, const string &namaBaru);

#endif
