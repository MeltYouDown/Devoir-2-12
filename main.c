#include <stdio.h>
#include <stdlib.h>

#define INTERVAL_MAX 180
#define DURATION_MAX 600

int customerNum = 0, currentTime = 0;
typedef struct {
    int num;
    int dateArrive;
    int duration;
} TypeClient;
typedef struct Cell {
    TypeClient data;
    struct Cell *next;
} TypeCell;
typedef struct {
    TypeCell *front, *rear;
} Queue;
Queue *q = NULL;

int my_rand(const int from, const int to) {
    int len = to - from + 1;
    return rand() % len + from;
}

void dateFormat(int sec) {
    int min = sec / 60;
    sec %= 60;
    int hour = min / 60;
    min %= 10;
    hour += 8;
    int day=hour/24;
    hour%=24;
    if (day>0)
        printf("Day %d, ",day+1);
    printf("%d:%d:%d\t\t", hour, min, sec);
}

void timeFormat(int sec) {
    int min = sec / 60;
    sec %= 60;
    int hour = min / 60;
    min %= 10;
    if (hour != 0)
        printf("%dh ", hour);
    printf("%dm %ds\t\t", min, sec);
}

void print(TypeCell *pCell) {
    TypeClient client = pCell->data;
    printf("num:%d\t\tdateArrive:", client.num);
    dateFormat(client.dateArrive);
    printf("duration:");
    timeFormat(client.duration);
    printf("\n");
}

void openForDay() {
    TypeClient firstClient = (TypeClient) {1, currentTime, my_rand(0, DURATION_MAX)};
    TypeCell *firstCell = malloc(sizeof(TypeCell));
    *firstCell = (TypeCell) {firstClient, NULL};
    q = malloc(sizeof(q));
    q->rear = q->front = firstCell;
    customerNum++;
}

void CustomerArrived() {
    ++customerNum;
    currentTime += my_rand(0, INTERVAL_MAX);
    TypeClient currentClient = (TypeClient) {customerNum, currentTime, my_rand(0, DURATION_MAX)};
    TypeCell *currentCell = malloc(sizeof(TypeCell));
    *currentCell = (TypeCell) {currentClient, NULL};
    q->rear->next = currentCell;
    q->rear = currentCell;
}

int main() {
    openForDay();
    int n;
    scanf("%d", &n);
    while (n--)
        CustomerArrived();
    TypeCell *p = q->front;
    while (p != q->rear) {
        print(p);
        TypeCell *tmp = p;
        p = p->next;
        free(tmp);
    }
    return 0;
}
