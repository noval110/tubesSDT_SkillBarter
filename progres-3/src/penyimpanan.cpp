#include <cstdio>
#include "penyimpanan.h"
#include "skill.h"
#include "minat.h"
using namespace std;

bool ubahKeAngka(const string &teks, int &angka) {
    bool valid = !teks.empty() && teks.size() <= 9;
    size_t i = 0;

    while (i < teks.size() && valid) {
        if (teks[i] < '0' || teks[i] > '9') {
            valid = false;
        }
        i++;
    }

    if (valid) {
        angka = stoi(teks);
    }

    return valid;
}

bool bacaAngka(ifstream &file, int &angka) {
    string baris;
    bool berhasil = false;

    if (getline(file, baris)) {
        berhasil = ubahKeAngka(baris, angka);
    }

    return berhasil;
}

void tulisPermintaan(ofstream &file, const PermintaanBarter &p) {
    file << p.idPermintaan << '\n' << p.idPemohon << '\n' << p.namaPemohon << '\n'
         << p.idTujuan << '\n' << p.namaTujuan << '\n'
         << p.skillDitawarkan << '\n' << p.skillDiminta << '\n';
}

bool bacaPermintaan(ifstream &file, PermintaanBarter &p) {
    getline(file, p.idPermintaan);
    getline(file, p.idPemohon);
    getline(file, p.namaPemohon);
    getline(file, p.idTujuan);
    getline(file, p.namaTujuan);
    getline(file, p.skillDitawarkan);
    getline(file, p.skillDiminta);

    return !file.fail();
}

bool bacaDaftarPengguna(ifstream &file, ArrayPengguna &A) {
    string id, nama, kontak, idSkill, namaSkill;
    int jumlahPengguna = 0;
    int jumlahSkill, jumlahMinat;
    int i = 0;
    int j;
    bool valid = bacaAngka(file, jumlahPengguna);

    while (i < jumlahPengguna && valid) {
        getline(file, id);
        getline(file, nama);
        getline(file, kontak);
        valid = !file.fail() && tambahPengguna(A, id, nama, kontak);

        jumlahSkill = 0;
        if (valid) {
            valid = bacaAngka(file, jumlahSkill);
        }
        j = 0;
        while (j < jumlahSkill && valid) {
            getline(file, idSkill);
            getline(file, namaSkill);
            valid = !file.fail() && tambahSkill(A.data[i], idSkill, namaSkill);
            j++;
        }

        jumlahMinat = 0;
        if (valid) {
            valid = bacaAngka(file, jumlahMinat);
        }
        j = 0;
        while (j < jumlahMinat && valid) {
            getline(file, namaSkill);
            valid = !file.fail() && sisipMinat(A.data[i], namaSkill, j);
            j++;
        }
        i++;
    }

    return valid;
}

bool bacaDaftarQueue(ifstream &file, QueueBarter &Q) {
    PermintaanBarter p;
    int jumlah = 0;
    int i = 0;
    bool valid = bacaAngka(file, jumlah);

    while (i < jumlah && valid) {
        valid = bacaPermintaan(file, p);
        if (valid) {
            enqueue(Q, p);
        }
        i++;
    }

    return valid;
}

bool bacaDaftarTransaksi(ifstream &file, ListTransaksi &T) {
    PermintaanBarter p;
    string status;
    int jumlah = 0;
    int i = 0;
    bool valid = bacaAngka(file, jumlah);

    while (i < jumlah && valid) {
        valid = bacaPermintaan(file, p);
        getline(file, status);
        if (status != STATUS_DITERIMA && status != STATUS_DITOLAK && status != STATUS_DIBATALKAN) {
            valid = false;
        }
        if (valid) {
            tambahTransaksi(T, p, status);
        }
        i++;
    }

    return valid;
}

bool simpanData(const string &namaFile, const ArrayPengguna &A, const QueueBarter &Q,
                const ListTransaksi &T, int nomorPermintaan) {
    ofstream file(namaFile.c_str());
    NodeSkill* skill;
    NodeMinat* minat;
    NodeQueue* antrean = Q.front;
    NodeTransaksi* transaksi = T.first;
    int jumlah;
    int i;

    file << PENANDA_AWAL << '\n' << nomorPermintaan << '\n' << A.jumlah << '\n';
    for (i = 0; i < A.jumlah; i++) {
        file << A.data[i].id << '\n' << A.data[i].nama << '\n' << A.data[i].kontak << '\n';

        jumlah = 0;
        skill = A.data[i].firstSkill;
        while (skill != nullptr) {
            jumlah++;
            skill = skill->next;
        }
        file << jumlah << '\n';
        skill = A.data[i].firstSkill;
        while (skill != nullptr) {
            file << skill->idSkill << '\n' << skill->namaSkill << '\n';
            skill = skill->next;
        }

        jumlah = 0;
        minat = A.data[i].firstMinat;
        while (minat != nullptr) {
            jumlah++;
            minat = minat->next;
        }
        file << jumlah << '\n';
        minat = A.data[i].firstMinat;
        while (minat != nullptr) {
            file << minat->namaSkill << '\n';
            minat = minat->next;
        }
    }

    file << Q.jumlah << '\n';
    while (antrean != nullptr) {
        tulisPermintaan(file, antrean->info);
        antrean = antrean->next;
    }

    file << T.jumlah << '\n';
    while (transaksi != nullptr) {
        tulisPermintaan(file, transaksi->info);
        file << transaksi->status << '\n';
        transaksi = transaksi->next;
    }

    file << PENANDA_AKHIR << '\n';
    file.close();

    return !file.fail();
}

bool muatData(const string &namaFile, ArrayPengguna &A, QueueBarter &Q,
              ListTransaksi &T, int &nomorPermintaan) {
    ifstream file(namaFile.c_str());
    ArrayPengguna penggunaSementara;
    QueueBarter queueSementara;
    ListTransaksi transaksiSementara;
    int nomorSementara = 0;
    int i;
    string baris;
    bool valid;

    createArrayPengguna(penggunaSementara);
    createQueue(queueSementara);
    createListTransaksi(transaksiSementara);

    getline(file, baris);
    valid = !file.fail() && baris == PENANDA_AWAL;
    valid = valid && bacaAngka(file, nomorSementara) && nomorSementara > 0;
    valid = valid && bacaDaftarPengguna(file, penggunaSementara);
    valid = valid && bacaDaftarQueue(file, queueSementara);
    valid = valid && bacaDaftarTransaksi(file, transaksiSementara);
    if (valid) {
        getline(file, baris);
        valid = !file.fail() && baris == PENANDA_AKHIR;
    }

    if (valid) {
        A = penggunaSementara;
        Q = queueSementara;
        T = transaksiSementara;
        nomorPermintaan = nomorSementara;
    } else {
        for (i = 0; i < penggunaSementara.jumlah; i++) {
            hapusSemuaSkill(penggunaSementara.data[i]);
            hapusSemuaMinat(penggunaSementara.data[i]);
        }
        hapusQueue(queueSementara);
        hapusSemuaTransaksi(transaksiSementara);
    }

    return valid;
}

bool cekFileAda(const string &namaFile) {
    ifstream file(namaFile.c_str());

    return file.is_open();
}

bool pindahkanFileRusak() {
    remove(NAMA_FILE_RUSAK.c_str());

    return rename(NAMA_FILE_DATA.c_str(), NAMA_FILE_RUSAK.c_str()) == 0;
}
