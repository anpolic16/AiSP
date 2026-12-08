#include <stdio.h>
#include <stdlib.h>
#define _CRT_SECURE_NO_WARNNINGS_
#include<time.h>
typedef struct Stog* Pozicija;
struct Stog {
    int el;
    Pozicija next;
};
typedef struct Red* Pozicija1;
struct Red {
    int el;
    int prioritet;
    Pozicija1 next;
};
typedef struct {
    Pozicija vrh;
    int brojElemenata;
    int maxElemenata;
} Stog;
void StaviURed(Pozicija1 P, int x) {
    Pozicija1 novi = malloc(sizeof(struct Red));
    if (novi == NULL) {
        printf("Neuspjesna alokacija!");
        return;
    }
    novi->el = x;
    novi->prioritet = rand() % 5 + 1;
    while (P->next != NULL && P->next->prioritet >= novi->prioritet) {
        P = P->next;
    }
    novi->next = P->next;
    P->next = novi;
}
void SkiniSReda(Pozicija1 P) {
    if (P->next == NULL) {
        printf("Red je prazan!");
        return;
    }
    Pozicija1 temp = P->next;
    P->next = temp->next;
    free(temp);
}
void Push(Stog* S) {
    Pozicija novi = malloc(sizeof(struct Stog));
    if (novi == NULL) {
        printf("Neuspjesna alokacija!");
        return;
    }
    novi->el = rand() % 91 + 10;
    if (S->vrh == NULL) {
        novi->next = novi;
        S->vrh = novi;
    }
    else {
        Pozicija temp = S->vrh;
        while (temp->next != S->vrh) {
            temp = temp->next;
        }
        novi->next = S->vrh;
        temp->next = novi;
        S->vrh = novi;
    }
    S->brojElemenata++;
}
void Pop(Stog* S) {
    if (S->brojElemenata == 0) {
        printf("Stog je prazan!");
        return;
    }
    Pozicija temp = S->vrh;
    if (S->brojElemenata == 1) {
        S->vrh = NULL;
    }
    else {
        Pozicija zadnji = S->vrh;
        while (zadnji->next != S->vrh) {
            zadnji = zadnji->next;
        }
        S->vrh = temp->next;
        zadnji->next = S->vrh;
    }
    free(temp);
    S->brojElemenata--;
}
void ispis(Stog* S) {
    if (S->vrh == NULL) {
        printf("Stog je prazan!");
        return;
    }
    Pozicija P = S->vrh;
    do {
        printf("%d, ", P->el);
        P = P->next;
    } while (P != S->vrh);
}
void ispis2(Pozicija1 P) {
    P = P->next;
    while (P != NULL) {
        printf("Element: %d, Prioritet: %d\n", P->el, P->prioritet);
        P = P->next;
    }
}
int main()
{
    srand(time(NULL));
    int max;

    printf("Unesite maksimalni broj elemenata stoga: ");
    scanf_s("%d", &max);

    Stog stog1;
    stog1.vrh = NULL;
    stog1.brojElemenata = 0;
    stog1.maxElemenata = max;
    Push(&stog1);
    Push(&stog1);
    Push(&stog1);
    Push(&stog1);
    Push(&stog1);
    ispis(&stog1);
    Pop(&stog1);
    printf("\nNovi stog je: ");
    ispis(&stog1);
    Pop(&stog1);
    printf("\nNovi stog je: ");
    ispis(&stog1);
    struct Red red1 = { 0, 0, NULL };
    StaviURed(&red1, 23);
    StaviURed(&red1, 26);
    StaviURed(&red1, 29);
    StaviURed(&red1, 46);
    printf("\nNovi red je: ");
    ispis2(&red1);
    printf("\nNovi red nakon skidanja elementa je: ");
    SkiniSReda(&red1);
    ispis2(&red1);
    printf("\nNovi red nakon skidanja elementa je: ");
    SkiniSReda(&red1);
    ispis2(&red1);
    return 0;
}
