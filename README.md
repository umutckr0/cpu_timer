# CPU Süreç Çizelgeleme Simülatörü (FCFS, SJF, Round Robin)

**Ders:** 26-27 GÜZ YAZ20101 Algoritma ve Programlama  
**Dil:** C (Standart C Kütüphanesi - `stdio.h`)

---

## Proje Özeti

Bu proje, işletim sistemlerinde kullanılan temel CPU süreç çizelgeleme algoritmalarının çalışma mantığını ve performans metriklerini karşılaştırmalı olarak analiz etmek amacıyla C dilinde geliştirilmiş modüler bir konsol uygulamasıdır.

Program, kullanıcıdan alınan süreç verilerini (geliş süresi ve CPU yürütme süresi) orijinal dizilerde koruyarak üç farklı algoritma üzerinde bağımsız olarak çalıştırır; her algoritma için Gantt şeması, süreç bazlı zaman tablosu ve genel performans metriklerini üretir.

---

## Uygulanan Algoritmalar

| Algoritma | Tür | Çalışma Prensibi |
| :--- | :--- | :--- |
| **FCFS** (First-Come, First-Served) | Kesintisiz (Non-Preemptive) | Süreçleri sisteme geliş sırasına göre işler; eşitlik durumunda süreç numarası (`no`) küçük olana öncelik verir. |
| **SJF** (Shortest Job First) | Kesintisiz (Non-Preemptive) | Mevcut zaman itibarıyla hazır bulunan süreçler arasından CPU süresi en kısa olanı seçer. |
| **Round Robin (RR)** | Kesintili (Preemptive) | FIFO tabanlı hazır kuyruğu (`hazirKuyrugu`) kullanarak her sürece belirlenen zaman dilimi (`zamanDilimi`) kadar CPU hakkı tanır. |

---

## Kod Mimarisi ve Fonksiyonlar

Veri bütünlüğünü korumak ve kod tekrarını önlemek amacıyla uygulama modüler fonksiyonlara ayrılmıştır:

* **`veriKopyala(...)`**: Orijinal giriş dizilerini (`orjinalNo`, `orjinalGelis`, `orjinalCpu`) çalışma dizilerine kopyalar ve her algoritma öncesinde durum/sonuç dizilerini sıfırlar.
* **`ganttPrintEyle(...)`**: Süreçlerin yürütülme aralıklarını ve CPU'nun boşta kaldığı (`BOS`) dilimleri Gantt şeması formatında yazdırır (her 6 blokta bir satır atlar) ve bağlam değişimi (`baglamDegisimi`) sayacını günceller.
* **`ortalamalar(...)`**: Tüm süreçler için ortalama bekleme ve ortalama dönüş sürelerini işaretçiler (pointer) aracılığıyla hesaplar.
* **`tabloYazdir(...)`**: Süreç bazlı geliş, CPU, bitiş, dönüş ve bekleme sürelerini hizalı tablo formatında ekrana basar.
* **`fcfs(...)` / `sjf(...)` / `roundRobin(...)`**: İlgili çizelgeleme algoritmalarının sıralama, kuyruk yönetimi ve zaman hesaplama mantığını yürütür.

---

## Derleme ve Çalıştırma

### 1. Derleme
Terminal üzerinden GCC derleyicisi ile kaynak kodu derleyin:

```bash
gcc timer.c -o timer
```

### 2. Çalıştırma
```bash
./timer
```

---

## Örnek Kullanım ve Çıktı

### Giriş Verileri
```text
Surec sayisini giriniz (max 100): 3
P1 icin Gelis ve CPU suresini giriniz: 0 5
P2 icin Gelis ve CPU suresini giriniz: 1 3
P3 icin Gelis ve CPU suresini giriniz: 2 8
Round Robin icin zaman dilimini giriniz: 2
```

### Örnek Çıktı Formatı
```text
=== FCFS CIZELGELEME ===
[P1 0-5] [P2 5-8] [P3 8-16] 
 Surec | Gelis |  CPU  | Bitis | Donus |Bekleme
  P1   |    0  |    5  |    5  |    5  |    0
  P2   |    1  |    3  |    8  |    7  |    4
  P3   |    2  |    8  |   16  |   14  |    6
Ortalama Bekleme: 3.33
Ortalama Donus: 8.67
Baglam Degisimi: 2
```

---

## Hesaplanan Performans Metrikleri

* **Dönüş Süresi (Turnaround Time):** $\text{Bitiş Zamanı} - \text{Geliş Zamanı}$
* **Bekleme Süresi (Waiting Time):** $\text{Dönüş Süresi} - \text{CPU Süresi}$
* **Bağlam Değişimi (Context Switch):** CPU'nun aktif olarak bir süreçten başka bir sürece geçiş sayısı

---

## Geliştirici Bilgileri

* **Ad Soyad:** Umut Çakır
* **Öğrenci No:** 1260505053