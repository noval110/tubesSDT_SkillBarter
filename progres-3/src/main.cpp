#include <iostream>
#include <string>
#include <cctype>
#include "pengguna.h"
#include "skill.h"
#include "queue_barter.h"
#include "stack_riwayat.h"
#include "proses_barter.h"
#include "minat.h"
#include "transaksi.h"
#include "menu_final.h"
using namespace std;

// I.S. nomor berisi bilangan bulat positif.
// F.S. Mengembalikan ID permintaan berformat Q001, Q002, dst.
string buatIdPermintaan(int nomor) {
    string angka = to_string(nomor);

    while (angka.size() < 3) {
        angka = "0" + angka;
    }

    return "Q" + angka;
}

// I.S. Array pengguna, queue barter, dan stack riwayat sudah dibuat kosong.
// F.S. Data simulasi pengguna, skill, antrean barter, dan riwayat sudah dimasukkan.
void isiDataContoh(ArrayPengguna &A, QueueBarter &Q, StackRiwayat &S) {
    PermintaanBarter p;
    int posisi;

    // Data pengguna disimpan pada Array of Struct.
    tambahPengguna(A, "U001", "Rani", "081200000001");
    tambahPengguna(A, "U002", "Budi", "081200000002");
    tambahPengguna(A, "U003", "Sinta", "081200000003");
    tambahPengguna(A, "U004", "Dimas", "081200000004");

    // Daftar skill setiap pengguna disimpan menggunakan Linked List.
    posisi = cariPenggunaSequential(A, "U001");
    if (posisi != -1) {
        tambahSkill(A.data[posisi], "S001", "Desain Grafis");
        tambahSkill(A.data[posisi], "S002", "Editing Video");
        tambahSkill(A.data[posisi], "S003", "Fotografi");
    }

    posisi = cariPenggunaSequential(A, "U002");
    if (posisi != -1) {
        tambahSkill(A.data[posisi], "S004", "Gitar");
    }

    posisi = cariPenggunaSequential(A, "U003");
    if (posisi != -1) {
        tambahSkill(A.data[posisi], "S005", "Bahasa Inggris");
    }

    posisi = cariPenggunaSequential(A, "U004");
    if (posisi != -1) {
        tambahSkill(A.data[posisi], "S006", "Python");
    }

    // Permintaan barter dimasukkan ke Queue secara FIFO.
    p.idPermintaan = "Q001";
    p.idPemohon = "U001";
    p.namaPemohon = "Rani";
    p.idTujuan = "U002";
    p.namaTujuan = "Budi";
    p.skillDitawarkan = "Desain Grafis";
    p.skillDiminta = "Gitar";
    enqueue(Q, p);

    p.idPermintaan = "Q002";
    p.idPemohon = "U003";
    p.namaPemohon = "Sinta";
    p.idTujuan = "U004";
    p.namaTujuan = "Dimas";
    p.skillDitawarkan = "Bahasa Inggris";
    p.skillDiminta = "Python";
    enqueue(Q, p);

    p.idPermintaan = "Q003";
    p.idPemohon = "U002";
    p.namaPemohon = "Budi";
    p.idTujuan = "U003";
    p.namaTujuan = "Sinta";
    p.skillDitawarkan = "Gitar";
    p.skillDiminta = "Bahasa Inggris";
    enqueue(Q, p);

    // Riwayat dimasukkan berurutan; aksi terakhir berada di TOP.
    pushStack(S, "Pengguna Dimas didaftarkan");
    pushStack(S, "Skill Sinta ditambahkan");
    pushStack(S, "Barter Rani-Budi selesai");
}

// I.S. Program siap menerima pilihan pengguna.
// F.S. Menu utama SkillBarter ditampilkan ke layar.
void menuUtama() {
    cout << endl;
    cout << "             APLIKASI SKILLBARTER             " << endl;
    cout << "       Aplikasi Barter Keterampilan C++       " << endl;
    cout << "\nPENGGUNA" << endl;
    cout << "1.  Tampilkan seluruh pengguna (Array)" << endl;
    cout << "2.  Tambah pengguna (Array of Struct)" << endl;
    cout << "3.  Cari pengguna - Sequential Search" << endl;
    cout << "4.  Cari pengguna - Binary Search" << endl;
    cout << "21. Edit data pengguna" << endl;
    cout << "22. Hapus pengguna permanen" << endl;
    cout << "\nSKILL DAN MINAT" << endl;
    cout << "5.  Tampilkan skill seorang pengguna (Linked List)" << endl;
    cout << "6.  Tambah skill pengguna (Linked List)" << endl;
    cout << "13. Hapus skill pengguna (Delete Linked List)" << endl;
    cout << "14. Cari pengguna berdasarkan skill" << endl;
    cout << "15. Tambah minat belajar (Linked List)" << endl;
    cout << "16. Tampilkan minat seorang pengguna" << endl;
    cout << "17. Hapus minat pengguna" << endl;
    cout << "\nBARTER" << endl;
    cout << "18. Rekomendasi pasangan barter" << endl;
    cout << "7.  Ajukan permintaan barter (Enqueue)" << endl;
    cout << "8.  Tampilkan antrean barter (Queue)" << endl;
    cout << "9.  Proses permintaan terdepan: terima/tolak (Dequeue)" << endl;
    cout << "\nRIWAYAT DAN RANKING" << endl;
    cout << "19. Riwayat transaksi barter" << endl;
    cout << "20. Ranking pengguna (Selection Sort)" << endl;
    cout << "10. Tampilkan riwayat aksi (Stack)" << endl;
    cout << "11. Catat aksi manual (Push)" << endl;
    cout << "12. UNDO aksi terakhir (Pop + Rollback)" << endl;
    cout << "\nDATA" << endl;
    cout << "23. Simpan data ke file" << endl;
    cout << "0.  Keluar" << endl;
    cout << "----------------------------------------------" << endl;
    cout << "Pilih menu: ";
}

// I.S. Program belum dijalankan.
// F.S. Program menjalankan menu SkillBarter, kemudian membebaskan seluruh memori dinamis.
int main() {
    ArrayPengguna daftarPengguna;
    QueueBarter antreanBarter;
    StackRiwayat riwayatAksi;
    ListTransaksi daftarTransaksi;

    int pilihan = -1;
    int posisi;
    string id, nama, kontak, idSkill, namaSkill;
    string idPemohon, idTujuan, skillDitawarkan, skillDiminta;
    string aksi, pesan, jawaban, idSkillP, idSkillT, namaTerhapus;
    string idPermintaanBaru;
    string skillDicari;
    char keputusan;
    int nomorPermintaan = 4;
    int posisiTujuan;
    PermintaanBarter permintaan;
    NodeRiwayat riwayatKeluar;

    createArrayPengguna(daftarPengguna);
    createQueue(antreanBarter);
    createStack(riwayatAksi);
    createListTransaksi(daftarTransaksi);
    if (!muatDataAwal(daftarPengguna, antreanBarter, daftarTransaksi, nomorPermintaan)) {
        isiDataContoh(daftarPengguna, antreanBarter, riwayatAksi);
        isiMinatContoh(daftarPengguna);
        cout << "\nData simulasi awal berhasil dimuat." << endl;
    }
    cout << "Gunakan menu untuk mencoba empat struktur data (Tahap Final)." << endl;

    while (pilihan != 0) {
        menuUtama();

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Input harus berupa angka. Silakan coba lagi.\n";
            pilihan = cin.eof() ? 0 : -1;
        } else {
            cin.ignore(10000, '\n');

            if (pilihan == 1) {
                tampilkanPengguna(daftarPengguna);
            } else if (pilihan == 2) {
                cout << "ID pengguna: ";
                getline(cin, id);
                cout << "Nama pengguna: ";
                getline(cin, nama);
                cout << "Kontak: ";
                getline(cin, kontak);

                if (tambahPengguna(daftarPengguna, id, nama, kontak)) {
                    pushStackUndo(riwayatAksi, "Pengguna " + nama + " didaftarkan", "TAMBAH_PENGGUNA", id, "", "", PermintaanBarter());
                    cout << "Pengguna berhasil ditambahkan.\n";
                } else {
                    cout << "Gagal menambahkan pengguna. Kapasitas penuh atau ID sudah digunakan.\n";
                }
            } else if (pilihan == 3) {
                cout << "Masukkan ID pengguna yang dicari: ";
                getline(cin, id);
                posisi = cariPenggunaSequential(daftarPengguna, id);
                if (posisi != -1) {
                    cout << "Pengguna ditemukan: " << daftarPengguna.data[posisi].nama
                         << " | Kontak: " << daftarPengguna.data[posisi].kontak << endl;
                } else {
                    cout << "Pengguna tidak ditemukan.\n";
                }
            } else if (pilihan == 4) {
                urutkanPengguna(daftarPengguna);
                cout << "Data telah diurutkan berdasarkan ID untuk Binary Search.\n";
                cout << "Masukkan ID pengguna yang dicari: ";
                getline(cin, id);
                posisi = cariPenggunaBinary(daftarPengguna, id);
                if (posisi != -1) {
                    cout << "Pengguna ditemukan: " << daftarPengguna.data[posisi].nama
                         << " | Kontak: " << daftarPengguna.data[posisi].kontak << endl;
                } else {
                    cout << "Pengguna tidak ditemukan.\n";
                }
            } else if (pilihan == 5) {
                cout << "Masukkan ID pengguna: ";
                getline(cin, id);
                posisi = cariPenggunaSequential(daftarPengguna, id);
                if (posisi != -1) {
                    tampilkanSkill(daftarPengguna.data[posisi]);
                } else {
                    cout << "Pengguna tidak ditemukan.\n";
                }
            } else if (pilihan == 6) {
                cout << "Masukkan ID pengguna: ";
                getline(cin, id);
                posisi = cariPenggunaSequential(daftarPengguna, id);
                if (posisi != -1) {
                    cout << "ID skill: ";
                    getline(cin, idSkill);
                    cout << "Nama skill: ";
                    getline(cin, namaSkill);
                    if (tambahSkill(daftarPengguna.data[posisi], idSkill, namaSkill)) {
                        pushStackUndo(riwayatAksi, "Skill " + namaSkill + " ditambahkan untuk " + daftarPengguna.data[posisi].nama,
                                      "TAMBAH_SKILL", id, idSkill, "", PermintaanBarter());
                        cout << "Skill berhasil ditambahkan.\n";
                    } else {
                        cout << "Gagal menambahkan skill. ID skill sudah digunakan pada pengguna tersebut.\n";
                    }
                } else {
                    cout << "Pengguna tidak ditemukan.\n";
                }
            } else if (pilihan == 7) {
                idPermintaanBaru = buatIdPermintaan(nomorPermintaan);
                cout << "ID permintaan (otomatis): " << idPermintaanBaru << endl;
                cout << "ID pengguna pemohon: ";
                getline(cin, idPemohon);
                cout << "ID pengguna tujuan: ";
                getline(cin, idTujuan);
                cout << "Skill yang ditawarkan: ";
                getline(cin, skillDitawarkan);
                cout << "Skill yang diminta: ";
                getline(cin, skillDiminta);

                posisi = cariPenggunaSequential(daftarPengguna, idPemohon);
                posisiTujuan = cariPenggunaSequential(daftarPengguna, idTujuan);

                permintaan.idPermintaan = idPermintaanBaru;
                permintaan.idPemohon = idPemohon;
                permintaan.idTujuan = idTujuan;
                permintaan.namaPemohon = (posisi != -1) ? daftarPengguna.data[posisi].nama : "";
                permintaan.namaTujuan = (posisiTujuan != -1) ? daftarPengguna.data[posisiTujuan].nama : "";
                permintaan.skillDitawarkan = skillDitawarkan;
                permintaan.skillDiminta = skillDiminta;

                if (validasiPermintaan(daftarPengguna, permintaan, pesan)) {
                    enqueue(antreanBarter, permintaan);
                    nomorPermintaan++;
                    pushStackUndo(riwayatAksi, "Permintaan " + permintaan.idPermintaan + " masuk ke antrean",
                                  "AJUKAN_BARTER", "", "", "", permintaan);
                    cout << "Permintaan " << permintaan.idPermintaan << " berhasil masuk ke antrean.\n";
                } else {
                    cout << "Permintaan ditolak sistem: " << pesan << endl;
                }
            } else if (pilihan == 8) {
                tampilkanQueue(antreanBarter);
            } else if (pilihan == 9) {
                if (dequeue(antreanBarter, permintaan)) {
                    cout << "Permintaan terdepan sedang diproses:" << endl;
                    cout << permintaan.idPermintaan << " | " << permintaan.namaPemohon
                         << " -> " << permintaan.namaTujuan << endl;
                    cout << "Menawarkan: " << permintaan.skillDitawarkan
                         << " | Meminta: " << permintaan.skillDiminta << endl;

                    keputusan = ' ';
                    while (keputusan != 'y' && keputusan != 'n') {
                        cout << "Terima permintaan ini? (y/n): ";
                        if (!getline(cin, jawaban)) {
                            keputusan = 'n';
                        } else if (!jawaban.empty()) {
                            keputusan = static_cast<char>(tolower(static_cast<unsigned char>(jawaban[0])));
                        }
                    }

                    if (keputusan == 'y') {
                        if (jalankanBarter(daftarPengguna, permintaan, idSkillP, idSkillT, pesan)) {
                            pushStackUndo(riwayatAksi, "Barter " + permintaan.namaPemohon + "-" + permintaan.namaTujuan
                                          + " (" + permintaan.idPermintaan + ") diterima",
                                          "TERIMA_BARTER", idSkillP, idSkillT, "", permintaan);
                            tambahTransaksi(daftarTransaksi, permintaan, STATUS_DITERIMA);
                            cout << "Barter BERHASIL. " << permintaan.namaPemohon << " kini memiliki skill "
                                 << permintaan.skillDiminta << ", " << permintaan.namaTujuan
                                 << " kini memiliki skill " << permintaan.skillDitawarkan << ".\n";
                        } else {
                            pushStackUndo(riwayatAksi, "Permintaan " + permintaan.idPermintaan + " dibatalkan sistem",
                                          "TOLAK_BARTER", "", "", "", permintaan);
                            tambahTransaksi(daftarTransaksi, permintaan, STATUS_DIBATALKAN);
                            cout << "Barter dibatalkan sistem: " << pesan << endl;
                        }
                    } else {
                        pushStackUndo(riwayatAksi, "Permintaan " + permintaan.idPermintaan + " ditolak",
                                      "TOLAK_BARTER", "", "", "", permintaan);
                        tambahTransaksi(daftarTransaksi, permintaan, STATUS_DITOLAK);
                        cout << "Permintaan " << permintaan.idPermintaan << " ditolak.\n";
                    }
                } else {
                    cout << "Tidak ada permintaan untuk diproses.\n";
                }
            } else if (pilihan == 10) {
                tampilkanStack(riwayatAksi);
            } else if (pilihan == 11) {
                cout << "Masukkan deskripsi aksi: ";
                getline(cin, aksi);
                pushStack(riwayatAksi, aksi);
                cout << "Aksi berhasil dicatat pada TOP stack.\n";
            } else if (pilihan == 12) {
                if (popRiwayat(riwayatAksi, riwayatKeluar)) {
                    cout << "POP berhasil. Aksi dibatalkan: " << riwayatKeluar.aksi << endl;
                    if (undoAksi(daftarPengguna, antreanBarter, riwayatKeluar, pesan)) {
                        cout << "UNDO berhasil. " << pesan << endl;
                        if (riwayatKeluar.jenis == "TERIMA_BARTER" || riwayatKeluar.jenis == "TOLAK_BARTER") {
                            hapusTransaksi(daftarTransaksi, riwayatKeluar.permintaan.idPermintaan);
                        }
                    } else {
                        cout << "UNDO gagal. " << pesan << endl;
                    }
                } else {
                    cout << "Stack kosong, tidak ada aksi untuk di-UNDO.\n";
                }
            } else if (pilihan == 13) {
                cout << "Masukkan ID pengguna: ";
                getline(cin, id);
                posisi = cariPenggunaSequential(daftarPengguna, id);
                if (posisi != -1) {
                    tampilkanSkill(daftarPengguna.data[posisi]);
                    cout << "ID skill yang akan dihapus: ";
                    getline(cin, idSkill);
                    if (hapusSkill(daftarPengguna.data[posisi], idSkill, namaTerhapus)) {
                        pushStackUndo(riwayatAksi, "Skill " + namaTerhapus + " dihapus dari " + daftarPengguna.data[posisi].nama,
                                      "HAPUS_SKILL", id, idSkill, namaTerhapus, PermintaanBarter());
                        cout << "Skill " << namaTerhapus << " berhasil dihapus.\n";
                    } else {
                        cout << "ID skill tidak ditemukan.\n";
                    }
                } else {
                    cout << "Pengguna tidak ditemukan.\n";
                }
            } else if (pilihan == 14) {
                cout << "Masukkan nama skill yang dicari: ";
                getline(cin, skillDicari);
                tampilkanPenggunaBerdasarkanSkill(daftarPengguna, skillDicari);
            } else if (pilihan == 15) {
                menuTambahMinat(daftarPengguna, riwayatAksi);
            } else if (pilihan == 16) {
                menuTampilkanMinat(daftarPengguna);
            } else if (pilihan == 17) {
                menuHapusMinat(daftarPengguna, riwayatAksi);
            } else if (pilihan == 18) {
                menuRekomendasi(daftarPengguna, antreanBarter, riwayatAksi,
                                nomorPermintaan, buatIdPermintaan(nomorPermintaan));
            } else if (pilihan == 19) {
                menuRiwayatTransaksi(daftarPengguna, daftarTransaksi);
            } else if (pilihan == 20) {
                menuRanking(daftarPengguna, daftarTransaksi);
            } else if (pilihan == 21) {
                menuEditPengguna(daftarPengguna, antreanBarter, riwayatAksi);
            } else if (pilihan == 22) {
                menuHapusPengguna(daftarPengguna, antreanBarter, riwayatAksi, daftarTransaksi);
            } else if (pilihan == 23) {
                menuSimpanData(daftarPengguna, antreanBarter, daftarTransaksi, nomorPermintaan);
            } else if (pilihan == 0) {
                cout << "Menutup SkillBarter...\n";
            } else {
                cout << "Pilihan tidak tersedia. Silakan pilih menu 0-23.\n";
            }
        }
    }

    menuSimpanData(daftarPengguna, antreanBarter, daftarTransaksi, nomorPermintaan);

    int i;
    for (i = 0; i < daftarPengguna.jumlah; i++) {
        hapusSemuaSkill(daftarPengguna.data[i]);
        hapusSemuaMinat(daftarPengguna.data[i]);
    }
    hapusQueue(antreanBarter);
    hapusStack(riwayatAksi);
    hapusSemuaTransaksi(daftarTransaksi);

    return 0;
}
