# Rental Kamera - Sistem Pencatatan Penyewaan Kamera

Final Project Algorithm and Programming (C)

## Anggota Kelompok

| Nama | Bagian |
|------|--------|
| Raffy Reshaina Pasha | Struct + Array of struct (Create & Read), `ambilKamera`, `kembalikanKamera` |
| Maria Angelina Solo | File processing, `tambahRental` (jaminan KTP + pembayaran) |
| Akbar Firmansyah | Sorting + Searching, `cetakBukti` (bukti peminjaman dan pembayaran) |
| Benaya Segah Supardi | Update + Delete, integrasi |

## Deskripsi Program

Program konsol untuk mencatat penyewaan kamera. Pengguna dapat menambah, melihat,
mengubah, dan menghapus data penyewaan, mengurutkan berdasarkan total biaya, mencari
berdasarkan nama penyewa, serta menyimpan data ke file agar tidak hilang saat program
ditutup. Program juga mencegah kamera yang masih disewa untuk disewakan lagi.

Alur penyewaan dibuat seperti rental sungguhan: penyewa menyerahkan **KTP sebagai jaminan**
sebelum menyewa, melakukan pembayaran, dan menerima **satu bukti peminjaman dan pembayaran**.
Kamera diserahkan lewat menu **pengambilan**. Saat **pengembalian**, keterlambatan dikenai
**denda**, lalu KTP dikembalikan.

## Fitur dan Penerapan Materi

| Syarat | Penerapan | Fungsi |
|--------|-----------|--------|
| Struct | `struct Rental` | - |
| Array of struct | `struct Rental data[MAX]` | `tambahRental`, `tampilRental` |
| File processing | Simpan dan baca `data.txt` | `simpanFile`, `bacaFile` |
| Sorting | (isi metode, mis. bubble sort) | `urutkanTotal` |
| Searching | (isi metode, mis. sequential search) | `cariPenyewa` |
| CRUD | Create, Read, Update, Delete | `tambahRental`, `tampilRental`, `ubahRental`, `hapusRental` |
| Jaminan KTP + bukti gabungan | KTP wajib diserahkan, bukti peminjaman dan pembayaran jadi satu | `tambahRental`, `cetakBukti` |
| Pengambilan kamera | Status berubah dari menunggu menjadi disewa | `ambilKamera` |
| Pengembalian + denda | Hitung denda keterlambatan, KTP dikembalikan | `kembalikanKamera` |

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
    char noKtp[20];
    int ktpDitahan;
    int denda;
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
| `status` | int | 0 = sudah dikembalikan, 1 = sedang disewa (kamera sudah diambil), 2 = menunggu diambil (sudah bayar) |
| `noKtp` | char[20] | Nomor KTP penyewa yang ditahan sebagai jaminan |
| `ktpDitahan` | int | 1 = KTP masih ditahan, 0 = sudah dikembalikan |
| `denda` | int | Denda keterlambatan (0 jika tepat waktu) |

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
3. Cek apakah kamera yang sama masih berstatus disewa atau menunggu diambil (loop + `strcmp`). Jika ya, data ditolak.
4. Input nomor KTP, lalu petugas mengonfirmasi KTP sudah diserahkan. Jika belum, sewa dibatalkan.
5. Input lama sewa dan harga per hari, lalu `total` dihitung otomatis.
6. Penyewa membayar. Uang yang kurang ditolak sampai jumlahnya cukup (atau dibatalkan).
7. Isi `status = 2`, `ktpDitahan = 1`, `denda = 0`, dan `id`, lalu `jumlah` bertambah satu.
8. Program mencetak bukti peminjaman dan pembayaran (`cetakBukti`).

### Read (`tampilRental`)

Menampilkan seluruh isi `data[0]` sampai `data[jumlah - 1]` dalam bentuk tabel
menggunakan perulangan `for`. Kolom status ditampilkan sebagai "Menunggu", "Disewa",
atau "Kembali", dan ada kolom denda.

## Bukti Peminjaman dan Pembayaran

Setelah pembayaran lunas, `cetakBukti` menampilkan satu bukti yang berisi nomor transaksi,
nama penyewa, jaminan KTP, kamera, harga per hari, lama sewa, total sewa, uang dibayar,
kembalian, status lunas, dan besar denda per hari jika terlambat.

## Pengambilan Kamera (`ambilKamera`)

1. Petugas memasukkan ID penyewaan dari bukti.
2. Program memeriksa bahwa statusnya masih menunggu diambil.
3. Setelah petugas mengonfirmasi, kamera diserahkan dan `status` berubah dari 2 menjadi 1.

## Pengembalian dan Denda (`kembalikanKamera`)

1. Petugas memasukkan ID penyewaan. Hanya data berstatus 1 (sudah diambil) yang bisa dikembalikan.
2. Petugas memasukkan jumlah hari terlambat (0 jika tepat waktu).
3. Denda dihitung: `denda = hari terlambat * (hargaPerHari / 2)`, yaitu 50% harga sewa per hari.
   Contoh: harga Rp150.000 per hari, terlambat 2 hari, denda = 2 x Rp75.000 = Rp150.000.
4. Jika ada denda, penyewa membayar sampai cukup.
5. `status` menjadi 0, `ktpDitahan` menjadi 0 (KTP dikembalikan), dan bukti pengembalian dicetak.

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
7. Pengambilan kamera
8. Pengembalian kamera (denda)
0. Simpan dan keluar
```

## Format File data.txt

Satu baris per transaksi, dipisahkan spasi (10 kolom):

```
id penyewa kamera hari hargaPerHari total status noKtp ktpDitahan denda
```

- Nama penyewa, nama kamera, dan nomor KTP tidak boleh mengandung spasi karena dibaca dengan `scanf("%s")`.
- `bacaFile` mengambil ID terbesar untuk `idBerikut`, jadi ID tidak kembar walaupun data sudah diurutkan.
- Format ini berbeda dari versi sebelumnya (7 kolom). Hapus `data.txt` lama sebelum menjalankan versi ini.
- Untuk demo, gunakan nomor KTP karangan, bukan KTP asli.

## Kontribusi

Setiap anggota mengerjakan bagiannya pada branch masing-masing
(`feature/struct-array`, `feature/file`, `feature/sort-search`, `feature/update-delete`)
dan digabungkan ke `main` melalui pull request. Riwayat kontribusi dapat dilihat pada
tab **Commits** dan **Pull requests**.
