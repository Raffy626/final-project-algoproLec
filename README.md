# Rental Kamera - Sistem Pencatatan Penyewaan Kamera

Final Project Algorithm and Programming (C)

## Anggota Kelompok

| Nama | Bagian |
|------|--------|
| Raffy Reshaina Pasha | Struct + Array of struct (Create & Read) |
| Maria Angelina Solo | File processing |
| Akbar Firmansyah | Sorting + Searching |
| Benaya Segah Supardi | Update + Delete, integrasi |

## Deskripsi Program

Program konsol untuk mencatat penyewaan kamera. Pengguna dapat menambah, melihat,
mengubah, dan menghapus data penyewaan, mengurutkan berdasarkan total biaya, mencari
berdasarkan nama penyewa, serta menyimpan data ke file agar tidak hilang saat program
ditutup. Program juga mencegah kamera yang masih disewa untuk disewakan lagi.

## Fitur dan Penerapan Materi

| Syarat | Penerapan | Fungsi |
|--------|-----------|--------|
| Struct | `struct Rental` | - |
| Array of struct | `struct Rental data[MAX]` | `tambahRental`, `tampilRental` |
| File processing | Simpan dan baca `data.txt` | `simpanFile`, `bacaFile` |
| Sorting | (isi metode, mis. bubble sort) | `urutkanTotal` |
| Searching | (isi metode, mis. sequential search) | `cariPenyewa` |
| CRUD | Create, Read, Update, Delete | `tambahRental`, `tampilRental`, `ubahRental`, `hapusRental` |

## Penjelasan Struct dan Array of Struct

### Struct

Struct `Rental` mengelompokkan data satu transaksi penyewaan menjadi satu tipe data:

```c
struct Rental {
    int id;
    char penyewa[50];
    char kamera[50];
    int hari;
    int hargaPerHari;
    int total;
    int status;
};
```

| Field | Tipe | Keterangan |
|-------|------|------------|
| `id` | int | ID otomatis, bertambah tiap penyewaan baru |
| `penyewa` | char[50] | Nama penyewa |
| `kamera` | char[50] | Nama kamera yang disewa |
| `hari` | int | Lama sewa (hari) |
| `hargaPerHari` | int | Harga sewa per hari |
| `total` | int | Total biaya, dihitung otomatis (`hari * hargaPerHari`) |
| `status` | int | 1 = sedang disewa, 0 = sudah dikembalikan |

### Array of Struct

```c
struct Rental data[MAX];
int jumlah = 0;
int idBerikut = 1;
```

- `data[MAX]` menyimpan hingga `MAX` (100) transaksi.
- `jumlah` menandai banyaknya data yang terpakai, sehingga data baru masuk ke `data[jumlah]`.
- `idBerikut` menyimpan ID untuk transaksi berikutnya.

### Create (`tambahRental`)

1. Cek apakah array sudah penuh (`jumlah >= MAX`).
2. Input nama penyewa dan nama kamera.
3. Cek apakah kamera yang sama masih berstatus disewa (loop + `strcmp`). Jika ya, data ditolak.
4. Input lama sewa dan harga per hari, lalu `total` dihitung otomatis.
5. Isi `status = 1` dan `id`, lalu `jumlah` bertambah satu.

### Read (`tampilRental`)

Menampilkan seluruh isi `data[0]` sampai `data[jumlah - 1]` dalam bentuk tabel
menggunakan perulangan `for`. Kolom status ditampilkan sebagai "Disewa" atau "Kembali".

## Cara Menjalankan

```bash
gcc main.c -o rental
./rental
```

## Alur Menu

```
1. Tambah penyewaan
2. Lihat semua penyewaan
3. Ubah penyewaan
4. Hapus penyewaan
5. Urutkan berdasarkan total biaya
6. Cari berdasarkan nama penyewa
0. Simpan dan keluar
```

## Format File data.txt

Satu baris per transaksi, dipisahkan spasi:

```
id penyewa kamera hari hargaPerHari total status
```

## Kontribusi

Setiap anggota mengerjakan bagiannya pada branch masing-masing
(`feature/struct-array`, `feature/file`, `feature/sort-search`, `feature/update-delete`)
dan digabungkan ke `main` melalui pull request. Riwayat kontribusi dapat dilihat pada
tab **Commits** dan **Pull requests**.
