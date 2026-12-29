#include <stdio.h>      //Temel input output kutuphanesini ekler.

typedef struct          //typedef sozcugu ile Anket yazarken basina struct yazmamiza gerek kalmaz.
{
    int puanlar[8][10]; //8 satirli 10 sutunlu puan dizimizi olusturuyoruz. (8 urun, 10 aile)
    int urunler[8];     //Her urunun aldigi toplam puani tutan dizi
    int aileler[10];    //Her ailenin verdigi toplam puani tutan dizi
}Anket;                 //Butun dizileri tek bir cati altinda toplayan Anket isimli struct'i yaziyoruz.

int main()              //ana fonksiyon
{
    Anket a;            //Anket turunde bir a degiskeni olusturuyoruz.
    a = (Anket){0};     //Icindeki dizilerin elemanlarini cop degerlerden kurtulmak icin sifira esitliyoruz.
    Anket *p = &a;      //a degiskeninin icindeki alanlara ulasabilmek icin p adinda bir pointer olusturuyoruz.
    char giris[40],cikis[40];       //Puan ve sonuc dosyalarinin isimleri icin char dizisi(String) olusturuyoruz.
    int maxUrun = 0;
    int minAile = 0;    //En cok begenilen urunun ve en az begenen ailenin indisini tutan degiskenleri olusturuyoruz.
    FILE *fp;           //Bir dosya pointer'i olusturuyoruz.

    printf("Puanlarin tutuldugu dosyanin adini giriniz : ");
    scanf("%s", giris);     //Kullanicidan puan dosyasinin adini girmesini istiyoruz.(puanlar.txt)

    fp = fopen(giris, "r");     //Puan dosyasini okuma modunda aciyoruz.

    if (fp == NULL)     //Eger puan dosyasi bulunamazsa veya acilamazsa bu if blogu ile programi sonlandiririz.
    {
        printf("puan dosyasi acilamadi!\n");
        return 1;       //Programin 1 kodu ile bitmesi hatali bittigini ifade eder.
    }

    printf("Sonuclar hangi dosyaya kaydedilsin : ");
    scanf("%s", cikis);       //Kullanicidan sonuc dosyasinin adini girmesini istiyoruz. (sonuc.txt)


    for (int i = 0; i < 8; i++)     //Puan dosyasindaki puan matrisini okutup urun ve aile toplamlarini hesaplatiyoruz.
    {
        for (int j = 0; j < 10; j++)
        {
            fscanf(fp, "%d", &p->puanlar[i][j]);
            p->urunler[i] += p->puanlar[i][j];      // i. urunun toplam puanini arttiriyoruz.
            p->aileler[j] += p->puanlar[i][j];      // j. ailenin verdigi toplam puani arttiriyoruz.
        }
    }
    fclose(fp);     //Puan dosyasini kapatiyoruz.

    for (int i = 0; i < 8; i++)     //En yuksek puani alan urunun indisini buluyoruz.
        if (p->urunler[i] > p->urunler[maxUrun])
        {
            maxUrun = i;
        }
    for (int j = 0; j < 10; j++)    //En dusuk toplam puani veren ailenin indisini buluyoruz.
        if (p->aileler[j] < p->aileler[minAile])
        {
            minAile = j;
        }

    fp = fopen(cikis, "w");     //Sonuc dosyasini yazma modunda aciyoruz.

    if (fp == NULL)         //Sonuc dosyasi olusturulamazsa hata verip cikiyoruz.
    {
        printf("sonuc dosyasi olusturulamadi!\n");
        return 1;
    }

    fprintf(fp,"En cok begenilen urun numarasi: %d\n", maxUrun + 1);   // Dizi indisleri 0'dan basladigi icin
    fprintf(fp,"En az begenen aile numarasi: %d\n",minAile + 1);       // +1 ekletip yazdiriyoruz.
    fclose(fp);     // Sonuc dosyasini kaydedip kapatiyoruz.
    printf("------------------------------------\n");
    printf("%s dosyasi basarili bir sekilde olusturuldu\n", cikis);

    return 0;   //Programin basarili bir sekilde bittigini ifade eder.
}