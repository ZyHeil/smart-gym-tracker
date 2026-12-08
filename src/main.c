#include <stdio.h>
#include <string.h>
#include "../include/gym_services.h"
#include "../include/gym_types.h"

int main(){
  //Deklarasi variabel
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
    printf("7. Hitung Rekap Toral Kalori Member\n");
    printf("8. Simpan Data dan Close Program\n");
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
      if (jumlah_member == 0){
        printf("\n[!] Belum ada member yang terdaftar [!]\n");
        break;
      }

      printf("\nMasukkan ID member yang akan diupdate: ");
      scanf("%99s", target_id);

      idx = cari_member_by_id(daftar_member, jumlah_member, target_id);
      if (idx != -1){
        printf("Masukkan berat badan baru (kg): ");
        scanf("%lf", &berat_baru);
        printf("Masukkan tinggi badan baru (cm): ");
        scanf("%lf", &tinggi_baru);

        if (update_fisik_member(&daftar_member[idx], berat_baru, tinggi_baru)) {
          printf("\n[v] Data fisik member %s berhasil diupdate! [v]\n", daftar_member[idx].nama);
        }
      }
      else {
        printf("\n[!] Member dengan id %s tidak ditemukan [!]\n", target_id);
      }
      break;
    
    case 4:
      input_sesi_latihan(daftar_sesi, &jumlah_sesi);
      break;

    case 5:
      if (jumlah_member == 0){
        printf("\n[!] Belum ada data member untuk dicari [!]\n");
        break;
      }
      printf("\nMasukkan ID member yang dicari: ");
      scanf("%99s", target_id);

      idx = cari_member_by_id(daftar_member, jumlah_member, target_id);
      if (idx != -1){
        printf("\n[v] Data member ditemukan: [v]\n");
        printf("ID Member : %s\n", daftar_member[idx].id_member);
        printf("Nama      : %s\n", daftar_member[idx].nama);
        printf("Usia      : %d tahun\n", daftar_member[idx].usia);
        printf("BMI       : %.2lf\n", daftar_member[idx].bmi);
      }
      else {
        printf("\n[!] Member dengan ID %s tidak ditemukan.\n", target_id);
      }
      break;

    case 6:
      if (jumlah_member == 0){
        printf("\n[!] Belum ada riwayat sesi latihan untuk diurutkan.[!]\n");
      }
      else {
        urutkan_sesi_by_kalori(daftar_sesi, jumlah_member);
        tampilkan_semua_sesi(daftar_sesi, jumlah_sesi);
      }
      break;
    
    case 7:
      if (jumlah_sesi == 0){
        printf("\n[!] Belum ada riwayar sesi latihan [!]\n");
      }
      else {
        total_kalori = hitung_total_kalori_rekursif(daftar_sesi, jumlah_sesi - 1);
        printf("\n========================================================\n");
        printf(" Total akumulasi kalori terbakar (rekursif): %.2lf kcal \n", total_kalori);
        printf("\n========================================================\n");
      }
      break;

    case 0:
      simpan_data_ke_file(daftar_member, jumlah_member, "data/member.csv");
      printf("\n[v] Seluruh data berhasil disimpan!. Bye bye [v]\n");
      break;

    default:
      printf("\n[!] Piliha menu tidak valid (0-7). Silahkan coba lagi [!]\n");
      break;
    }
  } while (pilihan != 0);

  return 0;
}