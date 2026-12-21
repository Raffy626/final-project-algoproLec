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
void simpanFile() {
    FILE *f = fopen("data.txt", "w");
    if (f == NULL) {
        printf("Gagal menyimpan file.\n");
        return;
    }
    for (int i = 0; i < jumlah; i++) {
        fprintf(f, "%d %s %s %d %d %d %d\n",
                data[i].id, data[i].penyewa, data[i].kamera,
                data[i].hari, data[i].hargaPerHari,
                data[i].total, data[i].status);
    }
    fclose(f);
}

void bacaFile() {
    FILE *f = fopen("data.txt", "r");
    if (f == NULL) return;
    jumlah = 0;
    while (jumlah < MAX && fscanf(f, "%d %49s %49s %d %d %d %d",
           &data[jumlah].id, data[jumlah].penyewa, data[jumlah].kamera,
           &data[jumlah].hari, &data[jumlah].hargaPerHari,
           &data[jumlah].total, &data[jumlah].status) == 7) {
        jumlah++;
    }
    fclose(f);
    idBerikut = (jumlah > 0) ? data[jumlah - 1].id + 1 : 1;
}

void tambahRental() {
    int i;
    char kameraBaru[50];

    if (jumlah >= MAX) {
        printf("Data penuh!\n");
        return;
    }

    printf("Nama penyewa      : ");
    scanf("%s", data[jumlah].penyewa);
    printf("Nama kamera       : ");
    scanf("%s", kameraBaru);

    for (i = 0; i < jumlah; i++) {
        if (strcmp(data[i].kamera, kameraBaru) == 0 && data[i].status == 1) {
            printf("Kamera %s sedang disewa!\n", kameraBaru);
            return;
        }
    }

    strcpy(data[jumlah].kamera, kameraBaru);
    printf("Lama sewa (hari)  : ");
    scanf("%d", &data[jumlah].hari);
    printf("Harga per hari    : ");
    scanf("%d", &data[jumlah].hargaPerHari);

    data[jumlah].total = data[jumlah].hari * data[jumlah].hargaPerHari;
    data[jumlah].status = 1;
    data[jumlah].id = idBerikut;
    idBerikut++;
    jumlah++;

    printf("Penyewaan berhasil dicatat!\n");
}

void tampilRental() {
    int i;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }

    printf("\n%-4s %-12s %-12s %-5s %-9s %-9s %-10s\n",
           "ID", "Penyewa", "Kamera", "Hari", "Harga/hr", "Total", "Status");
    printf("----------------------------------------------------------------\n");
    for (i = 0; i < jumlah; i++) {
        printf("%-4d %-12s %-12s %-5d %-9d %-9d %-10s\n",
               data[i].id, data[i].penyewa, data[i].kamera,
               data[i].hari, data[i].hargaPerHari, data[i].total,
               data[i].status == 1 ? "Disewa" : "Kembali");
    }
    printf("----------------------------------------------------------------\n");
    printf("Total data: %d\n", jumlah);
}

// BAGIAN Angel (file processing)
void simpanFile() {
}

void bacaFile() {
}

// BAGIAN Akbar (sort + search)
void urutkanTotal() {
}

void cariPenyewa() {
}

// BAGIAN Benaya (update + delete)
void ubahRental() {
}

void hapusRental() {
}

// MENU UTAMA (jangan diubah)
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
            case 0: simpanFile(); printf("Sampai jumpa!\n"); break;
            default: printf("Pilihan tidak valid.\n");
        }
    } while (pilih != 0);

    return 0;
}
