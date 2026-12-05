/*
 * CS Data Structure, Fall 2026 - Program Exercise #3
 * 用 Queue 來模擬銀行的運作情形
 *
 * 請依照題目說明完成程式。
 * 下方的資料型態取自題目 APPENDIX；程式架構可參考 APPENDIX 的 Basic Program Flow，
 * 【OJ 繳交注意】
 * 程式請從 input.txt 讀取測資，並將結果寫入 output.txt。
 */

#include <stdio.h>

#define MAX_QUEUE_SIZE 10
int global_clock;

typedef struct Customer
{
    // nama customer 
    char id[20];  // 客戶 id
    // waktu datang
    int arr_time; // 客戶到達銀行時間
    // waktu layanan
    int ser_time; // 客戶完成業務要花多少時間
} Customer;

typedef struct TellerQueue
{
    int status;                     // status, 0: close, 1:只剩下一位客戶，即將close, 2: open
    int front;                      // front pointer，指向第一個 element 的 index
    int rear;                       // rear pointer，指向最後一個 element 的下一個 index
    int count;                      // queue 中在排隊的人數
    int current_served_time;        // 目前在處理業務的客人已經花的時間
    Customer queue[MAX_QUEUE_SIZE]; // 以 array 型式模擬 Circular Queue
} TellerQueue;

TellerQueue teller_queue[10];

// buat nambahin ke queue
void AddQueue(int q, Customer c)
{
    // q itu nomor teller
    // c itu customernya

    // masuk ke dalam antrian teller tersebut, ambil data rear di teller tersebut dan masukkan customernya
    teller_queue[q].queue[teller_queue[q].rear] = c;
    // geser rear teller tersebut ke posisi kosong sebelahnya
    teller_queue[q].rear = (teller_queue[q].rear + 1) % MAX_QUEUE_SIZE;
    // tambah jumlah orang yang mengantri pada teller tersebut
    teller_queue[q].count++;
}

Customer DeleteQueue(int q)
{
    // simpan data customer paling depan yang ditunjuk front pada antrian di teller tersebut
    Customer c = teller_queue[q].queue[teller_queue[q].front];
    // geser front ke orang selanjutnya setelah orang yang ditunjukk
    teller_queue[q].front = (teller_queue[q].front + 1) % MAX_QUEUE_SIZE;
    // kurangin jumlah orang yang sedang mengantri pada teller tersebut
    teller_queue[q].count--;
    // reset ulang lagi jam service di teller tersebut
    teller_queue[q].current_served_time = 0;
    return c;
}

// inisialisasi untuk pertama kali
void InitQueues(int n)
{
    int i;
    // maksimal ada 10 teller
    for (i = 0; i < 10; i++)
    {
        // membuka beberapa teller
        if (i < n)
            teller_queue[i].status = 2;
        // sisahnya tutup
        else
            teller_queue[i].status = 0;
        // atribut milik semua teller diberikan nilai
        teller_queue[i].front = 0;
        teller_queue[i].rear = 0;
        teller_queue[i].count = 0;
        teller_queue[i].current_served_time = 0;
    }
}

// mencari antrian tercepat di loket mana
int GetTheShortestQueueId(void)
{
    int i, best = -1;
    // kunjungi semua teller
    for (i = 0; i < 10; i++)
    {
        // kalau tutup skip aja ga usah di cek lagi ke bawah
        if (teller_queue[i].status != 2)
            continue;
        // kalau best masih blum ditentukan atau jumlah orang di teller saat ini lebih kecil daripada yang di best teller
        if (best == -1 || teller_queue[i].count < teller_queue[best].count)
            // ubah yang saat ini menjadi yang best (antriannya paling kecil)
            best = i;
    }
    return best;
}

void InsertCustomer(int index, Customer c)
{
    // cek teller yang kepilih itu penuh atau ga
    if (teller_queue[index].count >= MAX_QUEUE_SIZE)
    {
        printf("Queue %d is full, customer %s is lost\n", index, c.id);
        return;
    }
    // kalau ga lanjut tambah
    AddQueue(index, c);
}

void UpdateQueueStatus(FILE *fout, int new_time)
{
    int i, q, remain, best_remain, delta;
    Customer c;

    while (1)
    {
        /* 1. cari loket yang pelanggan terdepannya selesai paling cepat */
        // awalnya tidak ada teller dan best remain dulu yang paling cepat selesai
        q = -1; // loket ke berapa
        best_remain = 0;

        // cek satu satu tellernya
        for (i = 0; i < 10; i++)
        {
            // kalau ga ada orang skip langsung
            if (teller_queue[i].count == 0)
                continue;
            // kalau ada orang, cek queue dari teller saat ini, langsung masuk ke frontnya siapa terus ambil data ser_time dari customer itu. Setelah itu cek current_served_time teller saat ini. Kalau sudah kurangi mereka
            remain = teller_queue[i].queue[teller_queue[i].front].ser_time - teller_queue[i].current_served_time;

            // kalau q masih belum ada teller atau ternyata remain masih lebih kecil daripada best_remainnya maka :
            if (q == -1 || remain < best_remain)
            {
                // q diisi dengan nomor teller 
                q = i;
                // best_remain diisi dengan sisa saat ini
                best_remain = remain;
            }
        }
         /* 2. tidak ada yang dilayani, atau tidak ada yang selesai sebelum new_time */
        // Jam selesai customer di loket q ini masih lebih besar dari tujuan jam. Jadi di hentikan pengulangannya
        if (q == -1 || global_clock + best_remain > new_time)
            break;

        /* 3a. majukan jam sampai saat orang itu selesai */
        delta = best_remain; // sisa jam tadi dipindahkan ke delta
        global_clock = global_clock + delta; // sisanya ditambahkan ke jam global juga. (jadi ini proses memajukan jam globalnya)
        for (i = 0; i < 10; i++)
            if (teller_queue[i].count > 0)
                // ini proses untuk menambahkan current served time disetiap teller yang ada custommernya
                teller_queue[i].current_served_time += delta;

        /* 3b. orang itu pulang, tulis ke output */
        c = DeleteQueue(q); // customer dihapus dari queue teller tersebut. q = nomor tellernya
        // di tulis hasilnya di file txt
        fprintf(fout, "%s %d %d\n", c.id, global_clock, q);

        // ini di cek kalau teller statusnya 1 jadi di tutup 
        if (teller_queue[q].status == 1)
            teller_queue[q].status = 0;
    }

    /* majukan jam sisanya sampai tepat new_time */
    delta = new_time - global_clock; // sisah waktu diganti jadinya berapa lama yang dibutuhkan dari orang terakhir itu keluar ke jam tujuan
    // Kalau sisa tidak 0 maka perlu memajukkan waktu layanan semua teller
    if (delta > 0)
    {   
        for (i = 0; i < 10; i++)
            if (teller_queue[i].count > 0)
                // ini proses untuk menambahkan current served time disetiap teller yang ada custommernya
                teller_queue[i].current_served_time += delta;
        // global clocknya jadi diganti dengan jam tujuan
        global_clock = new_time;
    }
}

// ubah status teller jadi buka
void OpenQueue(int id)
{
    teller_queue[id].status = 2;
}

// ubah statu teller jadi tutup
void CloseQueue(int id)
{
    Customer waiting[MAX_QUEUE_SIZE];  // pelanggan yang harus mencari loket baru
    // jumlah orang yang akan pindah
    int n_wait = 0;
    int i, pos, target;

    // Cek jika status bukan 2 maka skip selsai
    if (teller_queue[id].status != 2) 
        return;

    // Cek kalau tidak ada yang ngantir bisa langsung di tutup dan fungsi selsai
    if (teller_queue[id].count == 0)
    { 
        teller_queue[id].status = 0;
        return;
    }
    // Kalau ternyata masih ada orang, ubah jadi 1 dulu statusnya
    teller_queue[id].status = 1; // tinggal satu orang, akan tutup

    /* 1. salin orang ke-2, ke-3, ... ke array sementara */
    for (i = 1; i < teller_queue[id].count; i++)
    {                               
        // cari nomor kotak orang ke-i, dihitung dari orang yang sedang dilayani.
        pos = (teller_queue[id].front + i) % MAX_QUEUE_SIZE;
        // masukkan orang tersebut ke array waiting

        // for (int j = pos; j < teller_queue[id].count-1; j ++){
        //     waiting[n_wait] = teller_queue[id].queue[j];
        //     waiting[20,30,John]
        //     n_wait++; 
        // }

        waiting[n_wait] = teller_queue[id].queue[pos];
        // tambah untuk menempatkan orang selanjutnya di mana
        n_wait++; // digunakan menghitung ada berapa orang dan digunakan untuk looping saat mereka mencari loket baru
    }
    
    /* 2. hanya orang pertama yang tinggal di loket ini */
    // reset count jadi cuman ada 1 orang aja
    teller_queue[id].count = 1;
    // ganti rearnya jadi di belakang front
    teller_queue[id].rear = (teller_queue[id].front + 1) % MAX_QUEUE_SIZE;

    /* 3. yang lain memilih loket lagi, sesuai urutan antre */
    //     waiting[20,30,John]

    for (i = 0; i < n_wait; i++)
    {
        // dicek teller mana yang paling pendek
        target = GetTheShortestQueueId(); 
        // masukkin customer saat ini ke teller yang paling pendek antriannya
        InsertCustomer(target, waiting[i]);

        // versi 1 baris
        // InsertCustomer(GetTheShortestQueueId(), waiting[i]);
    }
}

int main(void)
{
    FILE *fin, *fout;
    Customer c;
    int n, t, id;

    // buka file inputnya untuk  dibaca
    fin = fopen("input.txt", "r");
    // buka file outputnya untuk ditulis
    fout = fopen("output.txt", "w");
    // kalau salah satu atau dua duanya null berhentikan program dan kasih pesan kalau filenya error
    if (fin == NULL || fout == NULL)
    {
        printf("Cannot open input.txt or output.txt\n");
        return 1;
    }
    
    // membaca satu bilangan bulat di file input.txt
    // fin => nama file yang dibaca
    // %d => baca bilangan bulat (int)
    // &n => hasilnya disimpan ke n
    fscanf(fin, "%d", &n); 
    // inisialisasi dulu semuanya, (berapa teller yang dibuka)
    InitQueues(n);
    // jamnya mulai dari 0
    global_clock = 0;

    // %19s baca satu kata string dan taruh katanya di variable c atribut id.
    // selama masih terbaca, maka akan mengulang terus
    while (fscanf(fin, "%19s", c.id) == 1)
    {
        // kalau stringnya itu # dan saat cek disebelah kata # tidak ada kata lagi maka:
        if (c.id[0] == '#' && c.id[1] == '\0')
        { 
            // t => time
            // id => loket mana yang mau di tutup
            fscanf(fin, "%d %d", &t, &id);
            UpdateQueueStatus(fout, t); // update jam
            CloseQueue(id); // buat tutup teller dan memindahkan sisah customer
        }
        // kalau minta loketny dibuka
        else if (c.id[0] == '@' && c.id[1] == '\0')
        { 
            // t => time
            // id => loket mana yang mau dibuka
            fscanf(fin, "%d %d", &t, &id);
            UpdateQueueStatus(fout, t); // update jam
            OpenQueue(id); // dibuka si teller
        }
        else
        { 
            // kalau ada customer datang
            // angka pertama dimasukkan ke arrived time
            // angka kedua dimasukkin ke durasi layanan jam
            fscanf(fin, "%d %d", &c.arr_time, &c.ser_time);
            UpdateQueueStatus(fout, c.arr_time); // update jam
            InsertCustomer(GetTheShortestQueueId(), c); // buat taruh si customer di loket mana sebelum di taruh dicari dulu teller mana yang paling pendek.
        }
    }

    UpdateQueueStatus(fout, 2000000000); // untuk langsung menyelesaikan semua yang masih dilayani

    fclose(fin);
    fclose(fout);
    return 0;
}
