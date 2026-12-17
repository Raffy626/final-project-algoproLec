#include <stdio.h>
#include <string.h>
#define MAX 100

struct Booking {
    int id;
    char nama[50];
    char film[50];
    int kursi;
    int harga;
};

struct Booking data[MAX];
int jumlah = 0;
int idBerikut = 1;

void tambahBooking();
void tampilBooking();
void simpanFile();
void bacaFile();
void urutkanHarga();
void cariNama();
void ubahBooking();
void hapusBooking();

void tambahBooking() {
    int i;
    int kursiBaru;
    char filmBaru[50];

    if (jumlah >= MAX) {
        printf("Data penuh!\n");
        return;
    }

    printf("Nama pemesan : ");
    scanf("%s", data[jumlah].nama);
    printf("Judul film   : ");
    scanf("%s", filmBaru);
    printf("Nomor kursi  : ");
    scanf("%d", &kursiBaru);

    for (i = 0; i < jumlah; i++) {
        if (strcmp(data[i].film, filmBaru) == 0 && data[i].kursi == kursiBaru) {
            printf("Kursi %d untuk film %s sudah dipesan!\n", kursiBaru, filmBaru);
            return;
        }
    }

    strcpy(data[jumlah].film, filmBaru);
    data[jumlah].kursi = kursiBaru;
    printf("Harga        : ");
    scanf("%d", &data[jumlah].harga);

    data[jumlah].id = idBerikut;
    idBerikut++;
    jumlah++;

    printf("Booking berhasil ditambahkan!\n");
}

void tampilBooking() {
    int i;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }

    printf("\n%-4s %-15s %-15s %-6s %-8s\n", "ID", "Nama", "Film", "Kursi", "Harga");
    printf("--------------------------------------------------\n");
    for (i = 0; i < jumlah; i++) {
        printf("%-4d %-15s %-15s %-6d %-8d\n",
               data[i].id, data[i].nama, data[i].film,
               data[i].kursi, data[i].harga);
    }
    printf("--------------------------------------------------\n");
    printf("Total data: %d\n", jumlah);
}

// BAGIAN Angel (file processing)
void simpanFile() {
}

void bacaFile() {
}

// BAGIAN Akbar 3 (sort + search)
void urutkanHarga() {
}

void cariNama() {
}

// BAGIAN Benaya 4 (update + delete)
void ubahBooking() {
}

void hapusBooking() {
}

// bagian main jangan diubah
int main() {
    int pilih;
    bacaFile();
    do {
        printf("\n=== MINI CINEMA ===\n");
        printf("1. Tambah booking\n");
        printf("2. Lihat semua booking\n");
        printf("3. Ubah booking\n");
        printf("4. Hapus booking\n");
        printf("5. Urutkan berdasarkan harga\n");
        printf("6. Cari berdasarkan nama\n");
        printf("0. Simpan dan keluar\n");
        printf("Pilih: ");
        scanf("%d", &pilih);

        switch (pilih) {
            case 1: tambahBooking(); break;
            case 2: tampilBooking(); break;
            case 3: ubahBooking(); break;
            case 4: hapusBooking(); break;
            case 5: urutkanHarga(); break;
            case 6: cariNama(); break;
            case 0: simpanFile(); printf("Sampai jumpa!\n"); break;
            default: printf("Pilihan tidak valid.\n");
        }
    } while (pilih != 0);

    return 0;
}