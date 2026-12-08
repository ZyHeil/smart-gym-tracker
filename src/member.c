#include <stdio.h>
#include <string.h>
#include "../include/gym_types.h"
#include "../include/gym_services.h"

//membersihkan sisa input enter
void bersihkan_buffer_member(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

//kategori BMI
const char* dapatkan_kategori_bmi(double bmi) {
    if (bmi < 18.5) return "Underweight";
    else if (bmi < 25.0) return "Normal";
    else if (bmi < 30.0) return "Overweight";
    else return "Obese";
}

//nama tipe membership
const char* dapatkan_nama_membership(TipeMembership tipe) {
    switch (tipe) {
        case MEMBERSHIP_BASIC:   return "BASIC";
        case MEMBERSHIP_PREMIUM: return "PREMIUM";
        case MEMBERSHIP_VIP:     return "VIP";
        default:                 return "UNKNOWN";
    }
}

//fungsi hitung BMI
double hitung_bmi(double berat_kg, double tinggi_cm) {
    if (tinggi_cm <= 0.0 || berat_kg <= 0.0) return 0.0;
    double tinggi_m = tinggi_cm / 100.0;
    return berat_kg / (tinggi_m * tinggi_m);
}

//fungsi input member baru & validasi fisik
void input_member_baru(MemberGym daftar_member[], int *jumlah_member) {
    if (jumlah_member == NULL) return;
    if (*jumlah_member >= MAX_MEMBER) {
        printf("\n[ERROR] Kapasitas member penuh (Maksimal %d)!\n", MAX_MEMBER);
        return;
    }

    MemberGym m;
    int pilihan;

    printf("\n========================================\n");
    printf("        REGISTRASI MEMBER BARU          \n");
    printf("========================================\n");

    while (1) {
        printf("Masukkan ID Member (contoh: M008): ");
        scanf("%9s", m.id_member);
        bersihkan_buffer_member();
        if (cari_member_by_id(daftar_member, *jumlah_member, m.id_member) != -1) {
            printf("[!] ID Member %s sudah terdaftar! Gunakan ID lain.\n", m.id_member);
        } 
        else {
            break;
        }
    }   

    printf("Masukkan Nama Lengkap: ");
    if (fgets(m.nama, sizeof(m.nama), stdin) != NULL) {
        m.nama[strcspn(m.nama, "\n")] = '\0';
    }

    do {
        printf("Masukkan Usia (10 - 100 tahun): ");
        if (scanf("%d", &m.usia) != 1 || m.usia < 10 || m.usia > 100) {
            printf("[!] Input tidak valid. Coba lagi.\n");
            bersihkan_buffer_member();
            m.usia = -1;
        }
    } while (m.usia == -1);

    do {
        printf("Masukkan Berat Badan (20.0 - 300.0 kg): ");
        if (scanf("%lf", &m.berat_kg) != 1 || m.berat_kg < 20.0 || m.berat_kg > 300.0) {
            printf("[!] Input tidak valid. Coba lagi.\n");
            bersihkan_buffer_member();
            m.berat_kg = -1.0;
        }
    } while (m.berat_kg == -1.0);

    do {
        printf("Masukkan Tinggi Badan (50.0 - 250.0 cm): ");
        if (scanf("%lf", &m.tinggi_cm) != 1 || m.tinggi_cm < 50.0 || m.tinggi_cm > 250.0) {
            printf("[!] Input tidak valid. Coba lagi.\n");
            bersihkan_buffer_member();
            m.tinggi_cm = -1.0;
        }
    } while (m.tinggi_cm == -1.0);

    do {
        printf("Pilih Tipe Membership (0: BASIC, 1: PREMIUM, 2: VIP): ");
        if (scanf("%d", &pilihan) != 1 || pilihan < 0 || pilihan > 2) {
            printf("[!] Pilihan membership tidak valid.\n");
            bersihkan_buffer_member();
            pilihan = -1;
        }
    } while (pilihan == -1);

    m.tipe_member = (TipeMembership)pilihan;
    m.bmi = hitung_bmi(m.berat_kg, m.tinggi_cm);

    daftar_member[*jumlah_member] = m;
    (*jumlah_member)++;

    printf("\n[SUCCESS] Member %s (%s) berhasil terdaftar!\n", m.nama, m.id_member);
    printf("Skor BMI: %.2f (%s)\n", m.bmi, dapatkan_kategori_bmi(m.bmi));
}

//fungsi pembaruan data fisik
int update_fisik_member(MemberGym *member, double berat_baru, double tinggi_baru) {
    if (member == NULL) {
        printf("\n[ERROR] Pointer member bernilai NULL!\n");
        return 0;
    }

    if (berat_baru < 20.0 || berat_baru > 300.0 || tinggi_baru < 50.0 || tinggi_baru > 250.0) {
        printf("\n[ERROR] Data fisik baru di luar rentang valid!\n");
        return 0;
    }

    member->berat_kg = berat_baru;
    member->tinggi_cm = tinggi_baru;
    member->bmi = hitung_bmi(member->berat_kg, member->tinggi_cm);

    return 1;
}

//fungsi tampilkan tabel semua member
void tampilkan_semua_member(const MemberGym daftar_member[], int jumlah_member) {
    if (jumlah_member == 0) {
        printf("\n[INFO] Belum ada data member yang terdaftar.\n");
        return;
    }

    printf("\n====================================================================================================\n");
    printf("                                  DAFTAR MEMBER GYM TERDAFTAR                                       \n");
    printf("====================================================================================================\n");
    printf("| %-3s | %-6s | %-20s | %-4s | %-8s | %-9s | %-6s | %-11s | %-8s |\n",
           "No", "ID", "Nama Member", "Usia", "Berat(kg)", "Tinggi(cm)", "BMI", "Kategori", "Status");
    printf("----------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < jumlah_member; i++) {
        printf("| %-3d | %-6s | %-20s | %-4d | %-8.1f | %-9.1f | %-6.2f | %-11s | %-8s |\n",
               i + 1,
               daftar_member[i].id_member,
               daftar_member[i].nama,
               daftar_member[i].usia,
               daftar_member[i].berat_kg,
               daftar_member[i].tinggi_cm,
               daftar_member[i].bmi,
               dapatkan_kategori_bmi(daftar_member[i].bmi),
               dapatkan_nama_membership(daftar_member[i].tipe_member));
    }
    printf("====================================================================================================\n");
    printf("Total Member Terdaftar: %d orang\n", jumlah_member);
}