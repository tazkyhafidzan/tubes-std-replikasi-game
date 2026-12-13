# Skyrim: Alchemy Lab Expedition

Aplikasi console berbasis C++ yang mereplikasi dua mekanik dari _The Elder Scrolls V: Skyrim_: **navigasi lokasi** dan **peracikan potion (Alchemy)**. Dibuat untuk Tugas Besar Struktur Data, Semester Ganjil 2026/2027.

## Deskripsi Proyek

Pemain menjelajahi kota dan tempat di dalamnya. Potion hanya bisa diracik di tempat yang memiliki Alchemy Lab, sehingga pemain harus berpindah lokasi lebih dulu. Di lab, pemain mencampur dua bahan. Jika kedua bahan memiliki efek yang sama, program membuat potion berisi seluruh efek yang sama tersebut, lalu efek itu menjadi terungkap pada kedua bahan. Potion yang sudah dibuat dapat dipakai, sehingga dihapus dari daftar.

Mekanik yang direplikasi:

- **Navigasi lokasi**: berpindah dari kota ke tempat di dalamnya, kembali ke lokasi sebelumnya, dan mencari seluruh Alchemy Lab.
- **Alchemy**: meracik potion dari dua bahan berdasarkan efek yang sama, dengan sistem _discovery_ efek, sesuai mekanik di game.

## Fitur

| Menu | Fitur                                                           |
| ---- | --------------------------------------------------------------- |
| 1    | Jelajah ke tempat di lokasi aktif                               |
| 2    | Kembali ke lokasi sebelumnya                                    |
| 3    | Cari seluruh Alchemy Lab                                        |
| 4    | Alchemy Lab: racik potion (hanya di tempat berlab)              |
| 5    | Lihat bahan (efek belum terungkap tampil `???`) dan tambah stok |
| 6    | Lihat daftar potion                                             |
| 7    | Gunakan potion (potion dihapus dari daftar)                     |
| 0    | Keluar                                                          |

Aturan utama:

1. Racik hanya bisa dilakukan di lokasi yang memiliki Alchemy Lab.
2. Racik memakai dua bahan berbeda dengan stok minimal 1.
3. Tanpa efek yang sama, racik gagal dan stok tidak berkurang.
4. Satu potion dapat memuat lebih dari satu efek, sesuai mekanik Skyrim.
5. Racik pertama yang berhasil menandai Alchemy Tutorial selesai.

## Struktur Data

| Struktur data          | Jenis     | Peran                                                                         |
| ---------------------- | --------- | ----------------------------------------------------------------------------- |
| **Tree**               | Nonlinier | Hierarki Skyrim → kota → tempat. Tiap tempat menyimpan status `hasAlchemyLab` |
| **Multi Linked List**  | Nonlinier | Bahan (induk) → efek (anak). Tiap efek menyimpan status `discovered`          |
| **Singly Linked List** | Linier    | Daftar potion hasil racikan                                                   |

Semua struktur data diimplementasikan manual dengan pointer, tanpa container bawaan (`vector`, `list`, dan sejenisnya).

### Data Awal

- **Lokasi** (13 node: 1 root, 3 kota, 9 tempat): Whiterun, Solitude, dan Riften. Masing-masing memiliki satu tempat dengan Alchemy Lab (Arcadia's Cauldron, Angeline's Aromatics, Elgrim's Elixirs).
- **Bahan** (6 bahan, masing-masing 4 efek): Blue Mountain Flower, Wheat, Blisterwort, Blue Butterfly Wing, Giant's Toe, dan Purple Mountain Flower.

### Subprogram Utama

| Mekanik             | Subprogram                                                                      |
| ------------------- | ------------------------------------------------------------------------------- |
| Navigasi (Tree)     | `travelTo`, `goBack`, `showCurrentOptions`, `findAllAlchemyLabs`, `searchLoc`   |
| Alchemy (MLL + SLL) | `canBrewHere`, `findSharedEffects`, `discoverEffect`, `brewPotion`, `usePotion` |

## Struktur Folder

```
├── main.cpp      # menu dan alur program
├── skyrim.h      # tipe bentukan dan prototype fungsi
├── skyrim.cpp    # implementasi Tree, MLL, SLL, dan subprogram
├── README.md
└── COMMIT_LOG.md # ringkasan riwayat commit
```

## Cara Menjalankan

**Kebutuhan:** compiler `g++` (MinGW/MSYS2 di Windows) dan Git.

```bash
git clone https://github.com/[username]/skyrim-alchemy-lab-expedition.git
cd skyrim-alchemy-lab-expedition
g++ -std=c++17 main.cpp skyrim.cpp -o skyrim
./skyrim        # di PowerShell Windows: .\skyrim.exe
```

Program dijalankan lewat menu angka. Ketik `0` untuk keluar.

## Contoh Tampilan

```
==============================================
      SKYRIM : ALCHEMY LAB EXPEDITION
==============================================
Lokasi : Whiterun > Arcadia's Cauldron
Lab    : Tersedia
Bahan  : 6 jenis | Potion : 0
----------------------------------------------
1. Jelajah tempat
2. Kembali
3. Cari Alchemy Lab
4. Alchemy Lab
5. Bahan
6. Lihat potion
7. Gunakan potion
0. Keluar
==============================================
```

## Batasan dan Penyederhanaan

- Lokasi dibatasi pada 3 kota dengan 3 tempat per kota, tanpa distrik.
- Peracikan memakai dua bahan (game asli mengizinkan 2-3 bahan).
- Tidak ada skill Alchemy, perk, magnitude, dan durasi efek.
- Data tidak disimpan permanen dan hanya hidup selama program berjalan.

## Sumber Data

Data bahan, efek, lokasi, dan mekanik peracikan diambil dari [UESP Skyrim](https://en.uesp.net/wiki/Skyrim:Skyrim) dan [Skyrim Wiki] (https://skyrim.fandom.com/wiki/Skyrim_Wiki).
