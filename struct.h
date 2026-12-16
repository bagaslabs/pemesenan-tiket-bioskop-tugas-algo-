#define MAKSIMAL_PANJANG_NAMA_FILM 100
#define PANJANG_KURSI 10
#define LEBAR_KURSI 6

typedef struct {
    char nama[100];
    char kursi[4];
} data_pemesan;

typedef struct {
    char nama[MAKSIMAL_PANJANG_NAMA_FILM];
    int harga;
    char waktu_mulai[6]; // HH:MM
    char waktu_selesai[6]; // HH:MM
    char kursi[PANJANG_KURSI][LEBAR_KURSI][3];
    data_pemesan pemesan[PANJANG_KURSI*LEBAR_KURSI];
    int jumlah_pemesan;
} data_film;