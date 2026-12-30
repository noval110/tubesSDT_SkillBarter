@echo off
cd /d "%~dp0"
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/pengguna.cpp src/skill.cpp src/queue_barter.cpp src/stack_riwayat.cpp src/proses_barter.cpp src/minat.cpp src/transaksi.cpp src/rekomendasi.cpp src/ranking.cpp src/penyimpanan.cpp src/menu_final.cpp -o SkillBarter.exe
if errorlevel 1 (
    echo Kompilasi gagal. Periksa pesan error di atas.
) else (
    echo Kompilasi berhasil.
    echo Menjalankan SkillBarter...
    SkillBarter.exe
)
pause
