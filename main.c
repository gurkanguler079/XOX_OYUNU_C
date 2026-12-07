#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// OYUN TAHTASINI OLUŞTURAN DİZİ
char oyunTahtasi[3][3] = {
    {'1','2','3'},
    {'4','5','6'},
    {'7','8','9'}
};

int oyunModu, oyunSayaci = 0;

// FONKSİYON PROTOTİPLERİ
void ekraniTemizle();
void tahtaCiz();
void tahtaSifirla();
void ikiKisilikOyun();
void bilgisayaraKarsiOyun();
int kazananKontrol();
int guvenliSayiAl();
void bekle();

int main() {
    srand(time(NULL)); // Bilgisayarın rastgele hamleleri için tohumlama

    while (1) {
        tahtaSifirla();
        ekraniTemizle();
        printf(">>>> XOX OYUNU <<<<<<\n");
        printf("[Gürkan Güler tarafından kodlandı]\n\n");
        printf("[1]. İki Kişilik Oyun (Aynı Cihaz)\n");
        printf("[2]. Bilgisayara Karşı Oyun\n");
        printf("[0]. Çıkış\n");
        printf("\n[+] Oyun Modunu Seçiniz ---> ");
        
        oyunModu = guvenliSayiAl();

        if (oyunModu == 1) {
            ikiKisilikOyun();
        } 
        else if (oyunModu == 2) {
            bilgisayaraKarsiOyun();
        } 
        else if (oyunModu == 0) {
            printf("Oyundan çıkılıyor...\n");
            break;
        } 
        else {
            printf("[-] Geçersiz seçim! Lütfen 0, 1 veya 2 giriniz.\n");
            bekle();
        }
    }

    return 0;
}

void ekraniTemizle() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
    fflush(stdout);
}

void tahtaSifirla() {
    char baslangic = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            oyunTahtasi[i][j] = baslangic++;
        }
    }
    oyunSayaci = 0;
}

void tahtaCiz() {
    printf("\n");
    printf("  ┌───┬───┬───┐\n");

    for (int i = 0; i < 3; i++) {
        printf("  │");
        for (int j = 0; j < 3; j++) {
            printf(" %c │", oyunTahtasi[i][j]);
        }
        printf("\n");

        if (i < 2) {
            printf("  ├───┼───┼───┤\n");
        }
    }
    // Eksik olan alt çerçeve eklendi
    printf("  └───┴───┴───┘\n");
}

// Harf girildiğinde sonsuz döngüyü önleyen güvenli giriş fonksiyonu
int guvenliSayiAl() {
    int sayi;
    while (scanf("%d", &sayi) != 1) {
        printf("[-] Hatalı giriş! Lütfen sadece rakam giriniz ---> ");
        while (getchar() != '\n'); // Tampon belleği temizle
    }
    while (getchar() != '\n'); // Kalan Enter karakterini temizle
    return sayi;
}

void bekle() {
    printf("Devam etmek için Enter'a basın...");
    fflush(stdout);
    getchar();
}

int kazananKontrol() {
    // Satır ve Sütun kontrolleri
    for (int i = 0; i < 3; i++) {
        if (oyunTahtasi[i][0] == oyunTahtasi[i][1] && oyunTahtasi[i][1] == oyunTahtasi[i][2]) return 1;
        if (oyunTahtasi[0][i] == oyunTahtasi[1][i] && oyunTahtasi[1][i] == oyunTahtasi[2][i]) return 1;
    }
    // Çapraz kontroller
    if (oyunTahtasi[0][0] == oyunTahtasi[1][1] && oyunTahtasi[1][1] == oyunTahtasi[2][2]) return 1;
    if (oyunTahtasi[0][2] == oyunTahtasi[1][1] && oyunTahtasi[1][1] == oyunTahtasi[2][0]) return 1;

    return 0;
}

void ikiKisilikOyun() {
    int hamle, satir, sutun;
    char aktifOyuncu;

    while (oyunSayaci < 9) {
        ekraniTemizle();
        tahtaCiz();
        aktifOyuncu = (oyunSayaci % 2 == 0) ? 'X' : 'O';
        
        printf("\n[Sıra: %c] LÜTFEN HAMLENİZİ GİRİNİZ (1-9) ---> ", aktifOyuncu);
        hamle = guvenliSayiAl();

        if (hamle < 1 || hamle > 9) {
            printf("[-] Lütfen 1 ile 9 arasında geçerli bir sayı giriniz!\n");
            bekle();
            continue;
        }

        satir = (hamle - 1) / 3;
        sutun = (hamle - 1) % 3;

        // Dolu kare kontrolü
        if (oyunTahtasi[satir][sutun] == 'X' || oyunTahtasi[satir][sutun] == 'O') {
            printf("[-] Bu kare zaten dolu! Başka bir yer seçiniz.\n");
            bekle();
            continue;
        }

        oyunTahtasi[satir][sutun] = aktifOyuncu;
        oyunSayaci++;

        if (kazananKontrol()) {
            ekraniTemizle();
            tahtaCiz();
            printf("\n>>> TEBRİKLER! OYUNCU '%c' KAZANDI! <<<\n\n", aktifOyuncu);
            bekle();
            return;
        }
    }

    ekraniTemizle();
    tahtaCiz();
    printf("\n>>> OYUN BERABERE BİTTİ! <<<\n\n");
    bekle();
}

void bilgisayaraKarsiOyun() {
    int hamle, satir, sutun;

    while (oyunSayaci < 9) {
        ekraniTemizle();
        tahtaCiz();

        if (oyunSayaci % 2 == 0) {
            // Oyuncunun sırası (X)
            printf("\n[Sizin Sıranız: X] HAMLENİZİ GİRİNİZ (1-9) ---> ");
            hamle = guvenliSayiAl();

            if (hamle < 1 || hamle > 9) {
                printf("[-] Lütfen 1 ile 9 arasında geçerli bir sayı giriniz!\n");
                bekle();
                continue;
            }

            satir = (hamle - 1) / 3;
            sutun = (hamle - 1) % 3;

            if (oyunTahtasi[satir][sutun] == 'X' || oyunTahtasi[satir][sutun] == 'O') {
                printf("[-] Bu kare zaten dolu! Başka bir yer seçiniz.\n");
                bekle();
                continue;
            }

            oyunTahtasi[satir][sutun] = 'X';
        } 
        else {
            // Bilgisayarın sırası (O) - Boş bir kare bulana kadar rastgele seçer
            do {
                hamle = (rand() % 9) + 1;
                satir = (hamle - 1) / 3;
                sutun = (hamle - 1) % 3;
            } while (oyunTahtasi[satir][sutun] == 'X' || oyunTahtasi[satir][sutun] == 'O');

            oyunTahtasi[satir][sutun] = 'O';
        }

        oyunSayaci++;

        if (kazananKontrol()) {
            ekraniTemizle();
            tahtaCiz();
            if ((oyunSayaci - 1) % 2 == 0) {
                printf("\n>>> TEBRİKLER! BİLGİSAYARI YENDİNİZ! <<<\n\n");
            } else {
                printf("\n>>> BİLGİSAYAR KAZANDI! <<<\n\n");
            }
            bekle();
            return;
        }
    }

    ekraniTemizle();
    tahtaCiz();
    printf("\n>>> OYUN BERABERE BİTTİ! <<<\n\n");
    bekle();
}
