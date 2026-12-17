# Mini Cinema - Sistem Pemesanan Tiket Bioskop

Final Project Algorithm and Programming (C)

## Anggota Kelompok

| Nama | Bagian |
|------|--------|
| RAFFY RESHAINA PASHA | Struct + Array of struct (Create & Read) |
| MARIA ANGELINA SOLO | File processing |
| AKBAR FIRMANSYAH | Sorting + Searching |
| BENAYA SEGAH SUPARDI | Update + Delete, integrasi |

## Deskripsi Program

Program konsol untuk mengelola pemesanan tiket bioskop. Pengguna dapat menambah,
melihat, mengubah, dan menghapus data booking, mengurutkan dan mencari data, serta
menyimpan data ke file agar tidak hilang saat program ditutup.

## Fitur dan Penerapan Materi

| Syarat | Penerapan | Fungsi |
|--------|-----------|--------|
| Struct | `struct Booking` | - |
| Array of struct | `struct Booking data[MAX]` | `tambahBooking`, `tampilBooking` |
| File processing | Simpan dan baca `data.txt` | `simpanFile`, `bacaFile` |
| Sorting | (isi metode, mis. bubble sort) | `urutkanHarga` |
| Searching | (isi metode, mis. sequential search) | `cariNama` |
| CRUD | Create, Read, Update, Delete | `tambahBooking`, `tampilBooking`, `ubahBooking`, `hapusBooking` |

## Penjelasan Struct dan Array of Struct

### Struct

Struct `Booking` mengelompokkan data satu pemesanan menjadi satu tipe data:

```c
struct Booking {
    int id;
    char nama[50];
    char film[50];
    int kursi;
    int harga;
};
```

| Field | Tipe | Keterangan |
|-------|------|------------|
| `id` | int | ID otomatis, bertambah tiap booking baru |
| `nama` | char[50] | Nama pemesan |
| `film` | char[50] | Judul film |
| `kursi` | int | Nomor kursi |
| `harga` | int | Harga tiket |

### Array of Struct

```c
struct Booking data[MAX];
int jumlah = 0;
int idBerikut = 1;
```

- `data[MAX]` menyimpan hingga `MAX` (100) booking.
- `jumlah` menandai banyaknya data yang terpakai, sehingga data baru masuk ke `data[jumlah]`.
- `idBerikut` menyimpan ID untuk booking berikutnya.

### Create (`tambahBooking`)

1. Cek apakah array sudah penuh (`jumlah >= MAX`).
2. Input nama, film, dan nomor kursi.
3. Cek apakah kursi pada film yang sama sudah dipesan (loop + `strcmp`). Jika sudah, data ditolak.
4. Input harga, isi `id`, lalu `jumlah` bertambah satu.

### Read (`tampilBooking`)

Menampilkan seluruh isi `data[0]` sampai `data[jumlah - 1]` dalam bentuk tabel
menggunakan perulangan `for`.

## Cara Menjalankan

```bash
gcc main.c -o cinema
./cinema
```

## Alur Menu

```
1. Tambah booking
2. Lihat semua booking
3. Ubah booking
4. Hapus booking
5. Urutkan berdasarkan harga
6. Cari berdasarkan nama
0. Simpan dan keluar
```

## Kontribusi

Setiap anggota mengerjakan bagiannya pada branch masing-masing
(`feature/struct-array`, `feature/file`, `feature/sort-search`, `feature/update-delete`)
dan digabungkan ke `main` melalui pull request. Riwayat kontribusi dapat dilihat pada
tab **Commits** dan **Pull requests**.
