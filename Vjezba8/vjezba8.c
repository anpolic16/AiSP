#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct el* Pozicija;
typedef struct el {
    float broj;
    Pozicija next;
} element;

int push(Pozicija head, float x)
{
    Pozicija novi = (Pozicija)malloc(sizeof(element));
    if (novi == NULL) {
        printf("Greska kod alokacije!\n");
        return -1;
    }

    novi->broj = x;
    novi->next = head->next;
    head->next = novi;
}

float pop(Pozicija head)
{
    Pozicija temp;
    float x;

    if (head->next == NULL) {
        printf("Greska, stog je prazan!\n");
        return -1;
    }

    temp = head->next;
    x = temp->broj;
    head->next = temp->next;
    free(temp);
    return x;
}

int main()
{
    FILE* dat;
    char ime[50];
    char s[30];
    float a, b, rez;
    element head;
    head.next = NULL;

    printf("Unesi ime datoteke: ");
    scanf("%s", ime);

    dat = fopen(ime, "r");
    if (dat == NULL) {
        printf("Datoteka ne postoji!\n");
        return -1;
    }

    while (fscanf(dat, "%s", s) == 1) {
        if (strlen(s) == 1 && (s[0] == '+' || s[0] == '-' || s[0] == '*' || s[0] == '/')) {
            b = pop(&head);
            a = pop(&head);

            if (s[0] == '+')
                rez = a + b;
            else if (s[0] == '-')
                rez = a - b;
            else if (s[0] == '*')
                rez = a * b;
            else {
                if (b == 0) {
                    printf("Dijeljenje s nulom!\n");
                    fclose(dat);
                    return -1;
                }
                rez = a / b;
            }
            push(&head, rez);
        }
        else {
            float broj;
            sscanf(s, "%f", &broj);
            push(&head, broj);
        }
    }

    fclose(dat);

    rez = pop(&head);

    if (head.next != NULL) {
        printf("Izraz nije ispravan!\n");
        return -1;
    }

    printf("Rezultat je: %f\n", rez);
    return 0;
}
