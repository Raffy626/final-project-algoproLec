#include <stdio.h>
#include <string.h>
#define MAX 100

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

struct Rental data[MAX];
int jumlah = 0;
int idBerikut = 1;

void tambahRental();
void tampilRental();
void simpanFile();
void bacaFile();
void urutkanTotal();
void cariPenyewa();
void ubahRental();
void hapusRental();
void cetakBukti(int i, int bayar);
void ambilKamera();
void kembalikanKamera();

void simpanFile() {
    FILE *f = fopen("data.txt", "w");
    if (f == NULL) {
        printf("Gagal menyimpan file.\n");
        return;
    }
    for (int i = 0; i < jumlah; i++) {
        fprintf(f, "%d %s %s %d %d %d %d %s %d %d\n",
                data[i].id, data[i].penyewa, data[i].kamera,
                data[i].hari, data[i].hargaPerHari,
                data[i].total, data[i].status,
                data[i].noKtp, data[i].ktpDitahan, data[i].denda);
    }
    fclose(f);
}

void bacaFile() {
    FILE *f = fopen("data.txt", "r");
    if (f == NULL) return;
    jumlah = 0;
    while (jumlah < MAX && fscanf(f, "%d %49s %49s %d %d %d %d %19s %d %d",
           &data[jumlah].id, data[jumlah].penyewa, data[jumlah].kamera,
           &data[jumlah].hari, &data[jumlah].hargaPerHari,
           &data[jumlah].total, &data[jumlah].status,
           data[jumlah].noKtp, &data[jumlah].ktpDitahan,
           &data[jumlah].denda) == 10) {
        jumlah++;
    }
    fclose(f);

    idBerikut = 1;
    for (int i = 0; i < jumlah; i++) {
        if (data[i].id >= idBerikut) {
            idBerikut = data[i].id + 1;
        }
    }
}

void tambahRental() {
    int i, ktp, bayar;
    char kameraBaru[50];

    if (jumlah >= MAX) {
        printf("Data penuh!\n");
        return;
    }

    printf("Nama penyewa      : ");
    scanf("%s", data[jumlah].penyewa);
    printf("Nama kamera       : ");
    scanf("%s", kameraBaru);

    // kamera tidak boleh disewa kalau statusnya disewa (1) atau menunggu diambil (2)
    for (i = 0; i < jumlah; i++) {
        if (strcmp(data[i].kamera, kameraBaru) == 0 &&
            (data[i].status == 1 || data[i].status == 2)) {
            printf("Kamera %s sedang disewa!\n", kameraBaru);
            return;
        }
    }

    // KTP harus diserahkan dulu sebagai jaminan
    printf("Nomor KTP         : ");
    scanf("%s", data[jumlah].noKtp);
    printf("KTP sudah diserahkan ke petugas? (1 = Ya, 0 = Belum): ");
    scanf("%d", &ktp);
    if (ktp != 1) {
        printf("Sewa dibatalkan. KTP wajib diserahkan sebagai jaminan.\n");
        return;
    }

    strcpy(data[jumlah].kamera, kameraBaru);
    printf("Lama sewa (hari)  : ");
    scanf("%d", &data[jumlah].hari);
    printf("Harga per hari    : ");
    scanf("%d", &data[jumlah].hargaPerHari);

    data[jumlah].total = data[jumlah].hari * data[jumlah].hargaPerHari;
    printf("Total sewa        : Rp%d\n", data[jumlah].total);

    // pembayaran
    do {
        printf("Uang pembayaran (0 = batal): ");
        scanf("%d", &bayar);
        if (bayar == 0) {
            printf("Sewa dibatalkan. KTP dikembalikan ke penyewa.\n");
            return;
        }
        if (bayar < data[jumlah].total) {
            printf("Uang kurang! Total sewa Rp%d\n", data[jumlah].total);
        }
    } while (bayar < data[jumlah].total);

    data[jumlah].status = 2;
    data[jumlah].ktpDitahan = 1;
    data[jumlah].denda = 0;
    data[jumlah].id = idBerikut;
    idBerikut++;
    jumlah++;

    printf("Penyewaan berhasil dicatat!\n");
    cetakBukti(jumlah - 1, bayar);
    printf("Silakan lanjut ke menu Pengambilan kamera.\n");
}

// Bagian Akbar
// Bukti peminjaman dan pembayaran
void cetakBukti(int i, int bayar) {
    printf("\n==========================================\n");
    printf("     BUKTI PEMINJAMAN & PEMBAYARAN\n");
    printf("==========================================\n");
    printf("No. Transaksi : %d\n", data[i].id);
    printf("Nama penyewa  : %s\n", data[i].penyewa);
    printf("Jaminan       : KTP (%s) - DITAHAN\n", data[i].noKtp);
    printf("Kamera        : %s\n", data[i].kamera);
    printf("Harga / hari  : Rp%d\n", data[i].hargaPerHari);
    printf("Lama sewa     : %d hari\n", data[i].hari);
    printf("------------------------------------------\n");
    printf("Total sewa    : Rp%d\n", data[i].total);
    printf("Uang dibayar  : Rp%d\n", bayar);
    printf("Kembalian     : Rp%d\n", bayar - data[i].total);
    printf("Status bayar  : LUNAS\n");
    printf("------------------------------------------\n");
    printf("Denda telat   : Rp%d / hari\n", data[i].hargaPerHari / 2);
    printf("KTP dikembalikan saat kamera dikembalikan.\n");
    printf("==========================================\n");
}

// Pengambilan kamera oleh penyewa (setelah bayar dan KTP diserahkan)
void ambilKamera() {
    int id, i, idx = -1, ok;

    printf("Masukkan ID penyewaan (lihat di bukti): ");
    scanf("%d", &id);
    for (i = 0; i < jumlah; i++) {
        if (data[i].id == id) {
            idx = i;
        }
    }

    if (idx == -1) {
        printf("Data tidak ditemukan.\n");
        return;
    }
    if (data[idx].status == 1) {
        printf("Kamera sudah diambil sebelumnya.\n");
        return;
    }
    if (data[idx].status == 0) {
        printf("Penyewaan ini sudah selesai.\n");
        return;
    }

    printf("Penyewa : %s\n", data[idx].penyewa);
    printf("Kamera  : %s\n", data[idx].kamera);
    printf("Pembayaran LUNAS, KTP ditahan.\n");
    printf("Serahkan kamera ke penyewa? (1 = Ya, 0 = Tidak): ");
    scanf("%d", &ok);
    if (ok == 1) {
        data[idx].status = 1;
        printf("Kamera berhasil diserahkan. Selamat memotret!\n");
    } else {
        printf("Pengambilan dibatalkan.\n");
    }
}


// Pengembalian kamera + sistem denda
void kembalikanKamera() {
    int id, i, idx = -1, telat, bayar;

    printf("Masukkan ID penyewaan: ");
    scanf("%d", &id);
    for (i = 0; i < jumlah; i++) {
        if (data[i].id == id) {
            idx = i;
        }
    }

    if (idx == -1) {
        printf("Data tidak ditemukan.\n");
        return;
    }
    if (data[idx].status == 2) {
        printf("Kamera belum diambil, belum bisa dikembalikan.\n");
        return;
    }
    if (data[idx].status == 0) {
        printf("Penyewaan ini sudah selesai.\n");
        return;
    }

    printf("Lama sewa : %d hari\n", data[idx].hari);
    printf("Terlambat berapa hari? (0 jika tepat waktu): ");
    scanf("%d", &telat);
    if (telat < 0) {
        telat = 0;
    }

    // denda = 50% harga sewa per hari keterlambatan
    data[idx].denda = telat * (data[idx].hargaPerHari / 2);

    if (data[idx].denda > 0) {
        printf("Kamera terlambat %d hari.\n", telat);
        printf("Denda: %d hari x Rp%d = Rp%d\n",
               telat, data[idx].hargaPerHari / 2, data[idx].denda);
        do {
            printf("Uang pembayaran denda: ");
            scanf("%d", &bayar);
            if (bayar < data[idx].denda) {
                printf("Uang kurang!\n");
            }
        } while (bayar < data[idx].denda);
        printf("Denda lunas. Kembalian: Rp%d\n", bayar - data[idx].denda);
    } else {
        printf("Tepat waktu, tidak ada denda.\n");
    }

    data[idx].status = 0;
    data[idx].ktpDitahan = 0;

    printf("\n==========================================\n");
    printf("          BUKTI PENGEMBALIAN\n");
    printf("==========================================\n");
    printf("No. Transaksi : %d\n", data[idx].id);
    printf("Nama penyewa  : %s\n", data[idx].penyewa);
    printf("Kamera        : %s\n", data[idx].kamera);
    printf("Terlambat     : %d hari\n", telat);
    printf("Denda         : Rp%d\n", data[idx].denda);
    printf("KTP (%s) : DIKEMBALIKAN\n", data[idx].noKtp);
    printf("==========================================\n");
    printf("Terima kasih sudah menyewa!\n");
}

void tampilRental() {
    int i;
    char ket[20];

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }

    printf("\n%-4s %-12s %-12s %-5s %-9s %-9s %-8s %-10s\n",
           "ID", "Penyewa", "Kamera", "Hari", "Harga/hr", "Total", "Denda", "Status");
    printf("----------------------------------------------------------------------------\n");
    for (i = 0; i < jumlah; i++) {
        if (data[i].status == 1) {
            strcpy(ket, "Disewa");
        } else if (data[i].status == 2) {
            strcpy(ket, "Menunggu");
        } else {
            strcpy(ket, "Kembali");
        }
        printf("%-4d %-12s %-12s %-5d %-9d %-9d %-8d %-10s\n",
               data[i].id, data[i].penyewa, data[i].kamera,
               data[i].hari, data[i].hargaPerHari, data[i].total,
               data[i].denda, ket);
    }
    printf("----------------------------------------------------------------------------\n");
    printf("Total data: %d\n", jumlah);
}

// BAGIAN Akbar (sort + search)
// Petunjuk: tampilkan hasil dengan tampilRental() / format tabel yang sama.
// Status: 0 = Kembali, 1 = Disewa, 2 = Menunggu diambil
void urutkanTotal() {
        struct Rental asli[MAX];
    struct Rental temp;
    int i, j, pilihan, c;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }

    printf("Urutkan total (1 = Terkecil, 2 = Terbesar): ");
    if (scanf("%d", &pilihan) != 1) {
        pilihan = 0;
    }
    while ((c = getchar()) != '\n' && c != EOF);   // bersihkan sisa input

    if (pilihan != 1 && pilihan != 2) {
        printf("Pilihan tidak valid.\n");
        return;
    }

    // simpan urutan asli
    for (i = 0; i < jumlah; i++) {
        asli[i] = data[i];
    }

    // bubble sort berdasarkan total biaya
    for (i = 0; i < jumlah - 1; i++) {
        for (j = 0; j < jumlah - 1 - i; j++) {
            if ((pilihan == 1 && data[j].total > data[j + 1].total) ||
                (pilihan == 2 && data[j].total < data[j + 1].total)) {
                temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }

    tampilRental();

    // kembalikan ke urutan asli
    for (i = 0; i < jumlah; i++) {
        data[i] = asli[i];
    }

}

void cariPenyewa() {
     struct Rental asli[MAX];
    char cari[50], nama[50];
    int i, j, c;
    int ketemu = 0;
    int total = jumlah;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }

    printf("Nama penyewa yang dicari: ");
    scanf("%49s", cari);
    while ((c = getchar()) != '\n' && c != EOF);   // bersihkan sisa input

    // ubah ke huruf kecil
    for (j = 0; cari[j] != '\0'; j++) {
        if (cari[j] >= 'A' && cari[j] <= 'Z') cari[j] += 32;
    }

    // simpan data asli
    for (i = 0; i < total; i++) {
        asli[i] = data[i];
    }

    // sequential search, hasil yang cocok dikumpulkan di depan
    for (i = 0; i < total; i++) {
        strcpy(nama, asli[i].penyewa);
        for (j = 0; nama[j] != '\0'; j++) {
            if (nama[j] >= 'A' && nama[j] <= 'Z') nama[j] += 32;
        }
        if (strstr(nama, cari) != NULL) {
            data[ketemu] = asli[i];
            ketemu++;
        }
    }

    if (ketemu == 0) {
        printf("Penyewa tidak ditemukan.\n");
    } else {
        jumlah = ketemu;
        tampilRental();   // "Total data" = jumlah hasil pencarian
    }

    // kembalikan data asli
    for (i = 0; i < total; i++) {
        data[i] = asli[i];
    }
    jumlah = total;
}

// BAGIAN Benaya (update + delete)
// field baru di struct Rental -> noKtp, ktpDitahan, denda.
// Data dengan status 1 atau 2 masih berjalan (KTP masih ditahan).
//Bagian Benaya.
void ubahRental() {
    int id, i, idx = -1, pilih, tambah, biaya, bayar;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }

    tampilRental();
    printf("Masukkan ID penyewaan yang diubah: ");
    if (scanf("%d", &id) != 1) {
        printf("Input tidak valid.\n");
        { int c; while ((c = getchar()) != '\n' && c != EOF); }
        return;
    }
    for (i = 0; i < jumlah; i++) {
        if (data[i].id == id) {
            idx = i;
        }
    }

    if (idx == -1) {
        printf("Data tidak ditemukan.\n");
        return;
    }
    if (data[idx].status == 0) {
        printf("Penyewaan sudah selesai, data tidak bisa diubah.\n");
        return;
    }

    printf("\n1. Ubah nama penyewa\n");
    printf("2. Ubah nomor KTP\n");
    printf("3. Perpanjang sewa\n");
    printf("Pilih: ");
    scanf("%d", &pilih);

    if (pilih == 1) {
        printf("Nama penyewa baru : ");
        scanf("%49s", data[idx].penyewa);
        printf("Nama penyewa berhasil diubah.\n");
    } else if (pilih == 2) {
        printf("Nomor KTP baru    : ");
        scanf("%19s", data[idx].noKtp);
        printf("Nomor KTP berhasil diubah.\n");
    } else if (pilih == 3) {
        if (data[idx].status != 1) {
            printf("Perpanjangan hanya bisa untuk kamera yang sudah diambil.\n");
            return;
        }
        printf("Tambah berapa hari: ");
        scanf("%d", &tambah);
        if (tambah <= 0) {
            printf("Jumlah hari tidak valid.\n");
            return;
        }
        biaya = tambah * data[idx].hargaPerHari;
        printf("Biaya tambahan    : Rp%d\n", biaya);
        do {
            printf("Uang pembayaran (0 = batal): ");
            scanf("%d", &bayar);
            if (bayar == 0) {
                printf("Perpanjangan dibatalkan.\n");
                return;
            }
            if (bayar < biaya) {
                printf("Uang kurang!\n");
            }
        } while (bayar < biaya);

        data[idx].hari = data[idx].hari + tambah;
        data[idx].total = data[idx].total + biaya;
        printf("Sewa diperpanjang menjadi %d hari. Kembalian: Rp%d\n",
               data[idx].hari, bayar - biaya);
    } else {
        printf("Pilihan tidak valid.\n");
    }
}

//Bagian Benaya.
void hapusRental() {
    int id, i, idx = -1, yakin;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }

    tampilRental();
    printf("Masukkan ID penyewaan yang dihapus: ");
    if (scanf("%d", &id) != 1) {
        printf("Input tidak valid.\n");
        { int c; while ((c = getchar()) != '\n' && c != EOF); }
        return;
    }
    for (i = 0; i < jumlah; i++) {
        if (data[i].id == id) {
            idx = i;
        }
    }

    if (idx == -1) {
        printf("Data tidak ditemukan.\n");
        return;
    }
    // data yang masih berjalan (KTP masih ditahan) tidak boleh dihapus
    if (data[idx].status != 0) {
        printf("Penyewaan masih berjalan, selesaikan pengembalian dulu.\n");
        return;
    }

    printf("Yakin hapus data %s - %s? (1 = Ya, 0 = Tidak): ",
           data[idx].penyewa, data[idx].kamera);
    scanf("%d", &yakin);
    if (yakin != 1) {
        printf("Penghapusan dibatalkan.\n");
        return;
    }

    for (i = idx; i < jumlah - 1; i++) {
        data[i] = data[i + 1];
    }
    jumlah--;
    printf("Data berhasil dihapus.\n");
}

// ini jangan diubah ges
//Bagian Benaya.
int main() {
    int pilih;
    bacaFile();
    do {
        printf("\n=== RENTAL KAMERA ===\n");
        printf("1. Tambah penyewaan\n");
        printf("2. Lihat semua penyewaan\n");
        printf("3. Ubah penyewaan\n");
        printf("4. Hapus penyewaan\n");
        printf("5. Urutkan berdasarkan total biaya\n");
        printf("6. Cari berdasarkan nama penyewa\n");
        printf("7. Pengambilan kamera\n");
        printf("8. Pengembalian kamera (denda)\n");
        printf("0. Simpan dan keluar\n");
        printf("Pilih: ");
        scanf("%d", &pilih);

        switch (pilih) {
            case 1: tambahRental(); break;
            case 2: tampilRental(); break;
            case 3: ubahRental(); break;
            case 4: hapusRental(); break;
            case 5: urutkanTotal(); break;
            case 6: cariPenyewa(); break;
            case 7: ambilKamera(); break;
            case 8: kembalikanKamera(); break;
            case 0: simpanFile(); printf("Sampai jumpa!\n"); break;
            default: printf("Pilihan tidak valid.\n");
        }
    } while (pilih != 0);

    return 0;
}