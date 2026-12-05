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

typedef struct Customer {
    char id[20];           // 客戶 id
    int arr_time;          // 客戶到達銀行時間
    int ser_time;          // 客戶完成業務要花多少時間
} Customer;

typedef struct TellerQueue {
    int status;               // status, 0: close, 1:只剩下一位客戶，即將close, 2: open
    int front;                // front pointer，指向第一個 element 的 index
    int rear;                 // rear pointer，指向最後一個 element 的下一個 index
    int count;                // queue 中在排隊的人數
    int current_served_time;  // 目前在處理業務的客人已經花的時間
    Customer queue[MAX_QUEUE_SIZE]; // 以 array 型式模擬 Circular Queue
} TellerQueue;

TellerQueue teller_queue[10];

int main(void)
{
    /* TODO */

    return 0;
}
