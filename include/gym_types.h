#ifndef GYM_TYPES_H 
#define GYM_TYPES_H

//Batas Maksimum Kapasitas Memory
#define MAX_MEMBER 100
#define MAX_TRAINER 50
#define MAX_SESI 200
#define MAX_STRING 100

/* ==Deklarasi Enumerasi== */   

//Buat tipe membership
typedef enum {
  MEMBERSHIP_BASIC,
  MEMBERSHIP_PREMIUM,
  MEMBERSHIP_VIP
} TipeMembership;

//Buat Kesediaan Trainer
typedef enum {
  TRAINER_AVAILABLE,
  TRAINER_BUSY
} StatusTrainer;

/* ==Deklarasi Struct== */

//Buat personal trainer
typedef struct {
  char id_trainer[MAX_STRING];
  char nama[MAX_STRING];
  char spesialisasi[MAX_STRING];
  StatusTrainer status;
} PersonalTrainer;

//Buat Member Gym
typedef struct {
  char id_member[MAX_STRING];
  char nama[MAX_STRING];
  int usia;
  double berat_kg;
  double tinggi_cm;
  double bmi;
  TipeMembership tipe_member;
} MemberGym;


//Relasi antara trainer dan member
typedef struct 
{
  int id_sesi;
  char id_member[MAX_STRING];
  char id_trainer[MAX_STRING];
  char tanggal[MAX_STRING];
  int durasi_menit;
  double kalori_terbakar;
} SesiLatihan;













#endif