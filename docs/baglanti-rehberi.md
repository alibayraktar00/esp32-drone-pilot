# Kablo Bağlantı Rehberi

**🇬🇧 [English](wiring-guide.md)** · 🇹🇷 Türkçe

Bu rehber, iki joystick'i ESP32'ye breadboard üzerinden adım adım bağlamayı anlatır. Lehim gerekmez, toplam 10-15 dakika sürer.

![Bağlantı şeması](baglanti-semasi.svg)

---

## İçindekiler

1. [Malzemeler](#1-malzemeler)
2. [Başlamadan önce: güvenlik](#2-başlamadan-önce-güvenlik)
3. [Parçaları tanıyalım](#3-parçaları-tanıyalım)
4. [Bağlantı tablosu](#4-bağlantı-tablosu)
5. [Adım adım bağlantı](#5-adım-adım-bağlantı)
6. [Bağlantıyı test etme](#6-bağlantıyı-test-etme)
7. [Joystick yönü ve eksen ayarları](#7-joystick-yönü-ve-eksen-ayarları)
8. [Sorun giderme](#8-sorun-giderme)

---

## 1. Malzemeler

| Adet | Malzeme | Not |
|------|---------|-----|
| 1 | ESP32 geliştirme kartı | ESP32 DevKit V1 (30 pin) veya DevKitC (38 pin) |
| 2 | Analog joystick modülü | KY-023 veya benzeri, 5 pinli (GND, +5V, VRx, VRy, SW) |
| 1 | Breadboard | 830 delikli tam boy önerilir |
| ~14 | Jumper kablo | Joystick için **dişi-erkek**, breadboard içi için **erkek-erkek** |
| 1 | USB kablo | **Veri taşıyan** kablo olmalı. Bazı kablolar yalnızca şarj eder |

**Önerilen kablo renkleri.** Zorunlu değil, ama hata yapmayı çok azaltır:

| Renk | Kullanım |
|------|----------|
| 🔴 Kırmızı | 3V3 (güç) |
| ⚫ Siyah | GND (toprak) |
| 🟠 Turuncu / sarı | VRx (X ekseni) |
| 🔵 Mavi / yeşil | VRy (Y ekseni) |
| 🟣 Mor / beyaz | SW (buton) |

---

## 2. Başlamadan önce: güvenlik

> ⚠️ **Joystick'lerin `+5V` pinini ESP32'nin `3V3` pinine bağla. ESP32'nin `5V` veya `VIN` pinine bağlama!**
>
> Joystick 5V ile beslenirse 5V'a kadar sinyal gönderir. ESP32'nin girişleri en fazla 3.3V'a dayanır, yani kart zarar görebilir. Joystick modülleri 3.3V ile sorunsuz çalışır. Pinin üzerinde "+5V" yazması seni yanıltmasın.

- Kabloları takıp çıkarırken **USB kablosunu çıkar**.
- 3V3 ile GND'yi asla birbirine doğrudan bağlama. Bu kısa devredir.
- Bağlantıyı bitirince USB'yi takmadan önce [kontrol listesine](#55-son-kontrol-listesi) bak.

---

## 3. Parçaları tanıyalım

### Joystick modülü

Modülün bir kenarında 5 pin vardır. Sıra çoğunlukla şöyledir, ama **her zaman modülün üzerindeki yazıyı oku**:

```
   ┌────────────────────┐
   │                    │──  GND    → toprak
   │      ╭──────╮      │──  +5V    → güç (biz 3V3 bağlayacağız)
   │      │  ●   │      │──  VRx    → X ekseni (sağ/sol)
   │      ╰──────╯      │──  VRy    → Y ekseni (yukarı/aşağı)
   │                    │──  SW     → çubuğa bastırınca çalışan buton
   └────────────────────┘
```

- **VRx / VRy:** Çubuğun konumuna göre 0 ile 3.3V arasında voltaj verir. ESP32 bunu 0-4095 arası bir sayıya çevirir. Ortada yaklaşık 1900-2100 okunur.
- **SW:** Çubuğa yukarıdan bastırınca GND'ye bağlanır. ESP32'nin dahili direnci kullanıldığı için **ek direnç gerekmez**.

### ESP32 kartı

Kartın kenarlarındaki pinlerin üstünde adları yazar (`D34`, `GND`, `3V3` gibi). Bazı kartlarda `D` olmadan sadece `34` yazar, ikisi aynı şeydir.

**ESP32 DevKit V1 (30 pin)** için pin dizilimi (USB aşağıda, anten yukarıdayken, kartın üstten görünüşü):

```
              ┌──── anten ────┐
         EN ─┤                ├─ D23
         VP ─┤                ├─ D22
         VN ─┤                ├─ TX0
   ★    D34 ─┤                ├─ RX0
   ★    D35 ─┤                ├─ D21
   ★    D32 ─┤                ├─ D19
   ★    D33 ─┤     ESP32      ├─ D18
   ★    D25 ─┤                ├─ D5
   ★    D26 ─┤                ├─ TX2
        D27 ─┤                ├─ RX2
        D14 ─┤                ├─ D4
        D12 ─┤                ├─ D2
        D13 ─┤                ├─ D15
   ★    GND ─┤                ├─ GND
        VIN ─┤                ├─ 3V3   ★
              └───── USB ─────┘
                              ★ = bu projede kullanılan pinler
```

Kullandığımız 6 sinyal pini kartın **aynı kenarında, art arda** duruyor. Bu yüzden bağlantı oldukça kolay.

> 📌 **38 pinli DevKitC** kullanıyorsan pinlerin yeri farklıdır, ama adları aynıdır. Şemadaki **konuma göre değil, pinin üzerindeki yazıya göre** bağla. 38 pinli kartta `3V3` sol üst köşededir.

> ℹ️ **Neden bu pinler?** GPIO 32-39 arası pinler ESP32'nin **ADC1** grubundadır. ADC2 pinleri WiFi açıkken analog okuma yapamaz. ADC1 seçtiğimiz için proje ileride WiFi'ye geçse de çalışır. GPIO 34 ve 35 yalnızca giriş pinidir, joystick okumak için idealdir.

---

## 4. Bağlantı tablosu

| Joystick | Joystick pini | ESP32 pini | Kablo rengi |
|----------|---------------|------------|-------------|
| **Sol** | GND | GND | ⚫ siyah |
| **Sol** | +5V | **3V3** | 🔴 kırmızı |
| **Sol** | VRx | **D34** (GPIO 34) | 🟠 turuncu |
| **Sol** | VRy | **D35** (GPIO 35) | 🔵 mavi |
| **Sol** | SW | **D25** (GPIO 25) | 🟣 mor |
| **Sağ** | GND | GND | ⚫ siyah |
| **Sağ** | +5V | **3V3** | 🔴 kırmızı |
| **Sağ** | VRx | **D32** (GPIO 32) | 🟠 turuncu |
| **Sağ** | VRy | **D33** (GPIO 33) | 🔵 mavi |
| **Sağ** | SW | **D26** (GPIO 26) | 🟣 mor |

Toplam **10 kablo** joystick'lerden gelir, **2 kablo** da ESP32'den güç raylarına gider.

---

## 5. Adım adım bağlantı

### 5.1 Breadboard'u tanı

```
 +  ─────────────────────────────────  ← güç rayı (kırmızı çizgi): yatay boyunca bağlı
 −  ─────────────────────────────────  ← toprak rayı (mavi/siyah çizgi): yatay boyunca bağlı

    a b c d e │ f g h i j
 1  ● ● ● ● ● │ ● ● ● ● ●   ← her satırdaki a-e delikleri birbirine bağlı
 2  ● ● ● ● ● │ ● ● ● ● ●     f-j delikleri de kendi aralarında bağlı
 …            │                ortadaki kanal iki tarafı ayırır

 +  ─────────────────────────────────
 −  ─────────────────────────────────
```

- Kenardaki uzun **raylar** (`+` ve `−`) boydan boya bağlıdır. Gücü buradan dağıtacağız.
- Bazı breadboard'larda raylar **ortadan ikiye bölünmüştür** (kırmızı çizgi ortada kesilir). Öyleyse iki yarıyı kısa bir kabloyla birleştir.
- Üstteki ve alttaki raylar birbirine bağlı **değildir**. İkisini de kullanacaksan kabloyla birleştir.

### 5.2 ESP32'yi yerleştir

1. ESP32'yi breadboard'un **ortasındaki kanalın üzerine** gelecek şekilde, iki sıra pini kanalın iki yanına düşecek biçimde yerleştir.
2. Pinlerin tamamen oturması için iki yandan eşit ve hafifçe bastır.
3. USB girişi breadboard'un dışına baksın, kabloyu takmak kolay olsun.

> 💡 ESP32 DevKit oldukça geniştir. Standart breadboard'da kartın bir yanında yalnızca **1 sıra** boş delik kalır. Bu normal. Joystick sinyal pinlerinin (D34-D26) olduğu tarafta boş delik kalacak şekilde yerleştir. Diğer taraftan sadece `3V3` lazım. Orada delik kalmazsa dişi-erkek kabloyu doğrudan pine takabilirsin.
>
> Alternatif: İki breadboard'u yan yana koyup ESP32'yi aralarına köprü gibi yerleştir. Böylece her iki tarafta da bol delik kalır.

### 5.3 Güç raylarını hazırla

1. 🔴 ESP32'nin **3V3** pininin satırından breadboard'un **`+` rayına** bir kablo tak.
2. ⚫ ESP32'nin **GND** pininin satırından breadboard'un **`−` rayına** bir kablo tak.
3. Joystick'leri breadboard'un iki farklı tarafına koyacaksan üst ve alt rayları da birbirine bağla: `+` ile `+`, `−` ile `−`.

### 5.4 Joystick'leri bağla

Joystick pinleri erkek olduğu için **dişi-erkek** jumper kullan: dişi ucu joystick'e, erkek ucu breadboard'a.

**Sol joystick:**

1. ⚫ `GND` → `−` rayı
2. 🔴 `+5V` → `+` rayı (3V3)
3. 🟠 `VRx` → ESP32 **D34**'ün satırı
4. 🔵 `VRy` → ESP32 **D35**'in satırı
5. 🟣 `SW` → ESP32 **D25**'in satırı

**Sağ joystick:**

1. ⚫ `GND` → `−` rayı
2. 🔴 `+5V` → `+` rayı (3V3)
3. 🟠 `VRx` → ESP32 **D32**'nin satırı
4. 🔵 `VRy` → ESP32 **D33**'ün satırı
5. 🟣 `SW` → ESP32 **D26**'nın satırı

> 💡 "ESP32 pininin satırı": ESP32'nin bir pini breadboard'da hangi satıra (örn. 12. satır) oturduysa, kabloyu aynı satırdaki **boş bir deliğe** tak. Aynı satırdaki delikler birbirine bağlıdır.

### 5.5 Son kontrol listesi

USB'yi takmadan önce tek tek kontrol et:

- [ ] Joystick'lerin `+5V` pinleri **3V3**'e gidiyor, 5V veya VIN'e **değil**
- [ ] ESP32 `3V3` → `+` rayı, ESP32 `GND` → `−` rayı
- [ ] `+` ve `−` rayları arasında doğrudan kablo **yok**
- [ ] Rayları bölünmüş breadboard'da iki yarı birbirine bağlı
- [ ] Sol: VRx→D34, VRy→D35, SW→D25
- [ ] Sağ: VRx→D32, VRy→D33, SW→D26
- [ ] Hiçbir kablo ucu açıkta değil, hepsi deliğe tam oturuyor

### 5.6 Örnek devre fotoğrafları

Aşağıda bu rehbere göre kurulmuş, çalışan bir devre var. Kablo renkleri önerilen renklerden farklı. Önemli olan rengin değil, **pinlerin** doğru olması.

| Üstten | Açılı |
|--------|-------|
| ![Devre üstten](foto/devre-ustten.jpg) | ![Devre açılı](foto/devre-acili.jpg) |

| Arkadan | Joystick'ler önde |
|---------|-------------------|
| ![Devre arkadan](foto/devre-arkadan.jpg) | ![Joystick'ler](foto/devre-joystickler.jpg) |

![Devre yandan](foto/devre-yandan.jpg)

Bu devrede bazı ayrıntılar dikkat çekiyor:

- ESP32 breadboard'un kenarına oturtulmuş, pinlerinin bir sırası breadboard'un dışında kalıyor. Joystick kabloları (dişi uçlar) dışarıdaki pinlere **doğrudan** takılmış. Breadboard'da yer kalmadığında bu pratik bir çözüm.
- Joystick'ler breadboard'un önüne, pinleri breadboard'a bakacak şekilde konmuş. Bu yüzden eksenler 90° dönmüş ve oyunda **X↔Y** kutuları işaretli kullanılıyor (bkz. [Bölüm 7](#7-joystick-yönü-ve-eksen-ayarları)).

---

## 6. Bağlantıyı test etme

1. ESP32'yi USB ile bilgisayara tak. Kartın üzerindeki kırmızı güç ışığı yanmalı.
2. Arduino IDE'den [`esp32_kumanda.ino`](../esp32_kumanda/esp32_kumanda.ino) kodunu yükle (ayrıntılar [README](../README.tr.md#2-esp32ye-kodu-yükleme)'de).
3. *Araçlar → Seri Port Ekranı*'nı aç ve **115200 baud** seç.
4. Şuna benzer satırlar akmalı:

```
J,1954,1953,1946,2020,0,0
   │    │    │    │   │ └─ sağ buton
   │    │    │    │   └─── sol buton
   │    │    │    └─────── sağ Y
   │    │    └──────────── sağ X
   │    └───────────────── sol Y
   └────────────────────── sol X
```

### Beklenen değerler

| Durum | Ne görmelisin |
|-------|---------------|
| Joystick'lere dokunulmuyor | Dört eksen de yaklaşık **1800-2200** |
| Bir ekseni sonuna kadar bir yöne it | O değer **0'a yakın** olmalı |
| Aynı ekseni ters yöne it | O değer **4095'e yakın** olmalı |
| Joystick'e yukarıdan bastır | İlgili buton **1** olmalı |

Her joystick'i sırayla dört yöne it ve doğru sütunun değiştiğini kontrol et. Hepsi doğruysa bağlantı tamamdır. 🎉

> ⚠️ Testten sonra **Seri Port Ekranı'nı kapat**. Açık kalırsa oyun karta bağlanamaz.

---

## 7. Joystick yönü ve eksen ayarları

Joystick'i breadboard'a nasıl yerleştirdiğine göre eksenler farklı davranabilir. Bu bir hata değildir ve **kablolara dokunmadan** oyundan düzeltilir.

| Belirti | Oyundaki çözüm |
|---------|----------------|
| Joystick'i sağa itince araç yükseliyor (X ve Y karışmış) | Sol paneldeki **Sol X↔Y** veya **Sağ X↔Y** kutusunu işaretle |
| Bir yön tersine çalışıyor (yukarı itince alçalıyor gibi) | O eksenin yanındaki **ters** kutusunu değiştir |

Ayarlar tarayıcıda kaydedilir. Drone ve A380'in ayarları ayrı tutulur.

> 💡 Joystick modülünü pinleri **aşağı veya yana** bakacak şekilde tutarsan X ve Y eksenleri yer değiştirir. Bu yüzden X↔Y kutusu var.

---

## 8. Sorun giderme

| Belirti | Olası neden | Çözüm |
|---------|-------------|-------|
| Bir eksen hep **0** | VRx/VRy kablosu GND'ye değiyor ya da joystick'in güç kablosu takılı değil | O joystick'in `+5V` kablosunu ve sinyal kablosunu kontrol et |
| Bir eksen hep **4095** | Sinyal kablosu 3V3'e değiyor ya da joystick'in GND'si takılı değil | O joystick'in `GND` kablosunu kontrol et |
| Değerler rastgele zıplıyor | Kablo gevşek veya yanlış satırda, pin boşta kalıyor | Kabloyu çıkarıp ESP32 pininin **tam satırına** yeniden tak |
| İki eksen birlikte değişiyor | VRx ve VRy kabloları yer değiştirmiş veya aynı satıra takılmış | Tablodaki pinleri tek tek kontrol et |
| Buton hep **1** | SW kablosu GND'ye değiyor | SW kablosunun doğru GPIO satırında olduğunu kontrol et |
| Buton hiç **1** olmuyor | SW kablosu takılı değil ya da yanlış pinde | SW → D25 (sol) / D26 (sağ) |
| Joystick hiç tepki vermiyor | Güç rayı bölünmüş ya da üst-alt raylar bağlanmamış | Rayların iki yarısını ve üst-alt rayları kabloyla birleştir |
| Bilgisayar kartı görmüyor | USB kablosu sadece şarj kablosu ya da sürücü eksik | Başka bir kablo dene, gerekirse CP210x/CH340 sürücüsünü kur |
| Yükleme "Connecting…" yazısında takılıyor | Kart yükleme moduna girmedi | Karttaki **BOOT** butonunu basılı tut, yükleme başlayınca bırak |
| Kart ısınıyor veya ışığı sönüyor | **Kısa devre!** | USB'yi hemen çıkar, 3V3 ve GND kablolarını kontrol et |

Hâlâ çözemediysen Seri Port Ekranı'ndaki çıktıyı ve devrenin fotoğrafını ekleyip bir **issue** aç.
