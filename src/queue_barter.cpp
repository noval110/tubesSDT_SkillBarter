#include <iostream>
#include "queue_barter.h"
using namespace std;

void createQueue(QueueBarter &Q) {
    Q.front = nullptr;
    Q.rear = nullptr;
    Q.jumlah = 0;
}

void enqueue(QueueBarter &Q, const PermintaanBarter &data) {
    NodeQueue* baru = new NodeQueue;
    baru->info = data;
    baru->next = nullptr;

    if (Q.front == nullptr) {
        Q.front = baru;
        Q.rear = baru;
    } else {
        Q.rear->next = baru;
        Q.rear = baru;
    }
    Q.jumlah++;
}

bool dequeue(QueueBarter &Q, PermintaanBarter &dataKeluar) {
    bool berhasil = false;
    NodeQueue* hapus;

    if (Q.front != nullptr) {
        hapus = Q.front;
        dataKeluar = hapus->info;
        Q.front = Q.front->next;

        if (Q.front == nullptr) {
            Q.rear = nullptr;
        }

        delete hapus;
        Q.jumlah--;
        berhasil = true;
    }

    return berhasil;
}

void enqueueDepan(QueueBarter &Q, const PermintaanBarter &data) {
    NodeQueue* baru = new NodeQueue;
    baru->info = data;
    baru->next = Q.front;
    Q.front = baru;

    if (Q.rear == nullptr) {
        Q.rear = baru;
    }
    Q.jumlah++;
}

bool hapusPermintaan(QueueBarter &Q, const string &idPermintaan) {
    bool berhasil = false;
    NodeQueue* bantu = Q.front;
    NodeQueue* sebelum = nullptr;

    while (bantu != nullptr && bantu->info.idPermintaan != idPermintaan) {
        sebelum = bantu;
        bantu = bantu->next;
    }

    if (bantu != nullptr) {
        if (sebelum == nullptr) {
            Q.front = bantu->next;
        } else {
            sebelum->next = bantu->next;
        }
        if (bantu == Q.rear) {
            Q.rear = sebelum;
        }
        delete bantu;
        Q.jumlah--;
        berhasil = true;
    }

    return berhasil;
}

void tampilkanQueue(const QueueBarter &Q) {
    NodeQueue* bantu = Q.front;
    int nomor = 1;

    cout << "\nANTREAN PERMINTAAN BARTER (FIFO)" << endl;
    if (bantu == nullptr) {
        cout << "Antrean masih kosong.\n";
    } else {
        while (bantu != nullptr) {
            cout << nomor << ". " << bantu->info.idPermintaan << " | "
                 << bantu->info.namaPemohon << " -> " << bantu->info.namaTujuan
                 << " | Menawarkan: " << bantu->info.skillDitawarkan
                 << " | Meminta: " << bantu->info.skillDiminta << endl;
            bantu = bantu->next;
            nomor++;
        }
        cout << "Front = permintaan paling awal, Rear = permintaan paling akhir." << endl;
    }
}

void hapusQueue(QueueBarter &Q) {
    NodeQueue* hapus;

    while (Q.front != nullptr) {
        hapus = Q.front;
        Q.front = Q.front->next;
        delete hapus;
    }
    Q.rear = nullptr;
    Q.jumlah = 0;
}

bool cekPenggunaDiQueue(const QueueBarter &Q, const string &idPengguna) {
    bool ditemukan = false;
    NodeQueue* bantu = Q.front;

    while (bantu != nullptr && !ditemukan) {
        if (bantu->info.idPemohon == idPengguna || bantu->info.idTujuan == idPengguna) {
            ditemukan = true;
        }
        bantu = bantu->next;
    }

    return ditemukan;
}

void perbaruiNamaDiQueue(QueueBarter &Q, const string &idPengguna, const string &namaBaru) {
    NodeQueue* bantu = Q.front;

    while (bantu != nullptr) {
        if (bantu->info.idPemohon == idPengguna) {
            bantu->info.namaPemohon = namaBaru;
        }
        if (bantu->info.idTujuan == idPengguna) {
            bantu->info.namaTujuan = namaBaru;
        }
        bantu = bantu->next;
    }
}
