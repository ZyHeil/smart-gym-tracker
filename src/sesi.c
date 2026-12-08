#include <stdio.h>
#include <string.h>
#include "../include/gym_services.h"

void bersihkan_buffer_sesi(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Input sesi latihan
void input_sesi_latihan(SesiLatihan daftar_sesi[], int *jumlah_sesi) {
    if (daftar_sesi == NULL || jumlah_sesi == NULL) {
        printf("\n[ERROR] Parameter tidak valid\n");
        return;
    }

    if (*jumlah_sesi >= MAX_SESI) {
        printf("\n[WARNING] Kapasitas maksimum sesi latihan penuh\n");
        return;
    }

    int idx = *jumlah_sesi;
    SesiLatihan *sesi_baru = &daftar_sesi[idx];

    printf("\n======================================================\n");
    printf("                TRANSAKSI SESI LATIHAN                \n");
    printf("======================================================\n");

    // Auto generate ID Sesi (PK)
    sesi_baru->id_sesi = idx + 1;
    printf("ID Sesi: %d\n", sesi_baru->id_sesi);

    // Input ID Member
    do {
        printf("Masukkan ID Member: ");
        if (fgets(sesi_baru->id_member, MAX_STRING, stdin) != NULL) {
            sesi_baru->id_member[strcspn(sesi_baru->id_member, "\n")] = '\0';
        }
    } while (strlen(sesi_baru->id_member) == 0);

    // Input ID Trainer (FK)
    do {
        printf("Masukkan ID Trainer: ");
        if (fgets(sesi_baru->id_trainer, MAX_STRING, stdin) != NULL) {
            sesi_baru->id_trainer[strcspn(sesi_baru->id_trainer, "\n")] = '\0';
        }
    } while (strlen(sesi_baru->id_trainer) == 0);

    // Input Tanggal
    do {
        printf("Masukkan Tanggal (DD-MM-YYYY): ");
        if (fgets(sesi_baru->tanggal, MAX_STRING, stdin) != NULL) {
            sesi_baru->tanggal[strcspn(sesi_baru->tanggal, "\n")] = '\0';
        }
    } while (strlen(sesi_baru->tanggal) == 0);

    // Input Durasi 
    do {
        printf("Masukkan Durasi Latihan (menit): ");
        if (scanf("%d", &sesi_baru->durasi_menit) != 1 || sesi_baru->durasi_menit <= 0) {
            printf("[WARNING] Durasi harus berupa angka positif!\n");
            bersihkan_buffer_sesi();
            sesi_baru->durasi_menit = 0;
        }
    } while (sesi_baru->durasi_menit <= 0);
    bersihkan_buffer_sesi();

    // Input Estimasi Kalori Terbakar 
    do {
        printf("Masukkan Estimasi Kalori Terbakar (kcal): ");
        if (scanf("%lf", &sesi_baru->kalori_terbakar) != 1 || sesi_baru->kalori_terbakar < 0.0) {
            printf("[!] Kalori tidak valid!\n");
            bersihkan_buffer_sesi();
            sesi_baru->kalori_terbakar = -1.0;
        }
    } while (sesi_baru->kalori_terbakar < 0.0);
    bersihkan_buffer_sesi();

    // Jumlah sesi terdaftar
    (*jumlah_sesi)++;

    printf("\n[BERHASIL] Transaksi sesi latihan ID %d berhasil dicatat\n", sesi_baru->id_sesi);
}

double hitung_total_kalori_rekursif(const SesiLatihan daftar_sesi[], int index) {
    // BASE CASE: Berhenti saat index melebihi elemen pertama (index < 0) atau pointer NULL
    if (daftar_sesi == NULL || index < 0) {
        return 0.0;
    }

    // RECURSIVE CASE: Tambahkan kalori posisi saat ini dengan hasil elemen sebelumnya
    return daftar_sesi[index].kalori_terbakar + hitung_total_kalori_rekursif(daftar_sesi, index - 1);
}

void tampilkan_semua_sesi(const SesiLatihan daftar_sesi[], int jumlah_sesi) {
    if (daftar_sesi == NULL) {
        printf("\n[ERROR] Data sesi tidak dapat diakses!\n");
        return;
    }

    if (jumlah_sesi <= 0) {
        printf("\n======================================================\n");
        printf("          BELUM ADA RIWAYAT TRANSAKSI SESI            \n");
        printf("======================================================\n");
        return;
    }

    printf("\n=========================================================================================\n");
    printf("                           REKAPITULASI RIWAYAT SESI LATIHAN                             \n");
    printf("=========================================================================================\n");
    printf("| %-7s | %-12s | %-12s | %-12s | %-14s | %-15s |\n",
           "ID Sesi", "ID Member", "ID Trainer", "Tanggal", "Durasi(mn)", "Kalori (kcal)");
    printf("-----------------------------------------------------------------------------------------\n");

    for (int i = 0; i < jumlah_sesi; i++) {
        printf("| %-7d | %-12s | %-12s | %-12s | %-14d | %-15.2f |\n",
               daftar_sesi[i].id_sesi,
               daftar_sesi[i].id_member,
               daftar_sesi[i].id_trainer,
               daftar_sesi[i].tanggal,
               daftar_sesi[i].durasi_menit,
               daftar_sesi[i].kalori_terbakar);
    }

    printf("=========================================================================================\n");
    printf("Total transaksi sesi: %d sesi\n", jumlah_sesi);
}