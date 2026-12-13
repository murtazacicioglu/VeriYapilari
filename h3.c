#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Tek yönlü bağlı liste. Düğümlerin belleğini liste yönetir. */
typedef struct Node {
    int veri;
    struct Node *ileri;
} Node;

typedef struct {
    Node *bas;
    Node *son;
} Liste;

static Node *yeni_dugum(int veri)
{
    Node *dugum = malloc(sizeof *dugum);
    if (dugum == NULL) {
        fputs("Bellek ayrılamadı.\n", stderr);
        exit(EXIT_FAILURE);
    }
    *dugum = (Node){.veri = veri, .ileri = NULL};
    return dugum;
}

/* Başa ve sona ekleme O(1). */
static void basa_ekle(Liste *liste, int veri)
{
    Node *dugum = yeni_dugum(veri);
    dugum->ileri = liste->bas;
    liste->bas = dugum;
    if (liste->son == NULL) liste->son = dugum;
}

static void sona_ekle(Liste *liste, int veri)
{
    Node *dugum = yeni_dugum(veri);
    if (liste->son != NULL) liste->son->ileri = dugum;
    else liste->bas = dugum;
    liste->son = dugum;
}

/* Verilen indisteki düğümü bulma O(n); indis 0'dan başlar. */
static Node *indisteki(const Liste *liste, size_t indis)
{
    Node *dugum = liste->bas;
    for (size_t i = 0; i < indis && dugum != NULL; ++i)
        dugum = dugum->ileri;
    return dugum;
}

static const Node *ara(const Liste *liste, int veri)
{
    for (const Node *d = liste->bas; d != NULL; d = d->ileri)
        if (d->veri == veri) return d;
    return NULL;
}

/* Düğüm biliniyorsa ekleme O(1). */
static bool sonraya_ekle(Liste *liste, Node *onceki, int veri)
{
    if (onceki == NULL) return false;
    Node *dugum = yeni_dugum(veri);
    dugum->ileri = onceki->ileri;
    onceki->ileri = dugum;
    if (liste->son == onceki) liste->son = dugum;
    return true;
}

/* Baştan silme O(1); diğer indisler için düğüm araması O(n). */
static bool sil(Liste *liste, size_t indis)
{
    Node *onceki = indis == 0 ? NULL : indisteki(liste, indis - 1);
    Node *hedef = indis == 0 ? liste->bas : (onceki ? onceki->ileri : NULL);
    if (hedef == NULL) return false;
    if (onceki != NULL) onceki->ileri = hedef->ileri;
    else liste->bas = hedef->ileri;
    if (liste->son == hedef) liste->son = onceki;
    free(hedef);
    return true;
}

static void temizle(Liste *liste)
{
    while (sil(liste, 0)) {}
}

static void self_test(void)
{
    Liste liste = {0};
    bool durum = sil(&liste, 0);
    assert(!durum && indisteki(&liste, 1) == NULL);

    basa_ekle(&liste, 10);
    assert(liste.bas == liste.son);
    durum = sil(&liste, 0);
    assert(durum && liste.bas == NULL && liste.son == NULL);

    sona_ekle(&liste, 20);
    durum = sonraya_ekle(&liste, liste.son, 30);
    assert(durum && liste.bas->ileri == liste.son && liste.son->veri == 30);
    durum = sil(&liste, 1);
    assert(durum && liste.son == liste.bas && liste.son->ileri == NULL);
    durum = sil(&liste, 9);
    assert(!durum && ara(&liste, 20) == liste.bas && ara(&liste, 30) == NULL);

    temizle(&liste);
    assert(liste.bas == NULL && liste.son == NULL);
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--test") == 0) {
        self_test();
        puts("OK: bağlı liste");
        return 0;
    }
    Liste liste = {0};
    basa_ekle(&liste, 10);
    basa_ekle(&liste, 20);
    basa_ekle(&liste, 30);
    sona_ekle(&liste, 40);
    sonraya_ekle(&liste, indisteki(&liste, 1), 50);
    sil(&liste, 2);
    for (const Node *d = liste.bas; d != NULL; d = d->ileri)
        printf("%d -> ", d->veri);
    puts("NULL");
    temizle(&liste);
    return 0;
}
