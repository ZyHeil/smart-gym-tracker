#include <stdio.h>
#include <string.h>
#include "../include/gym_services.h"
#include "../include/gym_types.h"

int main(){
  //Deklarasi variabel
  PersonalTrainer daftar_trainer[MAX_TRAINER];
  int jumlah_trainer = 0;
  MemberGym daftar_member[MAX_MEMBER];
  int jumlah_member = 0;

  SesiLatihan daftar_sesi[MAX_SESI];
  int jumlah_sesi = 0;

  char target_id[MAX_STRING];

  int pilihan;
  double berat_baru;
  double tinggi_baru;
  int idx;
  double total_kalori;
  int c;

  baca_data_dari_file(daftar_member, &jumlah_member, "data/member.csv");
  baca_sesi_dari_file(daftar_sesi, &jumlah_sesi, "data/sesi.csv");
  baca_trainer_dari_file(daftar_trainer, &jumlah_trainer, "data/trainer.csv");

  do {
    printf("\n========================================================\n");
    printf("             SMART GYM PROGRESS TRACKER MENU            \n");
    printf("========================================================\n");
    printf("1. Registrasi Member Baru\n");
    printf("2. Tampilkan Daftar Semua Member\n");
    printf("3. Pembaruan Data Fisik Member\n");
    printf("4. Catat sesi latihan\n");
    printf("5. Pencarian Member dan Riwayat Sesi\n");
    printf("6. Urutkan Sesi By Kalori\n");
    printf("7. Hitung Rekap Total Kalori Member\n");
    printf("0. Simpan Data dan Close Program\n");
    printf("========================================================\n");
    printf("Pilih Menu (0-7): ");

    if (scanf("%d", &pilihan ) != 1) {
      printf("[!] Input harus berupa angka! [!]\n");
      while ((c = getchar()) != '\n' && c != EOF);
      pilihan = -1;
      continue;
    }  

    switch (pilihan)
    {
    case 1:
      input_member_baru(daftar_member, &jumlah_member);
      break;
    
    case 2:
      tampilkan_semua_member(daftar_member, jumlah_member);
      break;

    case 3:
      if (jumlah_member == 0) {
        printf("\n[!] Belum ada member yang terdaftar [!]\n");
        break;
      }

      printf("\nMasukkan ID member yang akan diupdate: ");
      scanf("%9s", target_id);
      while ((c = getchar()) != '\n' && c != EOF);

      idx = cari_member_by_id(daftar_member, jumlah_member, target_id);
      if (idx != -1) {
        
        printf("Masukkan berat badan baru (kg): ");
        if (scanf("%lf", &berat_baru) != 1) {
          printf("\n[!] Input berat badan harus berupa angka [!]\n");
          while ((c = getchar()) != '\n' && c != EOF);
          break;
        }

        
        printf("Masukkan tinggi badan baru (cm): ");
        if (scanf("%lf", &tinggi_baru) != 1) {
          printf("\n[!] Input tinggi badan harus berupa angka [!]\n");
          while ((c = getchar()) != '\n' && c != EOF);
          break;
        }

        if (update_fisik_member(&daftar_member[idx], berat_baru, tinggi_baru)) {
          printf("\n[v] Data fisik member %s berhasil diupdate! [v]\n", daftar_member[idx].nama);
          simpan_data_ke_file(daftar_member, jumlah_member, "data/member.csv");
        }
      } else {
        printf("\n[!] Member dengan id %s tidak ditemukan [!]\n", target_id);
      }
      break;
    
    case 4:
      input_sesi_latihan(daftar_sesi, &jumlah_sesi, daftar_member, jumlah_member, daftar_trainer, jumlah_trainer);
      simpan_sesi_ke_file(daftar_sesi, jumlah_sesi, "data/sesi.csv");
      break;

    case 5:
      if (jumlah_member == 0) {
        printf("\n[!] Belum ada data member untuk dicari [!]\n");
        break;
      }
      printf("\nMasukkan ID member yang dicari: ");
      scanf("%9s", target_id);
      while ((c = getchar()) != '\n' && c != EOF);

      idx = cari_member_by_id(daftar_member, jumlah_member, target_id);
      if (idx != -1) {
        printf("\n[v] Data member ditemukan: [v]\n");
        printf("ID Member : %s\n", daftar_member[idx].id_member);
        printf("Nama      : %s\n", daftar_member[idx].nama);
        printf("Usia      : %d tahun\n", daftar_member[idx].usia);
        printf("BMI       : %.2lf\n", daftar_member[idx].bmi);

        // Menampilkan riwayat sesi latihan member tersebut
        printf("\n--- Riwayat Sesi Latihan (%s) ---\n", daftar_member[idx].id_member);
        int ketemu_sesi = 0;
        for (int i = 0; i < jumlah_sesi; i++) {
          if (strcmp(daftar_sesi[i].id_member, target_id) == 0) {
            printf("ID Sesi: %d | Tanggal: %s | Trainer: %s | Durasi: %d mnt | Kalori: %.2lf kcal\n",
                   daftar_sesi[i].id_sesi,
                   daftar_sesi[i].tanggal,
                   daftar_sesi[i].id_trainer,
                   daftar_sesi[i].durasi_menit,
                   daftar_sesi[i].kalori_terbakar);
            ketemu_sesi++;
          }
        }
        if (ketemu_sesi == 0) {
          printf("Belum ada riwayat sesi untuk member ini.\n");
        }
      } else {
        printf("\n[!] Member dengan ID %s tidak ditemukan.\n", target_id);
      }
      break;

    case 6:
      if (jumlah_sesi == 0){
        printf("\n[!] Belum ada riwayat sesi latihan untuk diurutkan.[!]\n");
      }
      else {
        urutkan_sesi_by_kalori(daftar_sesi, jumlah_sesi);
        tampilkan_semua_sesi(daftar_sesi, jumlah_sesi);
      }
      break;
    
    case 7:
      if (jumlah_member == 0) {
        printf("\n[!] Belum ada data member terdaftar [!]\n");
        break;
      }
      if (jumlah_sesi == 0) {
        printf("\n[!] Belum ada riwayat sesi latihan [!]\n");
        break;
      }

      printf("\nMasukkan ID member untuk rekap kalori: ");
      scanf("%9s", target_id);
      while ((c = getchar()) != '\n' && c != EOF);

      idx = cari_member_by_id(daftar_member, jumlah_member, target_id);
      if (idx != -1) {
        total_kalori = hitung_total_kalori_rekursif(daftar_sesi, jumlah_sesi - 1, target_id);
        printf("\n========================================================\n");
        printf(" Member : %s (%s)\n", daftar_member[idx].nama, daftar_member[idx].id_member);
        printf(" Total akumulasi kalori terbakar (rekursif): %.2lf kcal\n", total_kalori);
        printf("========================================================\n");
      } else {
        printf("\n[!] Member dengan ID %s tidak ditemukan [!]\n", target_id);
      }
      break;

    case 0:
      simpan_data_ke_file(daftar_member, jumlah_member, "data/member.csv");
      simpan_sesi_ke_file(daftar_sesi, jumlah_sesi, "data/sesi.csv");
      printf("\n[v] Seluruh data berhasil disimpan!. Bye bye [v]\n");
      break;

    default:
      printf("\n[!] Pilihan menu tidak valid (0-7). Silahkan coba lagi [!]\n");
      break;
    }
  } while (pilihan != 0);

  return 0;
}