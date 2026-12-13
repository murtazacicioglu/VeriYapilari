#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* FIFO kuyruk: baştan çıkar, sona ekle. Her ikisi O(1). */
typedef struct Node {
    int veri;
    struct Node *ileri;
} Node;

typedef struct {
    Node *bas;
    Node *son;
    size_t boyut;
} Kuyruk;

static bool isEmpty(const Kuyruk *kuyruk)
{
    return kuyruk->bas == NULL;
}

static size_t size(const Kuyruk *kuyruk)
{
    return kuyruk->boyut;
}

static void enqueue(Kuyruk *kuyruk, int veri)
{
    Node *dugum = malloc(sizeof *dugum);
    if (dugum == NULL) {
        fputs("Bellek ayrılamadı.\n", stderr);
        exit(EXIT_FAILURE);
    }
    *dugum = (Node){.veri = veri, .ileri = NULL};
    if (kuyruk->son != NULL) kuyruk->son->ileri = dugum;
    else kuyruk->bas = dugum;
    kuyruk->son = dugum;
    ++kuyruk->boyut;
}

static bool dequeue(Kuyruk *kuyruk, int *veri)
{
    if (isEmpty(kuyruk)) return false;
    Node *dugum = kuyruk->bas;
    *veri = dugum->veri;
    kuyruk->bas = dugum->ileri;
    if (kuyruk->bas == NULL) kuyruk->son = NULL;
    --kuyruk->boyut;
    free(dugum);
    return true;
}

static void temizle(Kuyruk *kuyruk)
{
    int veri;
    while (dequeue(kuyruk, &veri)) {}
}

static void self_test(void)
{
    Kuyruk kuyruk = {0};
    int veri = -1;
    bool durum = dequeue(&kuyruk, &veri);
    assert(!durum && veri == -1 && isEmpty(&kuyruk));

    enqueue(&kuyruk, 10);
    enqueue(&kuyruk, 20);
    assert(size(&kuyruk) == 2);
    durum = dequeue(&kuyruk, &veri);
    assert(durum && veri == 10 && kuyruk.bas == kuyruk.son);
    durum = dequeue(&kuyruk, &veri);
    assert(durum && veri == 20 && kuyruk.bas == NULL && kuyruk.son == NULL);
    assert(size(&kuyruk) == 0);

    enqueue(&kuyruk, 30);
    assert(kuyruk.bas == kuyruk.son && size(&kuyruk) == 1);
    temizle(&kuyruk);
    assert(isEmpty(&kuyruk) && kuyruk.son == NULL && size(&kuyruk) == 0);
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--test") == 0) {
        self_test();
        puts("OK: kuyruk");
        return 0;
    }
    Kuyruk kuyruk = {0};
    int veri;
    enqueue(&kuyruk, 10);
    enqueue(&kuyruk, 20);
    enqueue(&kuyruk, 30);
    if (dequeue(&kuyruk, &veri)) printf("Çıkan: %d\n", veri);
    enqueue(&kuyruk, 40);
    if (dequeue(&kuyruk, &veri)) printf("Çıkan: %d\n", veri);
    if (dequeue(&kuyruk, &veri)) printf("Çıkan: %d\n", veri);
    if (!isEmpty(&kuyruk)) printf("Kalan: %d\n", kuyruk.bas->veri);
    temizle(&kuyruk);
    return 0;
}
