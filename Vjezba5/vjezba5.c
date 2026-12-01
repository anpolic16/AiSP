#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
typedef struct cvor* Pozicija;
struct cvor {
    int el;
    Pozicija next;
};
void UnosSort(Pozicija P, int x) {
    Pozicija novi = (Pozicija)malloc(sizeof(struct cvor));
    if (novi == NULL) {
        printf("Alokacija nije uspjela!\n");
        return;
    }
    while (P->next != NULL && P->next->el < x) {
        P = P->next;
    }
    novi->el = x;
    novi->next = P->next;
    P->next = novi;
}
void Ispis(Pozicija P) {
    P = P->next;
    while (P != NULL) {
        printf("%d ", P->el);
        P = P->next;
    }
}
void Unija(Pozicija L1, Pozicija L2, Pozicija P) {
    L1 = L1->next;
    L2 = L2->next;
    while (L1 != NULL && L2 != NULL) {
        if (L1->el == L2->el) {
            UnosSort(P, L1->el);
            L1 = L1->next;
            L2 = L2->next;
        }
        else if (L1->el < L2->el) {
            UnosSort(P, L1->el);
            L1 = L1->next;
        }
        else {
            UnosSort(P, L2->el);
            L2 = L2->next;
        }
    }
    while (L1 != NULL) {
        UnosSort(P, L1->el);
        L1 = L1->next;
    }
    while (L2 != NULL) {
        UnosSort(P, L2->el);
        L2 = L2->next;
    }
    
}
void Presjek(Pozicija L1, Pozicija L2, Pozicija P) {
    L1 = L1->next;
    L2 = L2->next;
    while (L1 != NULL && L2 != NULL) {
        if (L1->el == L2->el) {
            UnosSort(P, L1->el);
            L1 = L1->next;
            L2 = L2->next;
        }
        else if (L1->el < L2->el)
            L1 = L1->next;
        else
            L2 = L2->next;
    }
}
void BrisiSve(Pozicija P) {
    Pozicija temp;
    while (P->next != NULL) {
        temp = P->next;
        P->next = temp->next;
        free(temp);
    }
}
int main()
{
    struct cvor L1 = { 0, NULL };
    struct cvor L2 = { 0, NULL };
    struct cvor U = { 0, NULL };
    struct cvor S = { 0, NULL };

    UnosSort(&L1, 1);
    UnosSort(&L1, 3);
    UnosSort(&L1, 5);
    UnosSort(&L1, 7);

    UnosSort(&L2, 3);
    UnosSort(&L2, 4);
    UnosSort(&L2, 5);
    UnosSort(&L2, 8);

    printf("Lista 1: "); 
    Ispis(&L1);
    printf("\nLista 2: ");
    Ispis(&L2);

    Unija(&L1, &L2, &U);
    printf("\nUnija je: "); 
    Ispis(&U);

    Presjek(&L1, &L2, &S);
    printf("\nPresjek je: "); 
    Ispis(&S);

    BrisiSve(&L1);
    BrisiSve(&L2);
    BrisiSve(&U);
    BrisiSve(&S);
    return 0;
}
