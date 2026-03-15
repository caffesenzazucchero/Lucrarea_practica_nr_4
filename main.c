#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_SIZE 100
//structura care reprezinta o operatiune bancara citita din fisier
typedef struct {
    int cod_banca;   // codul bancii
    long cod_client;  // codul clientului
    char data[11];     //data operatiunii
    double suma;       // suma operatiunii
} OperatiuneBancara;
// structura pentru rezultatul procesarii (1 rand per client + total banca)
typedef struct {
    int cod_banca;    // codul bancii
    long cod_client;  // codul clientului
    double suma;       // suma totala
} Rezultat;

OperatiuneBancara ops[MAX_SIZE];
int sizeOps = 0;
Rezultat results[MAX_SIZE * 2];
int sizeRez = 0;
// adauga o operatiune in lista de operatii
void adauga_in_lista(OperatiuneBancara operatiune)
{
    if (sizeOps == MAX_SIZE)
    {
        printf("Lista este plina");
        return;
    }
    ops[sizeOps] = operatiune;
    sizeOps++;
}
// afiseaza toate operatiunile citite din fisier
void afiseaza_lista()
{
    if (sizeOps == 0)
    {
        printf("Lista este goala.");
        return;
    }
    for (int i = 0; i < sizeOps; ++i)
    {
        printf("Banca: %d, Client: %ld, Data: %s, Suma: %.3f\n",
               ops[i].cod_banca, ops[i].cod_client, ops[i].data, ops[i].suma);
    }
}
void citeste_operatiuni(const char* filename)
{
    FILE *fp;
    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("A aparut o eroare la deschiderea fisierului.");
        return;
    }
    OperatiuneBancara op;
    char line[100];
    while (fgets(line, sizeof(line), fp))
    {
        char cod_banca[6];
        strncpy(cod_banca, line, 5);
        cod_banca[5] = '\0';
        op.cod_banca = atoi(cod_banca);

        char cod_client[11];
        strncpy(cod_client, line + 5, 10);
        cod_client[10] = '\0';
        op.cod_client = atol(cod_client);

        strncpy(op.data, line + 15, 10);
        op.data[10] = '\0';

        char suma[17];
        strncpy(suma, line + 25, 16);
        suma[16] = '\0';
        for (int i = 0; i < strlen(suma); i++)
        {
            if (suma[i] == ',')
            {
                suma[i] = '.';
            }
        }
        op.suma = atof(suma);

        adauga_in_lista(op);
    }
    fclose(fp);
}
// proceseaza lista si calculeaza
void proceseaza_date()
{
    if (sizeOps == 0) return;

    int bancaCurenta = ops[0].cod_banca;
    long clientCurent = ops[0].cod_client;
    double sumaClient = 0;
    double sumaBanca = 0;

    for (int i = 0; i < sizeOps; i++)
    {
        if (ops[i].cod_banca != bancaCurenta || ops[i].cod_client != clientCurent)
        {
            // salvam totalul clientului curent
            results[sizeRez].cod_banca = bancaCurenta;
            results[sizeRez].cod_client = clientCurent;
            results[sizeRez].suma = sumaClient;
            sizeRez++;

            // daca s-a schimbat banca, scriem randul cu 9999999999
            if (ops[i].cod_banca != bancaCurenta)
            {
                results[sizeRez].cod_banca = bancaCurenta;
                results[sizeRez].cod_client = 9999999999L;
                results[sizeRez].suma = sumaBanca;
                sizeRez++;
                sumaBanca = 0;
            }

            bancaCurenta = ops[i].cod_banca;
            clientCurent = ops[i].cod_client;
            sumaClient = 0;
        }

        sumaClient += ops[i].suma;
        sumaBanca += ops[i].suma;
    }
    // ultimul client si ultima banca
    results[sizeRez].cod_banca = bancaCurenta;
    results[sizeRez].cod_client = clientCurent;
    results[sizeRez].suma = sumaClient;
    sizeRez++;

    results[sizeRez].cod_banca = bancaCurenta;
    results[sizeRez].cod_client = 9999999999L;
    results[sizeRez].suma = sumaBanca;
    sizeRez++;
}
// scrie rezultatele din results in fisierul output
void scrie_rezultate_in_fisier(const char* filename)
{
    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("Eroare la deschiderea fisierului output.");
        return;
    }
    for (int i = 0; i < sizeRez; i++)
    {
        fprintf(fp, "%05d %010ld %.3f\n",
                results[i].cod_banca,
                results[i].cod_client,
                results[i].suma);
    }
    fclose(fp);
}
int main()
{
    char *filename = "operatiuni.txt";
    char *filename2 = "output.txt";
    citeste_operatiuni(filename);
    afiseaza_lista();
    proceseaza_date();
    scrie_rezultate_in_fisier(filename2);
    return 0;
}