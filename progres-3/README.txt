SKILLBARTER - TAHAP FINAL
Kelompok 31

STRUKTUR DATA YANG DIIMPLEMENTASIKAN
1. Array of Struct : menyimpan data pengguna.
2. Linked List     : menyimpan daftar skill setiap pengguna (kini ada Delete First/Middle/Last).
3. Queue           : mengelola antrean permintaan barter dengan FIFO.
4. Stack           : menyimpan riwayat aksi dengan LIFO, kini dipakai untuk UNDO sungguhan.

YANG DITAMBAHKAN PADA PROGRES 2
- Validasi permintaan barter (menu 10): pemohon harus memiliki skill yang ditawarkan,
  tujuan harus memiliki skill yang diminta, dan kedua pihak belum memiliki skill yang akan diterima.
- ID permintaan dibuat otomatis (Q004, Q005, ...) sehingga tidak ada ID ganda.
- Proses barter lengkap (menu 11): permintaan terdepan di-dequeue, lalu diterima atau ditolak.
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

YANG DITAMBAHKAN PADA TAHAP FINAL
- Minat belajar (menu 15-17): Linked List kedua milik setiap pengguna, berisi skill yang ingin dipelajari.
- Rekomendasi pasangan barter (menu 18): mencocokkan skill dan minat antar pengguna. Hasil dua arah
  bisa langsung diajukan ke Queue, hasil satu arah hanya informasi.
- Riwayat transaksi (menu 19): Linked List berisi hasil proses barter dengan status DITERIMA, DITOLAK,
  atau DIBATALKAN SISTEM. Transaksi ikut terhapus jika prosesnya di-UNDO.
- Ranking pengguna (menu 20): jumlah barter diterima, diurutkan dengan Selection Sort pada array salinan.
- Edit pengguna (menu 21): mengubah nama dan kontak, nama di Queue ikut diperbarui, bisa di-UNDO.
- Hapus pengguna (menu 22): permanen, ditolak jika pengguna masih ada di Queue, dan mengosongkan Stack.
- Simpan data (menu 23): manual, dan otomatis saat keluar.
- Jika file data rusak, namanya diganti menjadi data_skillbarter_rusak.txt dan program memakai data contoh.
- Untuk kembali ke data contoh, hapus file data_skillbarter.txt lalu jalankan program lagi.
- Modul baru: minat, transaksi, rekomendasi, ranking, penyimpanan, menu_final (masing-masing .h dan .cpp).
- Fungsi baru di modul lama: editPengguna (pengguna); cekPenggunaDiQueue, perbaruiNamaDiQueue (queue).

STRUKTUR FOLDER
- include/ : semua file header (.h), berisi struct dan deklarasi fungsi.
- src/     : semua file implementasi (.cpp), termasuk main.cpp.
- docs/    : contoh output pengujian (demo_test_output.txt dan demo_test_output_progres2.txt).
- Folder utama berisi README.txt, compile.bat, dan .gitignore. SkillBarter.exe dan
  data_skillbarter.txt juga berada di sini, jadi jalankan program dari folder ini.

CARA MENJALANKAN
Compile seluruh file .cpp dari folder utama project:
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/pengguna.cpp src/skill.cpp src/queue_barter.cpp src/stack_riwayat.cpp src/proses_barter.cpp src/minat.cpp src/transaksi.cpp src/rekomendasi.cpp src/ranking.cpp src/penyimpanan.cpp src/menu_final.cpp -o SkillBarter

Jalankan:
Windows : SkillBarter.exe
Linux   : ./SkillBarter

Atau di Windows cukup klik dua kali compile.bat.

CATATAN IMPLEMENTASI
- Data disimpan ke file data_skillbarter.txt saat keluar atau lewat menu 23, lalu dimuat saat program dibuka.
- Barter bersifat pertukaran ilmu: kedua pengguna tetap memiliki skill awalnya dan mendapat skill baru.
- Binary Search mengharuskan data terurut; program menjalankan pengurutan berdasarkan ID sebelum pencarian.
- Catatan manual (menu 9) tidak mengubah data, sehingga UNDO-nya hanya menghapus catatan.
- Rencana progres 3 (penyimpanan file, ranking, dan fitur lain) sudah dikerjakan pada TAHAP FINAL.
- UNDO hanya berlaku selama satu sesi karena isi Stack tidak disimpan ke file.
- ID "-" dipakai untuk menandai pengguna terhapus di riwayat transaksi, jadi jangan dipakai sebagai ID pengguna.
