// PROGRAM SISTEM PEMESANAN TIKET BIOSKOP
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAKSIMAL_LIST_FILM 10
#define MAKSIMAL_PANJANG_NAMA_FILM 100
#define PANJANG_KURSI 10
#define LEBAR_KURSI 6

typedef struct
{
    char nama[100];
    char kursi[4];
} data_pemesan;

typedef struct
{
    char nama[MAKSIMAL_PANJANG_NAMA_FILM];
    int harga;
    char waktu_mulai[6];   // HH:MM
    char waktu_selesai[6]; // HH:MM
    char kursi[PANJANG_KURSI][LEBAR_KURSI][3];
    data_pemesan pemesan[PANJANG_KURSI * LEBAR_KURSI];
    int jumlah_pemesan;
} data_film;

void cetak_pembatas();
void cetak_header(char header[]);

int input_integer(const char *pesan, int *nilai);
int input_waktu(const char *pesan, char waktu[6]);
char *upper_case(const char teks[]);

void cetak_list_film(int jumlah_film, data_film film[]);
void inisialisasi_kursi(int jumlah_film, data_film film[], int indeks_target);
void petakan_kursi(int target, data_film film[]);
bool chek_kursi(char kursi[4], data_film film[], int target);

void tambah_film(int *jumlah_film, data_film film[]);
void hapus_film(int *jumlah_film, data_film film[]);
void pesan_tiket(int *jumlah_film, data_film film[]);
void riwayat_pemesanan(int *jumlah_film, data_film film[]);
void menu_utama(bool *status, int *jumlah_film, data_film film[]);

int main()
{
    bool status = true;                   // Jika false maka while menu_utama akan berhenti
    data_film film[MAKSIMAL_LIST_FILM] = {// Data Awal Film
                                          {"Ramayana - Director's Cut", 35000, "10:00", "13:30"},
                                          {"Hexed", 35000, "13:30", "15:30"},
                                          {"Godzilla Minus Zero", 40000, "15:30", "17:30"},
                                          {"The Beast", 35000, "17:30", "19:30"}};
    int jumlah_film = 4; // Jumlah Awal Film
    inisialisasi_kursi(jumlah_film, film, -1);

    while (status)
    {
        menu_utama(&status, &jumlah_film, film);
    }

    return 0;
}

void cetak_pembatas()
{
    printf("=========================================================================================\n");
}

void cetak_header(char header[]) // Menampilkan Header dengan rapi dan berada di tengah (center)
{
    int panjang_header = strlen(header);
    int banyak_pembatas = (89 - panjang_header) / 2; // Menghitung banyaknya pembatas yang dieperlukan pada masing masing sisi
    for (int i = 0; i < banyak_pembatas; i++)
    {
        printf(" ");
    };
    printf("%s", header);
    for (int i = 0; i < banyak_pembatas; i++)
    {
        printf(" ");
    };
    int sisa = 89 - (banyak_pembatas * 2 + panjang_header);
    for (int i = 0; i < sisa; i++)
    {
        printf(" "); // Melakukan printf(" ") jika panjangnya masih belum seharusnya
    };
    printf("\n");
}

int input_integer(const char *pesan, int *nilai) // Melakukan validasi input dari user (wajib integer)
{
    int valid;
    int c;
    do
    {
        printf("%-35s%s", pesan, ":");
        valid = scanf("%d", nilai); // valid akan bernilai 1 jika scanf nilai berhasil
        if (valid == EOF)
            return 0;

        if (valid != 1)
        {
            printf("Input tidak valid!\n");
            while ((c = getchar()) != '\n' && c != EOF)
                ; // Membuang buffer ketika scanf gagal membaca
        }
    } while (valid != 1);
    return 1;
}

int input_waktu(const char *pesan, char waktu[6]) // Melakukan validasi format waktu yang dimasukan
{
    int jam, menit;
    int c;
    char sisa;

    do
    {
        printf("%-30s : ", pesan);
        if (scanf("%5s", waktu) != 1)
        {
            printf("Input tidak valid!\n");
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            continue;
        }
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        if (sscanf(waktu, "%2d:%2d%c", &jam, &menit, &sisa) != 2 || strlen(waktu) != 5 || jam < 0 || jam > 23 || menit < 0 || menit > 59) // Melakukan validasi waktu
        {
            printf("Format waktu tidak valid! Gunakan HH:MM.\n");
        }
        else
        {
            return 1;
        }
    } while (true);
}

char *upper_case(const char teks[]) // Merubah string menjadi huruf kapital seluruhnya
{
    static char hasil[100];
    strncpy(hasil, teks, sizeof(hasil) - 1);
    hasil[sizeof(hasil) - 1] = '\0';

    for (int i = 0; hasil[i] != '\0'; i++)
    {
        hasil[i] = toupper((unsigned char)hasil[i]); // Mengubah perhuruf/char menjadi upper atau kapital
    }

    return hasil;
}

void cetak_list_film(int jumlah_film, data_film film[]) // Mencetak daftar film dalam bentuk tabel
{
    cetak_pembatas();
    printf("%-4s | %-50s | %-12s | %-15s\n",
           "No", "Nama Film", "Harga", "Waktu");
    cetak_pembatas();

    for (int i = 0; i < jumlah_film; i++)
    {
        printf("%-4d | %-50.50s | Rp. %-9d | %s - %s\n",
               i + 1,
               film[i].nama,
               film[i].harga,
               film[i].waktu_mulai,
               film[i].waktu_selesai);
    }
    cetak_pembatas();
}

void inisialisasi_kursi(int jumlah_film, data_film film[], int indeks_target) // Mengisi seluruh kode kursi dengan format HAA
{
    char kode[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    if (indeks_target >= 0 && indeks_target < jumlah_film) // Memiliki indeks target
    {
        film[indeks_target].jumlah_pemesan = 0;
        for (int i = 0; i < PANJANG_KURSI; i++)
        {
            for (int j = 0; j < LEBAR_KURSI; j++)
            {
                char kursi[4] = {kode[i], '\0'};
                char nomor[] = {'1' + j, '\0'}; //'1' akan otomatis bernilai 49, ASCII

                strcat(kursi, nomor); // Menggabungkan string dan menyimpannya di kursi
                strcpy(film[indeks_target].kursi[i][j], kursi);
            }
        }
    }
    else if (indeks_target == -1) // Melakukan inisialisasi kursi ke semua data film
    {
        for (int i = 0; i < jumlah_film; i++)
        {
            for (int j = 0; j < PANJANG_KURSI; j++)
            {
                for (int k = 0; k < LEBAR_KURSI; k++)
                {
                    char kursi[4] = {kode[j], '\0'};
                    char nomor[] = {'1' + k, '\0'}; //'1' akan otomatis bernilai 49, ASCII

                    strcat(kursi, nomor); // Menggabungkan string dan menyimpannya di kursi
                    strcpy(film[i].kursi[j][k], kursi);
                }
            }
            film[i].jumlah_pemesan = 0;
        }
    }
}

bool chek_kursi(char kursi[4], data_film film[], int target)
{
    for (int i = 0; i < film[target].jumlah_pemesan; i++) // Membandingkan seluruh data pemesan dengan data kursi yang dipesan
    {
        if (strcmp(kursi, film[target].pemesan[i].kursi) == 0) // Jika kursi sudah dipesan maka akan di kembalikan nilai true
        {
            return true;
        }
    }
    return false; // Jika kursi belum dipesan maka kembalikan nilai false
}

void petakan_kursi(int target, data_film film[]) // Melakukan print kode kursi dalam bentuk tabel
{
    for (int i = 0; i < PANJANG_KURSI; i++)
    {
        for (int j = 0; j < LEBAR_KURSI; j++)
        {
            bool sudah_dipesan = false;
            for (int k = 0; k < film[target].jumlah_pemesan; k++) // Looping pengecekan status kursi apakah sudah digunakan
            {
                if (strcmp(
                        film[target].kursi[i][j],
                        film[target].pemesan[k].kursi) == 0)
                {
                    sudah_dipesan = true;
                    break;
                }
            }
            if (sudah_dipesan)
            {
                printf("%-5s", "-"); // Jika kursi sudah dipesan maka akan ditulis "-"
            }
            else
            {
                printf("%-5s", film[target].kursi[i][j]);
            }
        }
        printf("\n");
    }
}

void tambah_film(int *jumlah_film, data_film film[]) // Menambahkan film kedalam array dengan kapasitas maksimal 10 film (sesuai define)
{
    int c;
    if (*jumlah_film >= MAKSIMAL_LIST_FILM)
    {
        printf("Kapasitas film sudah penuh!\n");
        return;
    }
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    data_film temp_film = {0}; // Menyimpan data film baru sementara
    do                         // Input nama
    {
        printf("%-35s%s", "Masukkan Nama Film", ":");
        fgets(temp_film.nama, sizeof(temp_film.nama), stdin);
        temp_film.nama[strcspn(temp_film.nama, "\n")] = '\0'; // Menghapus enter pada nama
        if (strlen(temp_film.nama) == 0)
        {
            printf("Nama film tidak boleh kosong!\n");
        }
    } while (strlen(temp_film.nama) == 0);

    do // Input Harga
    {
        if (!input_integer("Masukkan Harga (Tanpa Rp)", &temp_film.harga))
            return;

        if (temp_film.harga <= 0)
            printf("Harga harus lebih dari 0!\n");

    } while (temp_film.harga <= 0);

    // Input waktu
    if (!input_waktu("Masukkan Waktu Mulai (HH:MM)", temp_film.waktu_mulai))
        return;

    if (!input_waktu("Masukkan Waktu Selesai (HH:MM)", temp_film.waktu_selesai))
        return;

    film[*jumlah_film] = temp_film;
    inisialisasi_kursi(*jumlah_film + 1, film, *jumlah_film);
    (*jumlah_film)++;
    printf("Film berhasil ditambahkan ke dalam list!\n");
}

void hapus_film(int *jumlah_film, data_film film[]) // Menghapus film dalam array dengan menimpa array target dengan array setelahnya (menggeser ke kiri)
{
    int c;
    int target; // Target yang akan dihapus (pilihan -1)

    if (*jumlah_film == 0)
    {
        printf("Belum ada film!\n");
        return;
    }

    do
    {
        if (!input_integer("Masukkan Indeks Film", &target))
            return;

        target--;

        if (target < 0 || target >= *jumlah_film)
        {
            printf("Film tidak ditemukan! Silakan masukkan indeks yang valid.\n");
        }
    } while (target < 0 || target >= *jumlah_film);

    // Menimpa indeks yang dihapus dengan indeks setelahnya
    for (int i = target; i < *jumlah_film - 1; i++)
    {
        film[i] = film[i + 1];
    }

    (*jumlah_film)--;
    printf("Film berhasil dihapus!\n");
}

void pesan_tiket(int *jumlah_film, data_film film[]) // Memesan tiket suatu film
{
    int c;
    cetak_pembatas();
    cetak_header("PEMESANAN TIKET");
    cetak_pembatas();
    int pilihan;
    if (*jumlah_film == 0)
    {
        printf("Belum ada film!\n");
        return;
    }
    do
    {
        if (!input_integer("Masukkan Pilihan Film: ", &pilihan))
            return;

        if (pilihan < 1 || pilihan > *jumlah_film)
        {
            printf("Pilihan Tidak Valid!\n");
        }
    } while (pilihan < 1 || pilihan > *jumlah_film);

    pilihan--;
    system("cls");
    cetak_pembatas();
    cetak_header(upper_case(film[pilihan].nama));
    cetak_pembatas();
    petakan_kursi(pilihan, film);

    int jumlah_pemesan = film[pilihan].jumlah_pemesan;
    if (film[pilihan].jumlah_pemesan >= PANJANG_KURSI * LEBAR_KURSI)
    {
        printf("Seluruh kursi sudah dipesan!\n");
        return;
    }

    while ((c = getchar()) != '\n' && c != EOF)
        ;

    do // Melakukan input nama valid pemesan
    {
        printf("%-35s:", "Masukkan Nama Pemesan");

        fgets(film[pilihan].pemesan[jumlah_pemesan].nama, sizeof(film[pilihan].pemesan[jumlah_pemesan].nama), stdin);
        film[pilihan].pemesan[jumlah_pemesan].nama[strcspn(film[pilihan].pemesan[jumlah_pemesan].nama, "\n")] = '\0'; // Menghapus new line
        if (strlen(film[pilihan].pemesan[jumlah_pemesan].nama) == 0)
        {
            printf("%-35s:", "Nama Pemesan tidak boleh kosong!\n");
        }
    } while (strlen(film[pilihan].pemesan[jumlah_pemesan].nama) == 0);

    do // Melakukan input kursi secara valid
    {

        printf("%-35s:", "Masukkan Kursi");
        fgets(film[pilihan].pemesan[jumlah_pemesan].kursi, sizeof(film[pilihan].pemesan[jumlah_pemesan].kursi), stdin);
        film[pilihan].pemesan[jumlah_pemesan].kursi[strcspn(film[pilihan].pemesan[jumlah_pemesan].kursi, "\n")] = '\0';
        if (strlen(film[pilihan].pemesan[jumlah_pemesan].kursi) == 0)
        {
            printf("\r%-35s\n", "Kursi tidak boleh kosong!");
        }
        else if (chek_kursi(film[pilihan].pemesan[jumlah_pemesan].kursi, film, pilihan) == true)
        {
            printf("\r%-35s\n", "Kursi Sudah dipesan!");
        }
    } while (strlen(film[pilihan].pemesan[jumlah_pemesan].kursi) == 0 || chek_kursi(film[pilihan].pemesan[jumlah_pemesan].kursi, film, pilihan) == true);

    cetak_pembatas();
    printf("DATA PEMESAN TELAH DISIMPAN KE SISTEM\n");
    printf("Nama Pemesan %s%-35s\n", ":", film[pilihan].pemesan[jumlah_pemesan].nama);
    printf("Kursi %s%-35s\n", ":", film[pilihan].pemesan[jumlah_pemesan].kursi);
    film[pilihan].jumlah_pemesan = jumlah_pemesan + 1;
    cetak_pembatas();
    system("pause");
}

void riwayat_pemesanan(int *jumlah_film, data_film film[]) // Menampilkan struct data pemesan film
{
    if (*jumlah_film == 0)
    {
        printf("Belum ada film!\n");
        return;
    }

    int c;
    int pilihan;

    do
    {
        if (!input_integer("Masukkan Pilihan Film: ", &pilihan))
            return;

        if (pilihan < 1 || pilihan > *jumlah_film)
        {
            printf("Pilihan Tidak Valid!\n");
        }
    } while (pilihan < 1 || pilihan > *jumlah_film);

    pilihan--;

    system("cls");
    cetak_pembatas();
    cetak_header(upper_case(film[pilihan].nama));
    cetak_pembatas();
    for (int i = 0; i < film[pilihan].jumlah_pemesan; i++) // Mencetak seluruh data pemesan
    {
        printf("    ");
        printf("Nama Pemesan    : %s\n", film[pilihan].pemesan[i].nama);
        printf("    ");
        printf("Kursi           : %s\n", film[pilihan].pemesan[i].kursi);
        cetak_pembatas();
    }
    system("pause");
}

void menu_utama(bool *status, int *jumlah_film, data_film film[]) // Menu utama atau beranda yang akan selalu jalan ketika status masih true
{
    system("cls");
    cetak_pembatas();
    cetak_header("DAFTAR FILM");
    cetak_list_film(*jumlah_film, film);
    cetak_header("MENU");
    cetak_pembatas();

    printf("[-1] Tambah Film\n[-2] Hapus Film\n[-3] Pesan Tiket\n[-4] Riwayat Pemesanan\n[-5] Keluar\n");

    int pilihan;
    if (!input_integer("Masukkan Pilihan", &pilihan))
        return;

    switch (pilihan)
    {
    case -1:
        system("cls");
        tambah_film(jumlah_film, film);
        break;
    case -2:
        hapus_film(jumlah_film, film);
        break;
    case -3:
        pesan_tiket(jumlah_film, film);
        break;
    case -4:
        riwayat_pemesanan(jumlah_film, film);
        break;
    case -5:
        printf("Program Berhnti!");
        *status = false;
        break;
    default:
        printf("Pilihan tidak valid");
        break;
    }
}
