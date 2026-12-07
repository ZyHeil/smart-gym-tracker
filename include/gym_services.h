#ifndef GYM_SERVICES_H
#define GYM_SERVICES_H
#include "gym_types.h"


/* ==Fungsi-fungsi untuk layanan member dan trainer== */

//Hitung BMI (kg dan cm)
double hitung_bmi(double berat_kg, double tinggi_cm);

//Daftar member baru ke memori
void input_member_baru(MemberGym daftar_member[], int *jumlah_member);

//tampil tabel seluruh data member
void tampilkan_semua_member(const MemberGym daftar_member[], int jumlah_member);

//update data fisik member di ram (wow pointer)
int update_fisik_member(MemberGym *member, double berat_baru, double tinggi_baru);



/* ==Fungsi-fungsi untuk layanan sesi== */

//catat sesi latihan
void input_sesi_latihan(SesiLatihan daftar_sesi[], int *jumlah_sesi);

//menampilkan seluruh riwayat sesi latihan 
void tampilkan_semua_sesi(const SesiLatihan daftar_sesi[], int jumlah_sesi);

//Rekap total Kalori
double hitung_total_kalori_rekursif(const SesiLatihan daftar_sesi[], int index);



/* ==Fungsi-fungsi untuk file handling== */

//Seq search id member
int cari_member_by_id(const MemberGym daftar_member[], int jumlah_member, const char target_id[]);

//bubble sort urut sesi by kalori
void urutkan_sesi_by_kalori(SesiLatihan daftar_sesi[], int jumlah_sesi);

//Simpan data dari ram ke csv
int simpan_data_ke_file(const MemberGym daftar_member[], int jumlah_member, const char *nama_file);

//membaca data file saat buka
int baca_data_dari_file(MemberGym daftar_member[], int *jumlah_member, const char *nama_file);


#endif 