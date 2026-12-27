# Inventory Toko Bangunan

Aplikasi berbahasa C untuk mengelola inventory toko bangunan. Data disimpan dalam file teks.

Final Project Dasprog C.

## Fitur

- Menu dinavigasi dengan tombol panah dan Enter, atau tombol pintas T, U, H, L, K
- Tambah data barang
- Ubah nama, deskripsi, dan harga (tekan Enter jika tidak ingin diubah)
- Hapus satu atau beberapa barang, dengan konfirmasi
- Tampilkan data per kategori atau semua kategori

Kategori: Semen, Cat, Keramik, Sanitasi, Elektronik.

## Cara Menjalankan

Hanya untuk Windows, karena memakai `conio.h` dan `windows.h`.

```
gcc main.c -o toko.exe
toko.exe
```

Bisa juga dibuka di Dev-C++ atau Code::Blocks, lalu compile dan run.

Jalankan program dari folder yang berisi `data.txt`.

## Format Data

Satu barang per baris:

```
Kategori|Nama|Deskripsi|Harga
Semen|Semen Gresik 40 kg|Semen serbaguna|52000
```

Karakter `|` adalah pemisah, jadi jangan dipakai di nama atau deskripsi.

## Struktur File

| File | Keterangan |
|---|---|
| `main.c` | Source code |
| `data.txt` | Data barang |
| `toko.exe` | Aplikasi hasil compile |

## Pembuat

- Nama : Ghayzan Alief Ilzam Karami
- NRP  : 5025261132
- Kelas: Dasprog C
