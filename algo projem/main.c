/*
1. Basla.
2. Ders adi, odev tarihi, deneme sonuclari icin degiskenleri tanimla.
3. Verileri saklamak icin dosyayi ac.
4. Kullaniciya menuyu goster:
   - Yeni Gorev Ekle
   - Tamamlananlari Isaretle
   - Teslim Tarihi Kontrolu (Uyari sistemi)
   - Deneme Sonucu ve Grafik
   - Cikis
5. Kullanicidan bir secim yapmasini iste.
6. Eger secim "Yeni Gorev Ekle" ise: Kullanicidan ders ve odev bilgisini al, kaydet.
7. Eger secim "Tamamlananlari Isaretle" ise: Gorevi bul ve yapildi olarak guncelle.
8. Eger secim "Teslim Tarihi Kontrolu" ise: Tarihi yaklasanlari bul ve ekrana uyari yaz.
9. Eger secim "Deneme Sonucu ve Grafik" ise: Sonuclari al, basit ilerleme durumunu goster.
10. Eger secim "Cikis" ise: Dosyalari kapat ve programi bitir.
11. Cikis yapilmadigi surece menuyu tekrar goster (Dongu).
12. Bitir.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    FILE *dosya;
    
    char dersAdlari[5][20] = {"Matematik", "Fizik", "Algoritma", "Ingilizce", "Turk Dili"};
    char odevKonusu[100];
    char ogrenciAd[30];

    int notlar[5][2]; 
    float ortalamalar[5];
    
    int secim;     
    int i, j;      
    int notGirisYapildi = 0; 

    printf("Lutfen Ogrenci Adini Giriniz: ");
    gets(ogrenciAd);

    do {
        printf("\n==========================================\n");
        printf("   DERS VE ODEV TAKIP SISTEMI (%s)\n", ogrenciAd);
        printf("==========================================\n");
        printf("1. Not Girisi Yap (Vize-Final)\n");
        printf("2. Not Durumunu Listele\n");
        printf("3. Yeni Odev Ekle\n");
        printf("4. Odevleri Dosyadan Oku\n");
        printf("5. Cikis\n");
        printf("Seciminiz: ");
        scanf("%d", &secim);
        
        getchar();

        switch (secim) {
            case 1:
                printf("\n--- NOT GIRISI (Vize / Final) ---\n");
                for(i = 0; i < 5; i++) {
                    printf("%s Dersi Icin Notlar:\n", dersAdlari[i]);
                    
                    printf("\tVize: ");
                    scanf("%d", &notlar[i][0]);
                    
                    if(notlar[i][0] < 0 || notlar[i][0] > 100) {
                        printf("\tHatali not girdiniz! 0 kabul edildi.\n");
                        notlar[i][0] = 0;
                    }

                    printf("\tFinal: ");
                    scanf("%d", &notlar[i][1]);
                    
                    if(notlar[i][1] < 0 || notlar[i][1] > 100) {
                        printf("\tHatali not girdiniz! 0 kabul edildi.\n");
                        notlar[i][1] = 0;
                    }
                }
                notGirisYapildi = 1; 
                printf("\nNotlar basariyla matrise kaydedildi!\n");
                break;

            case 2:
                if (notGirisYapildi == 0) {
                    printf("\nUYARI: Henuz not girisi yapmadiniz! Once 1'i secin.\n");
                } else {
                    printf("\n--- GENEL DURUM RAPORU ---\n");
                    printf("%-15s %-10s %-10s %-10s\n", "DERS", "VIZE", "FINAL", "ORTALAMA");
                    printf("--------------------------------------------------\n");
                    
                    for(i = 0; i < 5; i++) {
                        ortalamalar[i] = (notlar[i][0] * 0.4) + (notlar[i][1] * 0.6);
                        
                        printf("%-15s %-10d %-10d %-10.2f\n", 
                               dersAdlari[i], notlar[i][0], notlar[i][1], ortalamalar[i]);
                    }
                }
                break;

            case 3:
                dosya = fopen("odevler.txt", "a");
                if (dosya == NULL) {
                    printf("Dosya olusturma hatasi!\n");
                } else {
                    printf("\nEklenecek Odev/Gorev: ");
                    gets(odevKonusu);
                    
                    fprintf(dosya, "%s - %s\n", ogrenciAd, odevKonusu);
                    printf("Odev dosyaya kaydedildi.\n");
                    
                    fclose(dosya);
                }
                break;
                
            case 4:
                dosya = fopen("odevler.txt", "r");
                if (dosya == NULL) {
                    printf("\nKayitli odev bulunamadi.\n");
                } else {
                    printf("\n--- KAYITLI ODEVLER ---\n");
                    char karakter;
                    while ((karakter = fgetc(dosya)) != EOF) {
                        printf("%c", karakter);
                    }
                    fclose(dosya);
                    printf("\n-----------------------\n");
                }
                break;

            case 5:
                printf("Programdan cikiliyor... Basarilar!\n");
                break;

            default:
                printf("Gecersiz secim! Lutfen tekrar deneyin.\n");
        }

    } while (secim != 5); 

    return 0;
}
