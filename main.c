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

    data[jumlah].status = 2;       // lunas, menunggu kamera diambil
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
}

void cariPenyewa() {
}

// BAGIAN Benaya (update + delete)
// field baru di struct Rental -> noKtp, ktpDitahan, denda.
// Data dengan status 1 atau 2 masih berjalan (KTP masih ditahan).
void ubahRental() {
}

void hapusRental() {
}

// ini jangan diubah ges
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