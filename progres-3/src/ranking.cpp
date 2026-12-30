#include <iostream>
#include "ranking.h"
using namespace std;

int hitungBarterDiterima(const ListTransaksi &T, const string &id) {
    int banyak = 0;
    NodeTransaksi* bantu = T.first;

    if (id != ID_TERHAPUS) {
        while (bantu != nullptr) {
            if (bantu->status == STATUS_DITERIMA
                && (bantu->info.idPemohon == id || bantu->info.idTujuan == id)) {
                banyak++;
            }
            bantu = bantu->next;
        }
    }

    return banyak;
}

void susunRanking(const ArrayPengguna &A, const ListTransaksi &T, DaftarRanking &R) {
    int i;

    R.jumlah = A.jumlah;
    for (i = 0; i < A.jumlah; i++) {
        R.data[i].id = A.data[i].id;
        R.data[i].nama = A.data[i].nama;
        R.data[i].jumlahBarter = hitungBarterDiterima(T, A.data[i].id);
    }
}

void urutkanRanking(DaftarRanking &R) {
    int i, j, terbaik;
    DataRanking sementara;

    for (i = 0; i < R.jumlah - 1; i++) {
        terbaik = i;
        for (j = i + 1; j < R.jumlah; j++) {
            if (R.data[j].jumlahBarter > R.data[terbaik].jumlahBarter
                || (R.data[j].jumlahBarter == R.data[terbaik].jumlahBarter
                    && R.data[j].id < R.data[terbaik].id)) {
                terbaik = j;
            }
        }
        sementara = R.data[i];
        R.data[i] = R.data[terbaik];
        R.data[terbaik] = sementara;
    }
}

void tampilkanRanking(const DaftarRanking &R) {
    int i;

    cout << "\nRANKING PENGGUNA (BARTER DITERIMA)" << endl;
    if (R.jumlah == 0) {
        cout << "Belum ada pengguna.\n";
    }
    for (i = 0; i < R.jumlah; i++) {
        cout << i + 1 << ". " << R.data[i].nama << " (" << R.data[i].id << ") | "
             << R.data[i].jumlahBarter << " barter" << endl;
    }
}
