#include <stdio.h>
#include <string.h>
#include "../include/gym_services.h"

// Simpan data ram ke csv saat close program
int simpan_data_ke_file(const MemberGym daftar_member[], int jumlah_member, const char *nama_file)
{

  FILE *file = fopen(nama_file, "w");
  if (file == NULL)
  {
    return 0; // File gagal dibuka
  }

  // header kolom csv
  fprintf(file, "id_member,nama,usia,berat_kg,tinggi_cm,bmi,tipe_member\n");

  for (int i = 0; i < jumlah_member; i++)
  {
    fprintf(file, "%s,%s,%d,%.2f,%.2lf,%.2lf,%d\n",
            daftar_member[i].id_member,
            daftar_member[i].nama,
            daftar_member[i].usia,
            daftar_member[i].berat_kg,
            daftar_member[i].tinggi_cm,
            daftar_member[i].bmi,
            (int)daftar_member[i].tipe_member);
  }

  fclose(file);
  return 1; // Berhasil simpan
}

// simpan data sesi
int simpan_sesi_ke_file(const SesiLatihan daftar_sesi[], int jumlah_sesi, const char *nama_file)
{
  FILE *file = fopen(nama_file, "w");
  if (file == NULL)
  {
    return 0;
  }

  // Header kolom CSV
  fprintf(file, "id_sesi,id_member,id_trainer,tanggal,durasi_menit,kalori_terbakar\n");

  for (int i = 0; i < jumlah_sesi; i++)
  {
    fprintf(file, "%d,%s,%s,%s,%d,%.2lf\n",
            daftar_sesi[i].id_sesi,
            daftar_sesi[i].id_member,
            daftar_sesi[i].id_trainer,
            daftar_sesi[i].tanggal,
            daftar_sesi[i].durasi_menit,
            daftar_sesi[i].kalori_terbakar);
  }

  fclose(file);
  return 1;
}

// Membaca data csv saat program dibuka
int baca_data_dari_file(MemberGym daftar_member[], int *jumlah_member, const char *nama_file)
{

  FILE *file = fopen(nama_file, "r");

  if (file == NULL)
  {
    *jumlah_member = 0;
    return 0;
  }

  char buffer[256];
  int count = 0;

  // skip baris pertama/header csv
  if (fgets(buffer, sizeof(buffer), file) == NULL)
  {
    fclose(file);
    *jumlah_member = 0;
    return 0; // file kosong cok
  }

  while (fgets(buffer, sizeof(buffer), file) != NULL && count < MAX_MEMBER)
  {
    MemberGym m;
    int tipe_init;

    // membaca isi file
    int terbaca = sscanf(buffer, "%[^,],%[^,],%d,%lf,%lf,%lf,%d",
                         m.id_member,
                         m.nama,
                         &m.usia,
                         &m.berat_kg,
                         &m.tinggi_cm,
                         &m.bmi,
                         &tipe_init);

    if (terbaca == 7)
    {
      m.tipe_member = (TipeMembership)tipe_init;
      daftar_member[count] = m;
      count++;
    }
  }

  *jumlah_member = count;
  fclose(file);

  return 1; // berhasil memuat data
}

// baca data sesi setelah dibuka
int baca_sesi_dari_file(SesiLatihan daftar_sesi[], int *jumlah_sesi, const char *nama_file)
{
  FILE *file = fopen(nama_file, "r");
  if (file == NULL)
  {
    *jumlah_sesi = 0;
    return 0;
  }

  char buffer[256];
  int count = 0;

  // skips baris pertama
  if (fgets(buffer, sizeof(buffer), file) == NULL)
  {
    fclose(file);
    *jumlah_sesi = 0;
    return 0;
  }

  while (fgets(buffer, sizeof(buffer), file) != NULL && count < MAX_SESI)
  {
    SesiLatihan s;
    int terbaca = sscanf(buffer, "%d,%[^,],%[^,],%[^,],%d,%lf",
                         &s.id_sesi,
                         s.id_member,
                         s.id_trainer,
                         s.tanggal,
                         &s.durasi_menit,
                         &s.kalori_terbakar);

    if (terbaca == 6)
    {
      daftar_sesi[count] = s;
      count++;
    }
  }

  *jumlah_sesi = count;
  fclose(file);
  return 1;
}

// Baca trainer dari file
int baca_trainer_dari_file(PersonalTrainer daftar_trainer[], int *jumlah_trainer, const char *nama_file)
{
  FILE *file = fopen(nama_file, "r");
  if (file == NULL)
  {
    *jumlah_trainer = 0;
    return 0;
  }

  char buffer[256];
  int count = 0;
  if (fgets(buffer, sizeof(buffer), file) == NULL)
  {
    fclose(file);
    *jumlah_trainer = 0;
    return 0;
  }

  while (fgets(buffer, sizeof(buffer), file) != NULL && count < MAX_TRAINER)
  {
    PersonalTrainer pt;
    int status_init;
    if (sscanf(buffer, "%9[^,],%99[^,],%99[^,],%d",
               pt.id_trainer, pt.nama, pt.spesialisasi, &status_init) == 4)
    {
      pt.status = (StatusTrainer)status_init;
      daftar_trainer[count++] = pt;
    }
  }
  *jumlah_trainer = count;
  fclose(file);
  return 1;
}