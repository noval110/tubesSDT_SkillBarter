SKILLBARTER - PROGRES 2
Kelompok 31

STRUKTUR DATA YANG DIIMPLEMENTASIKAN
1. Array of Struct : menyimpan data pengguna.
2. Linked List     : menyimpan daftar skill setiap pengguna (kini ada Delete First/Middle/Last).
3. Queue           : mengelola antrean permintaan barter dengan FIFO.
4. Stack           : menyimpan riwayat aksi dengan LIFO, kini dipakai untuk UNDO sungguhan.

YANG DITAMBAHKAN PADA PROGRES 2
- Validasi permintaan barter (menu 7): pemohon harus memiliki skill yang ditawarkan,
  tujuan harus memiliki skill yang diminta, dan kedua pihak belum memiliki skill yang akan diterima.
- ID permintaan dibuat otomatis (Q004, Q005, ...) sehingga tidak ada ID ganda.
- Proses barter lengkap (menu 9): permintaan terdepan di-dequeue, lalu diterima atau ditolak.
  Jika diterima, kedua pengguna mendapat skill baru (node baru pada linked list).
  Sebelum diterima, permintaan divalidasi ulang; jika sudah tidak valid, dibatalkan sistem.
- UNDO sungguhan (menu 12): POP riwayat sekaligus membatalkan aksinya
  (tambah pengguna, tambah skill, hapus skill, ajukan barter, terima barter, tolak barter).
- Hapus skill pada linked list (menu 13).
- Cari pengguna berdasarkan nama skill, huruf besar/kecil diabaikan (menu 14).
- Modul baru: proses_barter.h / proses_barter.cpp.
- Fungsi baru: ubahKeHurufKecil, cariSkillNama, hapusSkill (skill); hapusPengguna,
  tampilkanPenggunaBerdasarkanSkill (pengguna); enqueueDepan, hapusPermintaan (queue);
  pushStackUndo, popRiwayat (stack).

CARA MENJALANKAN
Compile seluruh file .cpp (perhatikan ada file baru proses_barter.cpp):
g++ -std=c++11 main.cpp pengguna.cpp skill.cpp queue_barter.cpp stack_riwayat.cpp proses_barter.cpp -o SkillBarter

Jalankan:
Windows : SkillBarter.exe
Linux   : ./SkillBarter

Atau di Windows cukup klik dua kali compile.bat.
Panduan lengkap untuk VS Code ada di PANDUAN_VSCODE.txt.

CATATAN IMPLEMENTASI
- Data masih disimpan di memori selama program berjalan, belum menggunakan file/database.
- Barter bersifat pertukaran ilmu: kedua pengguna tetap memiliki skill awalnya dan mendapat skill baru.
- Binary Search mengharuskan data terurut; program menjalankan pengurutan berdasarkan ID sebelum pencarian.
- Catatan manual (menu 11) tidak mengubah data, sehingga UNDO-nya hanya menghapus catatan.
- Rencana progres 3: penyimpanan data ke file, pengurutan/ranking, dan pengembangan fitur lain.
