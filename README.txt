SKILLBARTER
Aplikasi Barter Keterampilan - Tugas Besar Struktur Data
Kelompok 31

SkillBarter adalah program C++ untuk bertukar keterampilan antar pengguna. Project ini dibagi menjadi
tiga folder sesuai tahap pengerjaannya. Setiap folder berisi program utuh yang bisa di-compile sendiri.

ISI FOLDER
- progres-1 : Progres 1, 12 menu.
  Fondasi program: Array of Struct, Linked List, Queue, dan Stack.
- progres-2 : Progres 2, 14 menu.
  Validasi dan proses barter, UNDO, hapus skill, dan cari pengguna berdasarkan skill.
- progres-3 : Progres 3 (Final), 23 menu.
  Minat, rekomendasi, riwayat transaksi, ranking, edit dan hapus pengguna, dan simpan data ke file.

Jumlah menu di atas belum termasuk menu 0 (Keluar).
Penjelasan setiap tahap ada di file PENJELASAN.txt di dalam foldernya.

CARA MENJALANKAN DI WINDOWS
Program membutuhkan compiler g++ yang mendukung C++11.
Buka folder tahap yang diinginkan, lalu klik dua kali compile.bat.

Lewat terminal PowerShell, mulai dari folder utama ini:

Progres 1
  cd progres-1
  .\compile.bat

Progres 2
  cd progres-2
  .\compile.bat

Progres 3 (Final)
  cd progres-3
  .\compile.bat

Untuk pindah ke tahap lain, jalankan "cd .." dulu supaya kembali ke folder utama.
compile.bat membuat SkillBarter.exe di folder tahap itu, lalu langsung menjalankannya.

CATATAN
- Progres 1 dan Progres 2 tidak menyimpan data. Data kembali ke data contoh setiap kali dibuka.
- Progres 3 (Final) menyimpan data ke data_skillbarter.txt di folder progres-3. Hapus file itu jika
  ingin kembali ke data contoh.
