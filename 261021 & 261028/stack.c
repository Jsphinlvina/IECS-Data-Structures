/*
 * ====================================================================
 *  STACK DENGAN ARRAY  (mengikuti slide DS Ch3: Stacks and Queues)
 * ====================================================================
 *
 *  APA ITU STACK?
 *  Stack artinya TUMPUKAN. Bayangkan tumpukan piring di dapur:
 *    - Piring baru selalu diletakkan di ATAS tumpukan.
 *    - Piring yang diambil juga selalu dari ATAS tumpukan.
 *    - Jadi piring yang diletakkan PALING AKHIR akan diambil PALING DULU.
 *  Sifat ini disebut LIFO (Last In, First Out = masuk terakhir, keluar
 *  pertama).
 *
 *  Stack hanya punya dua pekerjaan utama:
 *    - add    : meletakkan satu item di atas tumpukan (disebut juga "push")
 *    - delete : mengambil satu item dari atas tumpukan (disebut juga "pop")
 *
 *  ISI PROGRAM INI (dari atas ke bawah):
 *    1. IsEmpty    : mengecek apakah stack kosong
 *    2. IsFull     : mengecek apakah stack penuh
 *    3. stack_full, stack_empty : pesan kalau terjadi kesalahan
 *    4. add        : menambah item ke stack
 *    5. delete     : mengambil item dari stack
 *    6. main       : program percobaan untuk melihat semuanya bekerja
 */

/*
 * "#include" artinya "pinjam kotak peralatan".
 * <stdio.h> adalah kotak peralatan untuk menampilkan tulisan di layar,
 * misalnya printf. Tanpa baris ini, printf tidak dikenali oleh komputer.
 */
#include <stdio.h>

/*
 * "#define" memberi NAMA pada sebuah angka.
 * Di mana pun kita menulis MAX_STACK_SIZE, komputer membacanya sebagai 100.
 * MAX_STACK_SIZE adalah jumlah item paling banyak yang boleh ada di stack.
 * Keuntungannya: kalau suatu hari ingin stack berukuran 200, kita cukup
 * mengubah angka di SATU tempat ini saja, bukan di banyak tempat.
 */
#define MAX_STACK_SIZE 100 /* ukuran maksimum stack */

/*
 * "typedef struct" membuat jenis data baru bernama "element".
 * Satu "element" adalah satu item yang disimpan di stack, ibarat satu piring.
 * Saat ini isinya hanya satu angka bernama "key" (nilai yang disimpan).
 * Kalau nanti item perlu menyimpan hal lain (misalnya nama), tinggal
 * ditambahkan di bawah "key", pada baris yang bertuliskan "other fields".
 */
typedef struct
{
   int key; /* nilai (angka) yang disimpan */
            /* other fields */
} element;

/*
 * "stack" adalah sebuah array: deretan 100 kotak yang bernomor
 * 0, 1, 2, ..., 99. Setiap kotak bisa menyimpan satu "element".
 * Nomor kotak ini disebut INDEKS.
 * Array ini adalah tempat kita menaruh tumpukan piringnya.
 *
 * Perhatikan: karena ditulis di luar fungsi apa pun, variabel ini disebut
 * GLOBAL, sehingga semua fungsi di bawah bisa memakainya.
 */
element stack[MAX_STACK_SIZE];

/*
 * "top" mencatat NOMOR KOTAK tempat item paling atas berada.
 * Kalau top = 0, berarti item paling atas ada di kotak nomor 0.
 * Kalau top = 5, berarti item paling atas ada di kotak nomor 5.
 *
 * Nilai awalnya -1. Tidak ada kotak bernomor -1, jadi -1 dipakai sebagai
 * tanda: "stack masih kosong, belum ada item sama sekali".
 */
int top = -1; /* -1 artinya stack kosong */

/* ==================================================================== */
/*  IsEmpty dan IsFull : dua pengecekan                                  */
/* ==================================================================== */

/*
 * IsEmpty menjawab pertanyaan: "Apakah stack kosong?"
 *
 * Fungsi ini mengembalikan angka:
 *    1 artinya YA (stack kosong)
 *    0 artinya TIDAK (stack ada isinya)
 *
 * "int" di depan nama fungsi artinya fungsi ini mengembalikan sebuah angka.
 * "(void)" artinya fungsi ini tidak membutuhkan bahan apa pun dari luar.
 */
int IsEmpty(void)
{
   /*
    * "top < 0" adalah sebuah pertanyaan: "apakah top lebih kecil dari 0?"
    * Kalau top = -1 (stack kosong), jawabannya BENAR, jadi hasilnya 1.
    * Kalau top = 0 atau lebih, jawabannya SALAH, jadi hasilnya 0.
    * "return" artinya mengirim jawaban itu kembali ke pemanggil fungsi.
    */
   return top < 0;
}

/*
 * IsFull menjawab pertanyaan: "Apakah stack penuh?"
 * Mengembalikan 1 kalau penuh, dan 0 kalau masih ada tempat.
 */
int IsFull(void)
{
   /*
    * Kotak di array bernomor 0 sampai 99 (total 100 kotak).
    * Jadi kotak terakhir bernomor MAX_STACK_SIZE - 1 = 99.
    * Kalau top sudah 99 (atau lebih), item paling atas sudah berada di
    * kotak terakhir, artinya TIDAK ADA tempat lagi, dan stack penuh.
    */
   return top >= MAX_STACK_SIZE - 1;
}

/* ==================================================================== */
/*  Pesan kesalahan                                                      */
/* ==================================================================== */

/*
 * stack_full dipanggil kalau kita mencoba menambah item padahal stack
 * sudah penuh. "void" artinya fungsi ini tidak mengembalikan apa-apa;
 * ia hanya menampilkan pesan.
 */
void stack_full(void)
{
   /*
    * printf menampilkan tulisan di layar.
    * "\n" artinya pindah ke baris baru (seperti menekan Enter).
    */
   printf("Stack penuh, item tidak ditambahkan\n");
}

/*
 * stack_empty dipanggil kalau kita mencoba mengambil item padahal stack
 * kosong. Fungsi ini mengembalikan sebuah "element" khusus yang isinya
 * tanda kesalahan, karena memang tidak ada item yang bisa diambil.
 */
element stack_empty(void)
{
   element error;  /* siapkan satu element bernama "error" */
   error.key = -1; /* isi key dengan -1 sebagai TANDA ERROR */
   printf("Stack kosong, tidak ada yang dihapus\n");
   return error; /* kirim tanda error itu ke pemanggil */
}

/* ==================================================================== */
/*  add : menaruh item di atas tumpukan                                  */
/* ==================================================================== */

/*
 * add menerima dua bahan:
 *    1. "int *top"       : ALAMAT dari variabel top (penjelasan di bawah)
 *    2. "element item"   : item yang akan ditaruh di atas stack
 *
 * KENAPA top DITULIS "int *top" (pakai tanda bintang)?
 * Di bahasa C, kalau sebuah angka dikirim ke fungsi, fungsi hanya menerima
 * SALINANNYA. Kalau salinan itu diubah, angka aslinya tidak ikut berubah.
 * Padahal add HARUS menaikkan nilai top yang asli. Karena itu kita tidak
 * mengirim angkanya, melainkan ALAMAT tempat angka itu disimpan.
 * Dengan alamat itu, fungsi bisa mengubah angka aslinya langsung.
 *
 * Cara membacanya:
 *    top   (di dalam fungsi) = alamat dari variabel top yang asli
 *    *top  (pakai bintang)   = isi dari variabel top yang asli
 */
void add(int *top, element item)
{
   /* add an item to the global stack */

   /*
    * Langkah 1: cek dulu apakah stack penuh.
    * "*top >= MAX_STACK_SIZE - 1" artinya: "isi top sudah 99 atau lebih?"
    * Kalau YA, tidak ada tempat lagi.
    */
   if (*top >= MAX_STACK_SIZE - 1)
   {
      stack_full(); /* tampilkan pesan bahwa stack penuh */
      return;       /* keluar dari fungsi, item TIDAK dimasukkan */
   }

   /*
    * Langkah 2: taruh item di atas tumpukan. Baris ini mengerjakan dua hal
    * berurutan:
    *    a. "++*top" : NAIKKAN isi top sebesar 1 dulu.
    *    b. "stack[ ... ] = item" : simpan item di kotak bernomor top yang
    *       baru itu.
    *
    * Contoh: awalnya stack kosong, top = -1.
    *    - top dinaikkan menjadi 0.
    *    - item disimpan di stack[0].
    * Menambah item kedua:
    *    - top dinaikkan menjadi 1.
    *    - item disimpan di stack[1].
    *
    * Jadi top selalu menunjuk ke kotak tempat item yang paling atas.
    */
   stack[++*top] = item;
}

/* ==================================================================== */
/*  delete : mengambil item dari atas tumpukan                           */
/* ==================================================================== */

/*
 * delete mengambil item paling atas dan mengembalikannya.
 * "element" di depan nama fungsi artinya fungsi ini mengembalikan satu
 * item (yang diambil itu).
 * "int *top" sama seperti di add: alamat dari variabel top yang asli.
 */
element delete(int *top)
{
   /* return the top element from the stack */

   /*
    * Langkah 1: cek dulu apakah stack kosong.
    * "*top == -1" artinya: "isi top masih -1?" (belum ada item sama sekali)
    * Kalau YA, tidak ada yang bisa diambil. Kita panggil stack_empty,
    * yang menampilkan pesan dan mengembalikan tanda error (key = -1).
    */
   if (*top == -1)
      return stack_empty(); /* returns an error key */

   /*
    * Langkah 2: ambil item paling atas. Baris ini juga mengerjakan dua hal
    * berurutan:
    *    a. Ambil item di kotak bernomor top, lalu kembalikan item itu.
    *    b. "(*top)--" : TURUNKAN isi top sebesar 1 SESUDAH item diambil.
    *
    * Contoh: top = 2 (ada tiga item: di kotak 0, 1, dan 2).
    *    - Item di stack[2] diambil dan dikembalikan.
    *    - top turun menjadi 1.
    * Sekarang item paling atas adalah yang ada di stack[1].
    *
    * Catatan: item yang diambil tidak benar-benar dihapus dari kotaknya.
    * Isinya masih ada di sana, tetapi karena top sudah turun, kotak itu
    * dianggap kosong dan nanti akan ditimpa oleh item baru.
    *
    * Kenapa harus ditulis "(*top)--" dengan kurung? Supaya yang dikurangi
    * adalah ISI top (angkanya), bukan alamatnya.
    */
   return stack[(*top)--];
}

/* ==================================================================== */
/*  main : program percobaan                                             */
/* ==================================================================== */

/*
 * main adalah titik awal program. Komputer mulai menjalankan baris-baris
 * di dalam main, dari atas ke bawah.
 * "int" dan "return 0" di akhir artinya "program selesai dengan baik".
 */
int main(void)
{
   element e; /* satu element untuk menampung item */
   int i;     /* penghitung untuk perulangan di bawah */

   /* ---------- Percobaan 1: menambah tiga item ---------- */

   printf("Tambah 10, 20, 30\n");

   /*
    * Untuk menambah item: isi dulu e.key dengan angkanya, lalu panggil add.
    * "&top" (pakai tanda &) artinya "alamat dari variabel top". Alamat ini
    * dikirim ke add supaya add bisa mengubah top yang asli.
    */
   e.key = 10;
   add(&top, e); /* stack: 10          (top = 0) */
   e.key = 20;
   add(&top, e); /* stack: 10 20       (top = 1) */
   e.key = 30;
   add(&top, e); /* stack: 10 20 30    (top = 2) */

   /*
    * "%d" di dalam printf adalah tempat kosong untuk sebuah angka.
    * Angka pertama (%d pertama) diisi top, angka kedua diisi nilai key
    * milik item yang paling atas, yaitu stack[top].key.
    * Hasilnya: top = 2 dan key di puncak = 30.
    */
   printf("top = %d, key di puncak = %d\n", top, stack[top].key);

   /* ---------- Percobaan 2: mengambil dua item ---------- */

   printf("\nHapus dua kali\n");

   /*
    * delete mengembalikan item yang diambil, dan kita simpan di e.
    * Karena sifat LIFO, yang diambil lebih dulu adalah item yang masuk
    * paling akhir, yaitu 30. Setelah itu baru 20.
    */
   e = delete(&top);
   printf("keluar: %d\n", e.key); /* mencetak 30 */
   e = delete(&top);
   printf("keluar: %d\n", e.key); /* mencetak 20 */
   printf("top = %d, key di puncak = %d\n", top, stack[top].key);

   /* ---------- Percobaan 3: mengosongkan stack, lalu mengambil lagi ---------- */

   printf("\nHapus sampai habis, lalu sekali lagi\n");

   e = delete(&top); /* mengambil item terakhir: 10 */
   printf("keluar: %d\n", e.key);

   /* IsEmpty() mengembalikan 1 karena stack sekarang kosong */
   printf("IsEmpty = %d\n", IsEmpty());

   /*
    * Sekarang stack sudah kosong. Kita sengaja mengambil sekali lagi untuk
    * melihat apa yang terjadi: delete menampilkan pesan "Stack kosong"
    * dan mengembalikan tanda error, yaitu key = -1.
    */
   e = delete(&top);
   printf("hasil delete pada stack kosong: key = %d\n", e.key);

   /* ---------- Percobaan 4: memenuhi stack ---------- */

   printf("\nIsi stack sampai penuh (100 item), lalu tambah satu lagi\n");

   /*
    * Perulangan "for" mengulang isinya 100 kali, dengan i = 1, 2, ..., 100.
    * Setiap putaran: isi e.key dengan nilai i, lalu tambahkan ke stack.
    * Setelah perulangan ini, stack berisi 100 item (benar-benar penuh).
    */
   for (i = 1; i <= MAX_STACK_SIZE; i++)
   {
      e.key = i;
      add(&top, e);
   }

   /* IsFull() mengembalikan 1 (penuh). top = 99 karena kotak terakhir. */
   printf("IsFull = %d, top = %d\n", IsFull(), top);

   /*
    * Mencoba menambah item ke-101. Stack sudah penuh, jadi add
    * menampilkan pesan "Stack penuh" dan item 999 TIDAK dimasukkan.
    */
   e.key = 999;
   add(&top, e);

   return 0; /* program selesai dengan baik */
}