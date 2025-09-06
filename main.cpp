#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024

void dosyaEsitle(const char *kaynak, const char *hedef);
void farkYaz(const char *dosya1, const char *dosya2);

int main() {
    char dosya1_isim[256], dosya2_isim[256];
    int tercih;

    printf("Karsilastiracaginiz ilk dosyanin adini girin: ");
    scanf("%255s", dosya1_isim);
    printf("Karsilastiracaginiz ikinci dosyanin adini girin: ");
    scanf("%255s", dosya2_isim);

    FILE *d1 = fopen(dosya1_isim, "r");
    FILE *d2 = fopen(dosya2_isim, "r");

    if (!d1 || !d2) {
        printf("Dosya acma hatasi!\n");
        if (d1) fclose(d1);
        if (d2) fclose(d2);
        return 1;
    }

    char line1[MAX_LINE], line2[MAX_LINE];
    int fark_var = 0;
    int satir = 1;

    while (fgets(line1, sizeof(line1), d1) && fgets(line2, sizeof(line2), d2)) {
        if (strcmp(line1, line2) != 0) {
            fark_var = 1;
            break;
        }
        satir++;
    }


    if (!fgets(line1, sizeof(line1), d1) && !fgets(line2, sizeof(line2), d2) && !fark_var) {
        printf("Dosyalar ayni.\n");
        fclose(d1);
        fclose(d2);
        return 0;
    } else {
        printf("Dosyalar farkli. Farklar ilk farkli satirda basliyor.\n");
    }

    fclose(d1);
    fclose(d2);

    printf("\nSecenekler:\n1 - Dosyalari esitle\n2 - Farklari farkli bir dosyaya kaydet\n3 - Cikis\nSeciminiz: ");
    scanf("%d", &tercih);

    switch (tercih) {
        case 1: {
            int secim;
            printf("Hangi dosyanin uzerine yazilsin? (1/2): ");
            scanf("%d", &secim);
            if (secim == 1) dosyaEsitle(dosya2_isim, dosya1_isim);
            else if (secim == 2) dosyaEsitle(dosya1_isim, dosya2_isim);
            else printf("Hatali giris!\n");
            break;
        }
        case 2:
            farkYaz(dosya1_isim, dosya2_isim);
            break;
        case 3:
            printf("Cikis yapiliyor...\n");
            break;
        default:
            printf("Gecersiz secim!\n");
            break;
    }

    return 0;
}

void dosyaEsitle(const char *kaynak, const char *hedef) {
    FILE *src = fopen(kaynak, "r");
    FILE *dst = fopen(hedef, "w");

    if (!src || !dst) {
        printf("Dosya esitleme islemi gerceklestirilemedi!\n");
        if (src) fclose(src);
        if (dst) fclose(dst);
        return;
    }

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), src)) {
        fputs(line, dst);
    }

    printf("Dosyalar basariyla esitlendi.\n");

    fclose(src);
    fclose(dst);
}

void farkYaz(const char *dosya1, const char *dosya2) {
    FILE *d1 = fopen(dosya1, "r");
    FILE *d2 = fopen(dosya2, "r");

    if (!d1 || !d2) {
        printf("Dosya acma hatasi!\n");
        if (d1) fclose(d1);
        if (d2) fclose(d2);
        return;
    }

    char fark_dosya[256];
    printf("Olusturulacak dosyanin adini girin: ");
    scanf("%255s", fark_dosya);

    FILE *fark = fopen(fark_dosya, "w");
    if (!fark) {
        printf("Fark dosyasi olusturulamadi!\n");
        fclose(d1);
        fclose(d2);
        return;
    }

    char line1[MAX_LINE], line2[MAX_LINE];
    int satir = 1;

    while (1) {
        char *l1 = fgets(line1, sizeof(line1), d1);
        char *l2 = fgets(line2, sizeof(line2), d2);

        // Dosyalarýn ikisi de bitti
        if (!l1 && !l2) break;

        // Satýr sonlarýný temizle
        if (l1) line1[strcspn(line1, "\r\n")] = 0;
        if (l2) line2[strcspn(line2, "\r\n")] = 0;

        if (l1 && l2) {
            if (strcmp(line1, line2) != 0) {
                fprintf(fark, "Satir %d farkli:\n%s: %s\n%s: %s\n\n",
                        satir, dosya1, line1, dosya2, line2);
            }
        } else if (l1 && !l2) {
            fprintf(fark, "Satir %d sadece %s dosyasinda var: %s\n",
                    satir, dosya1, line1);
        } else if (!l1 && l2) {
            fprintf(fark, "Satir %d sadece %s dosyasinda var: %s\n",
                    satir, dosya2, line2);
        }

        satir++;
    }

    printf("Farklar '%s' dosyasina yazildi.\n", fark_dosya);

    fclose(d1);
    fclose(d2);
    fclose(fark);
}


