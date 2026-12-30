#include "proses_barter.h"
#include "skill.h"
#include "minat.h"
using namespace std;

bool validasiPermintaan(const ArrayPengguna &A, const PermintaanBarter &p, string &pesan) {
    bool valid = false;
    int posPemohon = cariPenggunaSequential(A, p.idPemohon);
    int posTujuan = cariPenggunaSequential(A, p.idTujuan);

    if (posPemohon == -1 || posTujuan == -1) {
        pesan = "ID pemohon atau ID tujuan tidak ditemukan.";
    } else if (p.idPemohon == p.idTujuan) {
        pesan = "Pemohon dan tujuan tidak boleh pengguna yang sama.";
    } else if (p.skillDitawarkan.empty() || p.skillDiminta.empty()) {
        pesan = "Skill yang ditawarkan dan diminta tidak boleh kosong.";
    } else if (!cariSkillNama(A.data[posPemohon], p.skillDitawarkan)) {
        pesan = A.data[posPemohon].nama + " tidak memiliki skill \"" + p.skillDitawarkan + "\".";
    } else if (!cariSkillNama(A.data[posTujuan], p.skillDiminta)) {
        pesan = A.data[posTujuan].nama + " tidak memiliki skill \"" + p.skillDiminta + "\".";
    } else if (cariSkillNama(A.data[posPemohon], p.skillDiminta)) {
        pesan = A.data[posPemohon].nama + " sudah memiliki skill \"" + p.skillDiminta + "\".";
    } else if (cariSkillNama(A.data[posTujuan], p.skillDitawarkan)) {
        pesan = A.data[posTujuan].nama + " sudah memiliki skill \"" + p.skillDitawarkan + "\".";
    } else {
        valid = true;
    }

    return valid;
}

bool jalankanBarter(ArrayPengguna &A, const PermintaanBarter &p,
                    string &idSkillPemohon, string &idSkillTujuan, string &pesan) {
    bool berhasil = false;
    int posPemohon;
    int posTujuan;
    string sementara;

    if (validasiPermintaan(A, p, pesan)) {
        posPemohon = cariPenggunaSequential(A, p.idPemohon);
        posTujuan = cariPenggunaSequential(A, p.idTujuan);
        idSkillPemohon = "B" + p.idPermintaan + "-P";
        idSkillTujuan = "B" + p.idPermintaan + "-T";

        if (tambahSkill(A.data[posPemohon], idSkillPemohon, p.skillDiminta)) {
            if (tambahSkill(A.data[posTujuan], idSkillTujuan, p.skillDitawarkan)) {
                berhasil = true;
            } else {
                // Gagal menambah skill kedua, batalkan skill pertama agar data tetap konsisten.
                hapusSkill(A.data[posPemohon], idSkillPemohon, sementara);
                pesan = "ID skill hasil barter bentrok dengan skill yang sudah ada.";
            }
        } else {
            pesan = "ID skill hasil barter bentrok dengan skill yang sudah ada.";
        }
    }

    return berhasil;
}

bool undoAksi(ArrayPengguna &A, QueueBarter &Q, const NodeRiwayat &r, string &pesan) {
    bool berhasil = false;
    int posisi;
    int posisi2;
    string sementara;

    if (r.jenis == "CATATAN") {
        pesan = "Catatan biasa dihapus. Tidak ada perubahan data yang dibatalkan.";
        berhasil = true;
    } else if (r.jenis == "TAMBAH_PENGGUNA") {
        if (hapusPengguna(A, r.info1)) {
            pesan = "Pengguna " + r.info1 + " dihapus kembali dari array.";
            berhasil = true;
        } else {
            pesan = "Pengguna " + r.info1 + " tidak ditemukan, UNDO gagal.";
        }
    } else if (r.jenis == "TAMBAH_SKILL") {
        posisi = cariPenggunaSequential(A, r.info1);
        if (posisi != -1 && hapusSkill(A.data[posisi], r.info2, sementara)) {
            pesan = "Skill " + sementara + " dihapus kembali dari " + A.data[posisi].nama + ".";
            berhasil = true;
        } else {
            pesan = "Skill yang akan dibatalkan tidak ditemukan, UNDO gagal.";
        }
    } else if (r.jenis == "HAPUS_SKILL") {
        posisi = cariPenggunaSequential(A, r.info1);
        if (posisi != -1 && tambahSkill(A.data[posisi], r.info2, r.info3)) {
            pesan = "Skill " + r.info3 + " dikembalikan ke " + A.data[posisi].nama + ".";
            berhasil = true;
        } else {
            pesan = "Skill tidak dapat dikembalikan, UNDO gagal.";
        }
    } else if (r.jenis == "AJUKAN_BARTER") {
        if (hapusPermintaan(Q, r.permintaan.idPermintaan)) {
            pesan = "Permintaan " + r.permintaan.idPermintaan + " ditarik kembali dari antrean.";
            berhasil = true;
        } else {
            pesan = "Permintaan tidak ada di antrean, UNDO gagal.";
        }
    } else if (r.jenis == "TERIMA_BARTER") {
        posisi = cariPenggunaSequential(A, r.permintaan.idPemohon);
        posisi2 = cariPenggunaSequential(A, r.permintaan.idTujuan);
        if (posisi != -1 && posisi2 != -1) {
            hapusSkill(A.data[posisi], r.info1, sementara);
            hapusSkill(A.data[posisi2], r.info2, sementara);
            enqueueDepan(Q, r.permintaan);
            pesan = "Barter " + r.permintaan.idPermintaan + " dibatalkan: skill hasil barter dihapus, "
                    "permintaan kembali ke FRONT antrean.";
            berhasil = true;
        } else {
            pesan = "Pengguna pada barter tidak ditemukan, UNDO gagal.";
        }
    } else if (r.jenis == "TOLAK_BARTER") {
        enqueueDepan(Q, r.permintaan);
        pesan = "Permintaan " + r.permintaan.idPermintaan + " dikembalikan ke FRONT antrean.";
        berhasil = true;
    } else if (r.jenis == "TAMBAH_MINAT") {
        posisi = cariPenggunaSequential(A, r.info1);
        if (posisi != -1 && hapusMinat(A.data[posisi], r.info2, sementara, posisi2)) {
            pesan = "Minat " + sementara + " dihapus kembali dari " + A.data[posisi].nama + ".";
            berhasil = true;
        } else {
            pesan = "Minat yang akan dibatalkan tidak ditemukan, UNDO gagal.";
        }
    } else if (r.jenis == "HAPUS_MINAT") {
        posisi = cariPenggunaSequential(A, r.info1);
        if (posisi != -1 && sisipMinat(A.data[posisi], r.info2, stoi(r.info3))) {
            pesan = "Minat " + r.info2 + " dikembalikan ke " + A.data[posisi].nama + ".";
            berhasil = true;
        } else {
            pesan = "Minat tidak dapat dikembalikan, UNDO gagal.";
        }
    } else if (r.jenis == "EDIT_PENGGUNA") {
        if (editPengguna(A, r.info1, r.info2, r.info3)) {
            perbaruiNamaDiQueue(Q, r.info1, r.info2);
            pesan = "Data pengguna " + r.info1 + " dikembalikan ke nama " + r.info2
                    + " dan kontak " + r.info3 + ".";
            berhasil = true;
        } else {
            pesan = "Pengguna " + r.info1 + " tidak ditemukan, UNDO gagal.";
        }
    } else {
        pesan = "Jenis aksi tidak dikenal, UNDO gagal.";
    }

    return berhasil;
}
