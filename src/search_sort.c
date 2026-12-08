#include <stdio.h>
#include <string.h>
#include "../include/gym_services.h"

//Seq search id member
int cari_member_by_id(const MemberGym daftar_member[], int jumlah_member, const char target_id[]){
  for (int i = 0; i < jumlah_member; i++){

    if (strcmp(daftar_member[i].id_member, target_id) == 0){
      return i;
    }
  }
  return -1;
}

//bubble sort urut sesi by kalori
void urutkan_sesi_by_kalori(SesiLatihan daftar_sesi[], int jumlah_sesi){
  for (int i = 0; i < jumlah_sesi - 1; i++){
    for (int j = 0; j < jumlah_sesi - 1 - i; j++){

      if (daftar_sesi[j].kalori_terbakar < daftar_sesi[j + 1].kalori_terbakar){
        SesiLatihan temp = daftar_sesi[j];
        daftar_sesi[j] = daftar_sesi[j + 1];
        daftar_sesi[j + 1] = temp; 
      }

    }

  }

}