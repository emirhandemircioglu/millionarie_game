//Gerekli kutuphaneleri ekledim
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 1908

//Yarismacilarin bilgisini tutan struct tanimladim.
typedef struct {
    char name[40];
    char lastName[40];
    int account;
} Yarismacilar;


//Rastgele sayi uretme fonksiyonu
int randNumber();
//Rastgele soru secme fonksiyonu 
int randQuestion(FILE *, int, int, int, int *, int *, Yarismacilar *);
//Yari yariya jokerinde siklari eleme fonksiyonu
void eliminateWrongAnswers(char *answers[], char correctAnswer, int *eliminatedAnswers);
//Yarismacilari txt dosyasina kaydetme fonksiyonu
void saveWinnerInfo(Yarismacilar *yarismaci, int prize);
//Yarisma sonuclarini gosterme fonksiyonu
void displayReport();

int main() {
    srand(time(NULL)); // Rasgele sayi ureticisini baslat

    while (1) { // Sonsuz dongu ile menüye surekli don
        int choice;
        printf("\n===========================================\n");
        printf("       KIM MILYONER OLMAK ISTER?\n");
        printf("===========================================\n");
        printf("1. Yeni Oyun Baslat\n");
        printf("2. Raporlari Goruntule\n");
        printf("3. Cikis\n");
        printf("Seciminiz: ");
        scanf("%d", &choice);

        if (choice == 3) {
            printf("Program sonlandiriliyor. Gorusmek uzere!\n");
            break; // Programdan cik
        } else if (choice == 2) {
            displayReport();
            continue; // Menüye don
        } else if (choice != 1) {
            printf("Gecersiz secim! Lutfen 1, 2 veya 3 secin.\n");
            continue; // Menuye don
        }

        // choice == 1 ise oyun baslar
        FILE *fptr = fopen("question.txt", "r");
        if (fptr == NULL) {
            perror("Dosya acilamadi");
            continue; // Hata olursa menuye don
        }

        int soruZorlugu = 1; // Baslangicta soru zorlugu 1
        int i = 0;
        int correctAnswers = 0;
        int prize = 0;
        int doubleAnswerJoker = 1; // Cift cevap jokeri
        int halfHalfJoker = 1; // Yari Yariya jokeri

        Yarismacilar yarismaci;

        printf("Lutfen isminizi girin: ");
        scanf("%s", yarismaci.name);

        printf("Lutfen soyadinizi girin: ");
        scanf("%s", yarismaci.lastName);

        while (soruZorlugu <= 12) {
            int num = randNumber();
            int result = randQuestion(fptr, num, soruZorlugu, i + 1, &doubleAnswerJoker, &halfHalfJoker, &yarismaci);
            if (result == 1) {
                correctAnswers++;
                switch (correctAnswers) {
                    case 1:  prize = 2000; break;
                    case 2:  prize = 5000; break;
                    case 3:  prize = 7500; break;
                    case 4:  prize = 10000; break;
                    case 5:  prize = 20000; break;
                    case 6:  prize = 30000; break;
                    case 7:  prize = 50000; break;
                    case 8:  prize = 100000; break;
                    case 9:  prize = 200000; break;
                    case 10: prize = 300000; break;
                    case 11: prize = 500000; break;
                    case 12: prize = 1000000; break;
                    default: prize = 0;
                }
                soruZorlugu++; // Bir sonraki sorunun zorluğunu arttır.
                i++;
                printf("\n");
            if (i >= 12) {
                printf("Tebrikler! Tüm soruları doğru cevapaladınız!\n");
                    printf("Kazandığınız ödül: %d TL\n", prize);
                break;
                }
                //Oyun bitince bittiğini ve yarışmacı skorunu göster.
            } else if (result == -1) {
                printf("\nOyun sonlandı. Ödülünüz: %d TL\n", prize);
                break;
            } else if (result == -2) {
                prize = 50000;
                printf("\nÖdülünüz 50000 TL'ye düşürüldü. Ödülünüz: %d TL\n", prize);
                break;
            } else if (result == -3) {
                prize = 5000;
                printf("\nÖdülünüz 5000 TL'ye düşürüldü. Ödülünüz: %d TL\n", prize);
                break;
            } else if (result == -4) {
                prize = 0;
                printf("\nÖdülünüz 0 TL'ye düşürüldü. Ödülünüz: %d TL\n", prize);
                break;
            } else if (result == -5) {
                printf("\nOyundan çekildiniz. Ödülünüz: %d TL\n", prize);
                break;
            }
        }
        
        fclose(fptr);

        // Yarismaci bilgilerini kaydet.
        saveWinnerInfo(&yarismaci, prize);
        
        // Oyun bitti, menüye don
    }

    return 0;
}

int randQuestion(FILE *fptr, int num, int istenenZorluk, int soruNumarasi, int *ciftCevapJoker, int *yariYariyaJoker, Yarismacilar *yarismaci) {
    char answer1[50], answer2[50];
    char dogru[50];
    rewind(fptr);
    char satir[MAX];
    char *cevaplar[4];
    int eliminatedAnswers[2] = {-1, -1}; 

    int lineCounter = 0; //fgets fonksiyonun dosyadan okudugu satir sayisi
    while (fgets(satir, MAX, fptr) != NULL) {
        //linecounter ile randnumber fonksiyonundan gelen num esit oldugunda
        if (lineCounter == num) {
            char *token = strtok(satir, ",");
            int j = 0;
            int zorluk = 0;

            while (token != NULL) {
                if (j == 1) {
                    //Sorunun zorlugu uygun degilse 0 doner ve tekrar arama yapilir.
                    zorluk = atoi(token);
                    if (zorluk != istenenZorluk) {
                        return 0; 
                    }
                } else if (j == 2) {
                    printf("Soru %d: %s\n", soruNumarasi, token);
                } else if (j == 3) {
                    //strdup ile soru seceneklerini cevaplar dizisine kopyalar.
                    printf("A: %s\n", token);
                    cevaplar[0] = strdup(token);
                } else if (j == 4) {
                    printf("B: %s\n", token);
                    cevaplar[1] = strdup(token);
                } else if (j == 5) {
                    printf("C: %s\n", token);
                    cevaplar[2] = strdup(token);
                } else if (j == 6) {
                    printf("D: %s\n", token);
                    cevaplar[3] = strdup(token);
                } else if (j == 7) {
                    strcpy(dogru, token);
                }
                //Satirdaki bilgileri virgul gelince ayir.
                token = strtok(NULL, ",");
                j++;
            }

            // Yari Yariya Jokeri ve Cift Cevap Jokeri mesajlari
            if (*ciftCevapJoker > 0 && *yariYariyaJoker > 0) {
                printf("Cevabınızı giriniz (0'a basarak çekilebilirsiniz, 'cift' yazarak çift cevap jokerini kullanabilirsiniz, 'yari' yazarak yarı yarıya jokerini kullanabilirsiniz): ");
            } else if (*ciftCevapJoker > 0) {
                printf("Cevabınızı giriniz (0'a basarak çekilebilirsiniz, 'cift' yazarak çift cevap jokerini kullanabilirsiniz, yarı yarıya jokeriniz kalmadı): ");
            } else if (*yariYariyaJoker > 0) {
                printf("Cevabınızı giriniz (0'a basarak çekilebilirsiniz, 'yari' yazarak yarı yarıya jokerini kullanabilirsiniz, çift cevap jokeriniz kalmadı): ");
            } else {
                printf("Cevabınızı giriniz (0'a basarak çekilebilirsiniz, çift cevap ve yarı yarıya jokerleriniz kalmadı): ");
            }

            scanf("%s", answer1);

            //Eger yarismaci 0'a basarsa cekilsin
            if (strcmp(answer1, "0") == 0) {
                return -5; 
            
            //Eger yarismaci cift yazarsa cift cevap jokerini kullansin
            } else if (strcmp(answer1, "cift") == 0 && *ciftCevapJoker > 0) {
                *ciftCevapJoker -= 1; 
                printf("Joker kullanıldı! İki cevap hakkınız var.\n");
                printf("İlk cevabınızı giriniz: ");
                scanf("%s", answer1);
                if (strcmp(dogru, answer1) == 0) {
                    printf("\nCevap doğru!\n");
                    printf("\nDoğru cevap: %s\n", dogru);
                    return 1;
                } else {
                    printf("İkinci cevabınızı giriniz: ");
                    scanf("%s", answer2);
                    if (strcmp(dogru, answer2) == 0) {
                        printf("\nCevap doğru!\n");
                        printf("\nDoğru cevap: %s\n", dogru);
                        return 1;
                    } else {
                        printf("\nYanlış cevap verildi.\n");
                        printf("\nDoğru cevap: %s\n", dogru);
                        if (soruNumarasi > 8) {
                            return -2; // 50000 TL garantili odul seviyesinde yanlis cevap verilirse
                        } else if (soruNumarasi > 2) {
                            return -3; // 5000 TL garantili odul seviyesinde yanlis cevap verilirse
                        } else if (soruNumarasi <= 2) {
                            return -4; // 5000 TL alti odul seviyesinde yanlis cevap verilirse
                        } else {
                            return -1; // Yanlis cevap verildiginde -1 dondur
                        }
                    }
                }

                //Eger yarismaci yari yazarsa yari yariya jokerini kullansin
            } else if (strcmp(answer1, "yari") == 0 && *yariYariyaJoker > 0) {
                *yariYariyaJoker -= 1; // Yari Yariya jokerini kullan
                eliminateWrongAnswers(cevaplar, dogru[0], eliminatedAnswers);
                printf("Yarı Yarıya jokeri kullanıldı! Kalan cevaplar:\n");
                //eliminateWrongAnswers fonksiyonunda diziye atilan cevaplari yazdir.
                for (int i = 0; i < 4; i++) {
                    if (i == eliminatedAnswers[0] || i == eliminatedAnswers[1]) {
                        printf("%c: %s\n", 'A' + i, cevaplar[i]);
                    }
                }
                printf("Cevabınızı giriniz: ");
                scanf("%s", answer1);
                if (strcmp(dogru, answer1) == 0) {
                    printf("\nCevap doğru!\n");
                    printf("\nDoğru cevap: %s\n", dogru);
                    return 1;
                } else {
                    printf("\nYanlış cevap verildi.\n");
                    printf("\nDoğru cevap: %s\n", dogru);
                    if (soruNumarasi > 8) {
                        return -2; // 50000 TL garantili odul seviyesinde yanlis cevap verilirse
                    } else if (soruNumarasi > 2) {
                        return -3; // 5000 TL garantili odul seviyesinde yanlis cevap verilirse
                    } else if (soruNumarasi <= 2) {
                        return -4; // 5000 TL alti odul seviyesinde yanlis cevap verilirse
                    } else {
                        return -1; // Yanlis cevap verildiginde -1 dondur
                    }
                }
            } else {
                if (strcmp(dogru, answer1) == 0) {
                    printf("\nCevap doğru!\n");
                    printf("\nDoğru cevap: %s\n", dogru);
                    return 1;
                } else {
                    printf("\nYanlış cevap verildi.\n");
                    printf("\nDoğru cevap: %s\n", dogru);
                    if (soruNumarasi > 8) {
                        return -2; // 50000 TL garantili odul seviyesinde yanlis cevap verilirse
                    } else if (soruNumarasi > 2) {
                        return -3; // 5000 TL garantili odul seviyesinde yanlis cevap verilirse
                    } else if (soruNumarasi <= 2) {
                        return -4; // 5000 TL alti odul seviyesinde yanlis cevap verilirse
                    } else {
                        return -1; // Yanlis cevap verildiginde -1 dondur
                    }
                }
            }
        }
        lineCounter++;
    }
    return -1; // Baska bir sonuc yoksa -1 dondur
}

//Rastgele sayi uret
int randNumber() {
    return rand() % MAX;
}

//Yari yariya jokerinde yanlis cevaplari eleme fonksiyonu
void eliminateWrongAnswers(char *answers[], char correctAnswer, int *eliminatedAnswers) {
    //Dogru cevabin ASCII kodundan A harfinin ASCII kodunu cikar.
    int correctIndex = correctAnswer - 'A';
    int wrongOptions[3];
    int k = 0;

    for (int i = 0; i < 4; i++) {
        //i değeri correctIndex e esit degilse onu yanlis cevaplara ata.
        if (i != correctIndex) {
            wrongOptions[k] = i;
            k++;
        }
    }

    //Yanlis cevaplardan rastgele secmek icin sayi uret
    int remove1 = rand() % 3;
    //Yanlis cevaplardan birini ve dogru cevabi bir diziye ata.
    eliminatedAnswers[0] = wrongOptions[remove1];
    eliminatedAnswers[1] = correctIndex; 
}

//Dosya ac ve yarismaci bilgilerini oraya yaz.
void saveWinnerInfo(Yarismacilar *yarismaci, int prize) {
    //winner.txt isminde bir dosya ac.
    FILE *winnersFile = fopen("winners.txt", "a");
    if (winnersFile == NULL) {
        perror("Dosya acilamadi");
        exit(EXIT_FAILURE);
    }

    //Yarismaci bilgilerini dosyaya yazdir.
    fprintf(winnersFile, "Isim: %s %s, Odul: %d TL\n", yarismaci->name, yarismaci->lastName, prize);

    fclose(winnersFile);
}

void displayReport() {
    //winners.txt dosyasini ac.
    FILE *file = fopen("winners.txt", "r");
    if (file == NULL) {
        perror("Dosya acilamadi");
        return;
    }

    //Dosyayi 200 satir boyunca oku ve bilgileri yazdir.
    char line[200];
    printf("Önceki yarışmacılar ve kazandıkları ödüller:\n");
    while (fgets(line, sizeof(line), file) != NULL) {
    printf("%s", line);
    }
}
