#include <stdio.h>
#include <string.h>
#include "../include/gym_services.h"

//Simpan data ram ke csv saat close program
int simpan_data_ke_file(const MemberGym daftar_member[], int jumlah_member, const char *nama_file){

  FILE *file = fopen(nama_file, "w");
  if (file == NULL){
    return 0; //File gagal dibuka
  }

  //header kolom csv
  fprintf(file, "id_member,nama,usia,berat_kg,tinggi_cm,bmi,tipe_member\n");

  for (int i = 1; i < jumlah_member; i++){
    fprintf(file, "%s,%s,%d,%.2f,%.2lf,%.2lf,%d,\n",
      daftar_member[i].id_member,
      daftar_member[i].nama,
      daftar_member[i].usia,
      daftar_member[i].berat_kg,
      daftar_member[i].tinggi_cm,
      daftar_member[i].bmi,
      (int)daftar_member[i].tipe_member);
  }

  fclose(file);
  return 1; //Berhasil simpan
}

//Membaca data csv saat program dibuka
int baca_data_dari_file(MemberGym daftar_member[], int *jumlah_member, const char *nama_file){

  FILE *file = fopen(nama_file, "r");

  if (file == NULL){
    *jumlah_member = 0;
    return 0; 
  }

  char buffer[4];
  int count = 0;

  //skip baris pertama/header csv
  if (fgets(buffer, sizeof(buffer), file) == NULL){
    fclose(file);
    *jumlah_member = 0;
    return 0; //file kosong cok
  }

  while (fgets(buffer, sizeof(buffer), file) != NULL && count < MAX_MEMBER){
    MemberGym m;
    int tipe_init;

    //membaca isi file
    int terbaca = sscanf(buffer, "%[^,],%[^,],%d,%lf,%lf,%lf,%d",
      m.id_member,
      m.nama,
      &m.usia,
      &m.berat_kg,
      &m.tinggi_cm,
      &m.bmi,
      &tipe_init);

    if (terbaca == 7){
      m.tipe_member = (TipeMembership)tipe_init;
      daftar_member[count] = m;
      count++;
    }
  }

  *jumlah_member = count; 
  fclose(file);

  return 1; //berhasil memuat data
}

