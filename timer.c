#include <stdio.h>


//dizilerin max boyutu
#define MAX 100

//global değişkenler
int baglamDegisimi = 0;
int sonSurec = -1;

//***********************
//*Yardımcı fonksiyonlar*
//***********************


//verileri saklama sıfırlama fonksiyonu
void veriKopyala (int n, int orjinalNo[], int orjinalGelis[], int orjinalCpu[],int no[], int gelis[], int cpu[], int bitis[], int donus[],int bekleme[], int tamamlandi[], int kalanSure[])
{
int i;

for (i = 0; i < n; i++)
    {
//roundrobin için hazırlık
kalanSure[i] = orjinalCpu[i];

//rr gereklileri saklama
no[i] = orjinalNo[i];
gelis[i] = orjinalGelis[i];
cpu[i] = orjinalCpu[i];

//sifirlama
bitis[i] = donus[i] = bekleme[i] = tamamlandi[i] = 0;


    }

}


//gantt blogunu yazdirma fonksiyonu
void ganttPrintEyle(int surecId, int baslangic, int bitis, int sifirla)
{
static int blokSayaci = 0;

//sifirlama
    if(sifirla == 1)
{
    blokSayaci = 0;
    return;
}


//baglam? kontrolu
    if (surecId != -1 )
    {
        
        if(sonSurec != surecId && sonSurec != -1) 
        {
            baglamDegisimi++;
            
        }
        
sonSurec = surecId;
}





//print ve 6 blok max
    if (surecId == -1)
{
    printf("[BOS %d-%d] ", baslangic, bitis);
}
    else
    {
    printf("[P%d %d-%d] ", surecId, baslangic, bitis);
    }


blokSayaci++;
    if (blokSayaci % 6 == 0)
{
    printf("\n");
}

}

//ortalama değer hesaplama fonksiyonu
void ortalamalar(int donus[MAX], int bekleme[MAX], int n, float *ortalamaBekleme, float *ortalamaDonus)
{
int i;
float toplamBekleme = 0;
float toplamDonus = 0;

for (i=0; i < n; i++){
    toplamBekleme = toplamBekleme + bekleme[i];
    toplamDonus = toplamDonus + donus[i];
}

*ortalamaBekleme = toplamBekleme / n;
*ortalamaDonus = toplamDonus / n;


}

//tablolari yazdirma fonksiyonu
void tabloYazdir (int n, int no[], int gelis[], int cpu[],int bitis[], int donus[], int bekleme[], float ortalamaBekleme, float ortalamaDonus)
{
int i;
puts(" Surec | Gelis |  CPU  | Bitis | Donus |Bekleme");
for (i = 0; i < n; i++){
    printf("  P%-2d  |  %3d  |  %3d  |  %3d  |  %3d  |  %3d\n", no[i], gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
}

printf("Ortalama Bekleme: %.2f\n", ortalamaBekleme);
printf("Ortalama Donus: %.2f\n", ortalamaDonus);
printf("Baglam Degisimi: %d\n", baglamDegisimi);

}



void fcfs(int n, int orjinalNo[], int orjinalGelis[], int orjinalCpu[] )
{
int no[MAX], gelis[MAX], cpu[MAX], bitis[MAX], donus[MAX], bekleme[MAX], tamamlandi[MAX], kalanSure[MAX], i, j, temp, zaman = 0, baslangic;
float ortalamaBekleme, ortalamaDonus;

printf("\n=== FCFS CIZELGELEME ===\n");

//kopyala
veriKopyala(n, orjinalNo, orjinalGelis, orjinalCpu, no, gelis, cpu, bitis, donus, bekleme, tamamlandi, kalanSure);
//sayaclari sifirla
baglamDegisimi = 0;
sonSurec = -1;
ganttPrintEyle(0, 0, 0, 1);

for (i = 0; i < n - 1; i++)
{

    for (j = 0; j < n - i -1;j++)
    {
        if(gelis[j] > gelis[j + 1] || (gelis[j] == gelis[j + 1] && no[j] > no[j + 1]))
        {
            //gelis fonk takasaı
            temp = gelis[j];
            gelis[j] = gelis[j + 1];
            gelis[j + 1] = temp;

            //cpu takasi
            temp = cpu[j];
            cpu[j] = cpu[j + 1];
            cpu[j + 1] = temp;

            temp = no[j];
            no[j] = no[j + 1];
            no[j + 1] = temp;

        }
    }


    }
for (i = 0; i < n; i++)
    {
        if (zaman < gelis[i])
        {
            ganttPrintEyle(-1, zaman, gelis[i], 0);
            zaman = gelis[i];
        }

        baslangic = zaman;
        zaman = zaman + cpu[i];
        bitis[i] = zaman;

        ganttPrintEyle(no[i], baslangic, bitis[i], 0);

        donus[i] = bitis[i] - gelis[i];
        bekleme[i] = donus[i] - cpu[i];
    }

    printf("\n");
    ortalamalar(donus, bekleme, n, &ortalamaBekleme, &ortalamaDonus);
    tabloYazdir(n, no, gelis, cpu, bitis, donus, bekleme, ortalamaBekleme, ortalamaDonus);
}



//shortest job first fonksiyonu
void sjf(int n, int orjinalNo[], int orjinalGelis[], int orjinalCpu[] )
{
int no[MAX], gelis[MAX], cpu[MAX], bitis[MAX], donus[MAX], bekleme[MAX], tamamlandi[MAX], kalanSure[MAX], i, tamamlananSayisi = 0, secilen, minCpu, zaman = 0, baslangic;
float ortalamaBekleme, ortalamaDonus;

printf("\n=== SJF CIZELGELEME ===\n");

//kopyala
veriKopyala(n, orjinalNo, orjinalGelis, orjinalCpu, no, gelis, cpu, bitis, donus, bekleme, tamamlandi, kalanSure);
//sayaclari sifirla
baglamDegisimi = 0;
sonSurec = -1;
ganttPrintEyle(0, 0, 0, 1);

while(tamamlananSayisi < n)
{
secilen = -1;
minCpu = 999999;
for (i = 0; i < n; i++)
{
    if (tamamlandi[i] == 0 && gelis[i] <= zaman)
    {
        if (cpu[i] < minCpu )
        {
            minCpu = cpu[i];
            secilen = i;


        }



    }

}

if (secilen == -1)
    {
        ganttPrintEyle(-1, zaman, zaman + 1, 0);
        zaman++;
    }
    else
    {
        baslangic = zaman;
        zaman = zaman + cpu[secilen];
        bitis[secilen] = zaman;

        ganttPrintEyle(no[secilen], baslangic, bitis[secilen], 0);

        donus[secilen] = bitis[secilen] - gelis[secilen];
        bekleme[secilen] = donus[secilen] - cpu[secilen];

        tamamlandi[secilen] = 1;
        tamamlananSayisi++;
    }

}

    printf("\n");
    ortalamalar(donus, bekleme, n, &ortalamaBekleme, &ortalamaDonus);
    tabloYazdir(n, no, gelis, cpu, bitis, donus, bekleme, ortalamaBekleme, ortalamaDonus);
}

// round robin fonksiyonu
void roundRobin(int n, int orjinalNo[], int orjinalGelis[], int orjinalCpu[], int zamanDilimi)
{
    int no[MAX], gelis[MAX], cpu[MAX], bitis[MAX], donus[MAX], bekleme[MAX], tamamlandi[MAX], kalanSure[MAX];
    int hazirKuyrugu[MAX * 10], kuyruktaMi[MAX], kuyrukBasi = 0, kuyrukSonu = 0;
    int i, j, temp, zaman = 0, tamamlananSayisi = 0, baslangic, seciliSurec, calisilanSure;
    float ortalamaBekleme, ortalamaDonus;

    printf("\n=== ROUND ROBIN CIZELGELEME (Zaman Dilimi = %d) ===\n", zamanDilimi);

    // kopyala ve sifirla
    veriKopyala(n, orjinalNo, orjinalGelis, orjinalCpu, no, gelis, cpu, bitis, donus, bekleme, tamamlandi, kalanSure);
    baglamDegisimi = 0;
    sonSurec = -1;
    ganttPrintEyle(0, 0, 0, 1);

    for (i = 0; i < n; i++)
    {
        kuyruktaMi[i] = 0;
    }

    // gelis sirasina gore ilk siralama
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (gelis[j] > gelis[j + 1] || (gelis[j] == gelis[j + 1] && no[j] > no[j + 1]))
            {
                temp = gelis[j]; gelis[j] = gelis[j + 1]; gelis[j + 1] = temp;
                temp = cpu[j]; cpu[j] = cpu[j + 1]; cpu[j + 1] = temp;
                temp = kalanSure[j]; kalanSure[j] = kalanSure[j + 1]; kalanSure[j + 1] = temp;
                temp = no[j]; no[j] = no[j + 1]; no[j + 1] = temp;
            }
        }
    }
        // 0. saniyede gelenleri kuyruga ekle
    for (i = 0; i < n; i++)
    {
        if (gelis[i] <= zaman && kuyruktaMi[i] == 0)
        {
            hazirKuyrugu[kuyrukSonu++] = i;
            kuyruktaMi[i] = 1;
        }
    }

    // kuyruk dongusu
    while (tamamlananSayisi < n)
    {
        if (kuyrukBasi == kuyrukSonu)
        {
            ganttPrintEyle(-1, zaman, zaman + 1, 0);
            zaman++;

            for (i = 0; i < n; i++)
            {
                if (gelis[i] <= zaman && kuyruktaMi[i] == 0)
                {
                    hazirKuyrugu[kuyrukSonu++] = i;
                    kuyruktaMi[i] = 1;
                }
            }
        }
        else
        {
            seciliSurec = hazirKuyrugu[kuyrukBasi++];

            if (kalanSure[seciliSurec] < zamanDilimi)
            {
                calisilanSure = kalanSure[seciliSurec];
            }
            else
            {
                calisilanSure = zamanDilimi;
            }

            baslangic = zaman;
            zaman = zaman + calisilanSure;
            kalanSure[seciliSurec] = kalanSure[seciliSurec] - calisilanSure;

            ganttPrintEyle(no[seciliSurec], baslangic, zaman, 0);

            // calisma sirasinda yeni gelenleri kuyruga al
            for (i = 0; i < n; i++)
            {
                if (gelis[i] <= zaman && kuyruktaMi[i] == 0 && tamamlandi[i] == 0)
                {
                    hazirKuyrugu[kuyrukSonu++] = i;
                    kuyruktaMi[i] = 1;
                }
            }

            // surec bitti mi kontrolu
            if (kalanSure[seciliSurec] == 0)
            {
                bitis[seciliSurec] = zaman;
                donus[seciliSurec] = bitis[seciliSurec] - gelis[seciliSurec];
                bekleme[seciliSurec] = donus[seciliSurec] - cpu[seciliSurec];
                tamamlandi[seciliSurec] = 1;
                tamamlananSayisi++;
            }
            else
            {
                hazirKuyrugu[kuyrukSonu++] = seciliSurec;
            }
        }
    }

    printf("\n");
    ortalamalar(donus, bekleme, n, &ortalamaBekleme, &ortalamaDonus);
    tabloYazdir(n, no, gelis, cpu, bitis, donus, bekleme, ortalamaBekleme, ortalamaDonus);
}















//***************
//*Ana Fonksiyon*
//***************

int main(void)
{
    // orjinal diziler
    int orjinalNo[MAX], orjinalGelis[MAX], orjinalCpu[MAX];
    int n, zamanDilimi, i;

    printf("Surec sayisini giriniz (max %d): ", MAX);
    scanf("%d", &n);

    if (n <= 0 || n > MAX)
    {
        printf("Gecersiz surec sayisi!\n");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        orjinalNo[i] = i + 1;
        printf("P%d icin Gelis ve CPU suresini giriniz: ", orjinalNo[i]);
        scanf("%d %d", &orjinalGelis[i], &orjinalCpu[i]);
    }

    printf("Round Robin icin zaman dilimini giriniz: ");
    scanf("%d", &zamanDilimi);

    if (zamanDilimi <= 0)
    {
        printf("Zaman dilimi pozitif olmalidir!\n");
        return 1;
    }

    fcfs(n, orjinalNo, orjinalGelis, orjinalCpu);
    sjf(n, orjinalNo, orjinalGelis, orjinalCpu);
    roundRobin(n, orjinalNo, orjinalGelis, orjinalCpu, zamanDilimi);

    return 0;
}