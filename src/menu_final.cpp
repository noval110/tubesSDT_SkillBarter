#include <iostream>
#include "menu_final.h"
#include "skill.h"
#include "minat.h"
#include "proses_barter.h"
#include "rekomendasi.h"
#include "ranking.h"
#include "penyimpanan.h"
using namespace std;

string buangSpasi(const string &teks) {
    string hasil = "";
    size_t awal = teks.find_first_not_of(" \t\r");
    size_t akhir = teks.find_last_not_of(" \t\r");

    if (awal != string::npos) {
        hasil = teks.substr(awal, akhir - awal + 1);
    }

    return hasil;
}

string bacaInput(const string &label) {
    string teks = "";

    cout << label;
    getline(cin, teks);

    return buangSpasi(teks);
}

int pilihPengguna(const ArrayPengguna &A) {
    int posisi = -1;
    string id = bacaInput("Masukkan ID pengguna: ");

    if (id.empty()) {
        cout << "ID pengguna tidak boleh kosong.\n";
    } else {
        posisi = cariPenggunaSequential(A, id);
        if (posisi == -1) {
            cout << "Pengguna tidak ditemukan.\n";
        }
    }

    return posisi;
}

void isiMinatContoh(ArrayPengguna &A) {
    int posisi;
    string pesan;

    posisi = cariPenggunaSequential(A, "U001");
    if (posisi != -1) {
        tambahMinat(A.data[posisi], "Python", pesan);
        tambahMinat(A.data[posisi], "Bahasa Inggris", pesan);
    }

    posisi = cariPenggunaSequential(A, "U002");
    if (posisi != -1) {
        tambahMinat(A.data[posisi], "Desain Grafis", pesan);
    }

    posisi = cariPenggunaSequential(A, "U003");
    if (posisi != -1) {
        tambahMinat(A.data[posisi], "Gitar", pesan);
    }

    posisi = cariPenggunaSequential(A, "U004");
    if (posisi != -1) {
        tambahMinat(A.data[posisi], "Fotografi", pesan);
    }
}

void menuTambahMinat(ArrayPengguna &A, StackRiwayat &S) {
    int posisi = pilihPengguna(A);
    string namaSkill, pesan;

    if (posisi != -1) {
        namaSkill = bacaInput("Skill yang ingin dipelajari: ");
        if (tambahMinat(A.data[posisi], namaSkill, pesan)) {
            pushStackUndo(S, "Minat " + namaSkill + " ditambahkan untuk " + A.data[posisi].nama,
                          "TAMBAH_MINAT", A.data[posisi].id, namaSkill, "", PermintaanBarter());
            cout << "Minat berhasil ditambahkan.\n";
        } else {
            cout << "Gagal menambahkan minat. " << pesan << endl;
        }
    }
}

void menuTampilkanMinat(const ArrayPengguna &A) {
    int posisi = pilihPengguna(A);

    if (posisi != -1) {
        tampilkanMinat(A.data[posisi]);
    }
}

void menuHapusMinat(ArrayPengguna &A, StackRiwayat &S) {
    int posisi = pilihPengguna(A);
    int posisiMinat;
    string namaSkill, namaTerhapus;

    if (posisi != -1) {
        tampilkanMinat(A.data[posisi]);
        if (A.data[posisi].firstMinat != nullptr) {
            namaSkill = bacaInput("Nama minat yang akan dihapus: ");
            if (namaSkill.empty()) {
                cout << "Nama minat tidak boleh kosong.\n";
            } else if (hapusMinat(A.data[posisi], namaSkill, namaTerhapus, posisiMinat)) {
                pushStackUndo(S, "Minat " + namaTerhapus + " dihapus dari " + A.data[posisi].nama,
                              "HAPUS_MINAT", A.data[posisi].id, namaTerhapus, to_string(posisiMinat),
                              PermintaanBarter());
                cout << "Minat " << namaTerhapus << " berhasil dihapus.\n";
            } else {
                cout << "Minat tidak ditemukan.\n";
            }
        }
    }
}

void menuRekomendasi(const ArrayPengguna &A, QueueBarter &Q, StackRiwayat &S,
                     int &nomorPermintaan, const string &idBaru) {
    int posisi = pilihPengguna(A);
    int nomor;
    string pesan;
    DaftarRekomendasi R;
    PermintaanBarter permintaan;

    if (posisi != -1) {
        susunRekomendasi(A, posisi, R);
        tampilkanRekomendasi(R, A.data[posisi]);

        if (R.jumlahDuaArah > 0) {
            if (!ubahKeAngka(bacaInput("Nomor yang ingin diajukan (0 = batal): "), nomor)) {
                cout << "Nomor harus berupa angka. Pengajuan dibatalkan.\n";
            } else if (nomor == 0) {
                cout << "Tidak ada permintaan yang diajukan.\n";
            } else if (nomor > R.jumlahDuaArah) {
                cout << "Nomor tidak ada di daftar dua arah.\n";
            } else {
                permintaan.idPermintaan = idBaru;
                permintaan.idPemohon = A.data[posisi].id;
                permintaan.namaPemohon = A.data[posisi].nama;
                permintaan.idTujuan = R.data[nomor - 1].idPasangan;
                permintaan.namaTujuan = R.data[nomor - 1].namaPasangan;
                permintaan.skillDitawarkan = R.data[nomor - 1].skillUntukPasangan;
                permintaan.skillDiminta = R.data[nomor - 1].skillDariPasangan;

                if (validasiPermintaan(A, permintaan, pesan)) {
                    enqueue(Q, permintaan);
                    nomorPermintaan++;
                    pushStackUndo(S, "Permintaan " + permintaan.idPermintaan + " masuk ke antrean",
                                  "AJUKAN_BARTER", "", "", "", permintaan);
                    cout << "Permintaan " << permintaan.idPermintaan << " berhasil masuk ke antrean.\n";
                } else {
                    cout << "Permintaan ditolak sistem: " << pesan << endl;
                }
            }
        }
    }
}

void menuRiwayatTransaksi(const ArrayPengguna &A, const ListTransaksi &T) {
    string id = bacaInput("Masukkan ID pengguna (kosongkan untuk semua transaksi): ");

    if (id.empty() || cariPenggunaSequential(A, id) != -1) {
        tampilkanTransaksi(T, id);
    } else {
        cout << "Pengguna tidak ditemukan.\n";
    }
}

void menuRanking(const ArrayPengguna &A, const ListTransaksi &T) {
    DaftarRanking R;

    susunRanking(A, T, R);
    urutkanRanking(R);
    tampilkanRanking(R);
}

void menuEditPengguna(ArrayPengguna &A, QueueBarter &Q, StackRiwayat &S) {
    int posisi = pilihPengguna(A);
    string id, namaLama, kontakLama, namaBaru, kontakBaru;

    if (posisi != -1) {
        id = A.data[posisi].id;
        namaLama = A.data[posisi].nama;
        kontakLama = A.data[posisi].kontak;
        cout << "Data sekarang: " << namaLama << " | Kontak: " << kontakLama << endl;
        cout << "Tekan Enter tanpa mengisi untuk mempertahankan nilai lama.\n";

        namaBaru = bacaInput("Nama baru: ");
        kontakBaru = bacaInput("Kontak baru: ");
        if (namaBaru.empty()) {
            namaBaru = namaLama;
        }
        if (kontakBaru.empty()) {
            kontakBaru = kontakLama;
        }

        if (namaBaru == namaLama && kontakBaru == kontakLama) {
            cout << "Tidak ada data yang diubah.\n";
        } else if (editPengguna(A, id, namaBaru, kontakBaru)) {
            perbaruiNamaDiQueue(Q, id, namaBaru);
            pushStackUndo(S, "Data pengguna " + id + " (" + namaLama + ") diedit",
                          "EDIT_PENGGUNA", id, namaLama, kontakLama, PermintaanBarter());
            cout << "Data pengguna berhasil diperbarui.\n";
        }
    }
}

void menuHapusPengguna(ArrayPengguna &A, const QueueBarter &Q, StackRiwayat &S, ListTransaksi &T) {
    int posisi = pilihPengguna(A);
    string id, nama;

    if (posisi != -1) {
        id = A.data[posisi].id;
        nama = A.data[posisi].nama;

        if (cekPenggunaDiQueue(Q, id)) {
            cout << "Pengguna " << nama << " masih memiliki permintaan di antrean, tidak dapat dihapus.\n";
        } else {
            cout << "PERINGATAN: " << nama << " (" << id << ") akan dihapus permanen beserta skill dan minatnya.\n";
            cout << "Penghapusan tidak bisa di-UNDO dan seluruh riwayat aksi (Stack) akan dikosongkan.\n";
            if (ubahKeHurufKecil(bacaInput("Ketik \"ya\" untuk melanjutkan: ")) == "ya") {
                hapusPengguna(A, id);
                lepasIdTransaksi(T, id);
                hapusStack(S);
                cout << "Pengguna " << nama << " berhasil dihapus. Riwayat aksi dikosongkan.\n";
            } else {
                cout << "Penghapusan dibatalkan.\n";
            }
        }
    }
}

void menuSimpanData(const ArrayPengguna &A, const QueueBarter &Q, const ListTransaksi &T,
                    int nomorPermintaan) {
    if (simpanData(NAMA_FILE_DATA, A, Q, T, nomorPermintaan)) {
        cout << "Data berhasil disimpan ke " << NAMA_FILE_DATA << ".\n";
    } else {
        cout << "GAGAL menyimpan data ke " << NAMA_FILE_DATA << ". Periksa izin folder atau ruang disk.\n";
    }
}

bool muatDataAwal(ArrayPengguna &A, QueueBarter &Q, ListTransaksi &T, int &nomorPermintaan) {
    bool berhasil = false;

    if (cekFileAda(NAMA_FILE_DATA)) {
        berhasil = muatData(NAMA_FILE_DATA, A, Q, T, nomorPermintaan);
        if (berhasil) {
            cout << "\nData berhasil dimuat dari " << NAMA_FILE_DATA << "." << endl;
        } else {
            cout << "\nFile " << NAMA_FILE_DATA << " rusak atau tidak lengkap." << endl;
            if (pindahkanFileRusak()) {
                cout << "File tersebut diganti namanya menjadi " << NAMA_FILE_RUSAK << "." << endl;
            } else {
                cout << "File gagal diganti namanya dan akan tertimpa saat data disimpan." << endl;
            }
        }
    }

    return berhasil;
}
