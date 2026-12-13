#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

/* Sabit kapasiteli dizi yığını: push, pop, peek ve size O(1). */
enum { KAPASITE = 4 };

typedef struct {
    int dizi[KAPASITE];
    size_t boyut;
} Yigin;

static bool push(Yigin *yigin, int veri)
{
    if (yigin->boyut == KAPASITE) return false;
    yigin->dizi[yigin->boyut++] = veri;
    return true;
}

static bool pop(Yigin *yigin, int *veri)
{
    if (yigin->boyut == 0) return false;
    *veri = yigin->dizi[--yigin->boyut];
    return true;
}

static bool peek(const Yigin *yigin, int *veri)
{
    if (yigin->boyut == 0) return false;
    *veri = yigin->dizi[yigin->boyut - 1];
    return true;
}

static size_t size(const Yigin *yigin)
{
    return yigin->boyut;
}

static void self_test(void)
{
    Yigin yigin = {0};
    int veri = -1;
    bool durum = pop(&yigin, &veri);
    assert(!durum && veri == -1);
    durum = peek(&yigin, &veri);
    assert(!durum && veri == -1);
    for (int i = 1; i <= KAPASITE; ++i) {
        durum = push(&yigin, i);
        assert(durum);
    }
    durum = push(&yigin, 99);
    assert(!durum && size(&yigin) == KAPASITE);
    durum = peek(&yigin, &veri);
    assert(durum && veri == KAPASITE && size(&yigin) == KAPASITE);
    for (int i = KAPASITE; i >= 1; --i) {
        durum = pop(&yigin, &veri);
        assert(durum && veri == i);
    }
    assert(size(&yigin) == 0);
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--test") == 0) {
        self_test();
        puts("OK: yığın");
        return 0;
    }
    Yigin yigin = {0};
    int veri;
    push(&yigin, 10);
    push(&yigin, 20);
    push(&yigin, 30);
    if (pop(&yigin, &veri)) printf("Çıkan: %d\n", veri);
    if (peek(&yigin, &veri)) printf("Üst: %d\n", veri);
    printf("Boyut: %zu\n", size(&yigin));
    return 0;
}
