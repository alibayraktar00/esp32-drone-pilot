# Drone Pilotu 🚁✈️

**🇬🇧 [English](README.md)** · 🇹🇷 Türkçe

**ESP32** ve **2 joystick**ten oluşan ev yapımı kumandayla oynanan, tarayıcıda çalışan bir 3D uçuş oyunu. Kurulum gerektirmez.

- **Drone modu:** Şehrin içindeki 12 halkalı parkuru en kısa sürede tamamla, rekorunu kır.
- **A380 modu:** Airbus A380'i pistten kaldır, şehrin üzerinde uç ve yumuşak bir iniş yap.
- Havalimanında kendi kendine kalkıp inen ikinci bir A380 de var. Ona çarpmamaya dikkat et!

![Örnek devre](docs/foto/devre-acili.jpg)

ESP32, joystick değerlerini USB kablo üzerinden saniyede 50 kez gönderir. Oyun bu değerleri tarayıcının **Web Serial** özelliğiyle okur. Kumanda yoksa oyun klavyeyle de oynanır.

> 🌐 Oyun Türkçe ve İngilizce çalışır. Tarayıcının diline göre açılır, sol üst paneldeki **🌐** butonuyla dili değiştirebilirsin.

## Gerekenler

| Donanım | Yazılım |
|---------|---------|
| ESP32 geliştirme kartı (ESP32 Dev Module) | [Arduino IDE](https://www.arduino.cc/en/software) + ESP32 kart paketi (Espressif) |
| 2 adet analog joystick modülü (KY-023 vb.) | Chrome veya Edge (Firefox Web Serial desteklemez) |
| Breadboard ve jumper kablolar | İnternet bağlantısı (3D kütüphanesi Three.js CDN'den yüklenir) |
| Veri taşıyan USB kablo | |

## Proje yapısı

```
esp32-drone-pilot/
├── esp32_kumanda/
│   └── esp32_kumanda.ino   → ESP32'ye yüklenecek kumanda kodu
├── oyun/
│   └── index.html          → 3D oyunun tamamı (tek dosya)
├── docs/
│   ├── baglanti-rehberi.md → adım adım kablo bağlantı rehberi
│   ├── baglanti-semasi.svg → bağlantı şeması
│   ├── wiring-guide.md     → bağlantı rehberi (İngilizce)
│   ├── wiring-diagram.svg  → bağlantı şeması (İngilizce)
│   └── foto/               → örnek devre fotoğrafları
├── README.md               → İngilizce README
└── README.tr.md            → Türkçe README (bu dosya)
```

## 1. Breadboard bağlantısı

> 📘 Resimli, adım adım anlatım, test yöntemi ve sorun giderme için: **[Kablo Bağlantı Rehberi](docs/baglanti-rehberi.md)**

![Bağlantı şeması](docs/baglanti-semasi.svg)

> ⚠️ Joystick'lerin VCC pinini **3.3V**'a bağla. 5V'a bağlarsan ESP32'nin analog girişleri zarar görebilir.

| Joystick pini | Sol joystick | Sağ joystick |
|---------------|--------------|--------------|
| GND           | GND          | GND          |
| +5V / VCC     | **3V3**      | **3V3**      |
| VRx           | GPIO 34      | GPIO 32      |
| VRy           | GPIO 35      | GPIO 33      |
| SW (buton)    | GPIO 25      | GPIO 26      |

Bu pinler ESP32'nin ADC1 grubundandır. İleride WiFi'yi açsan da çalışmaya devam ederler.

## 2. ESP32'ye kodu yükleme

1. Arduino IDE'de `esp32_kumanda/esp32_kumanda.ino` dosyasını aç.
2. *Araçlar → Kart* menüsünden **ESP32 Dev Module**'ü, *Port* menüsünden kartın COM portunu seç.
3. **Yükle**'ye bas. "Connecting..." aşamasında takılırsa karttaki **BOOT** butonunu basılı tut.
4. *Seri Port Ekranı*'nı **115200 baud** ile aç. `J,1954,1953,1946,2020,0,0` gibi satırlar akmalı.
5. Kontrol ettikten sonra Seri Port Ekranı'nı **kapat**. Açık kalırsa oyun karta bağlanamaz.

Komut satırı tercih edersen:

```bash
arduino-cli compile --upload -p COM5 --fqbn esp32:esp32:esp32 esp32_kumanda
```

## 3. Oyunu çalıştırma

1. `oyun/index.html` dosyasını Chrome veya Edge ile aç.
2. **ESP32'ye Bağlan** butonuna bas ve kartı seç. Kart listede "CP210x" veya "CH340" adıyla görünür.
3. 1-2 saniye joystick'lere dokunma. Bu sırada orta konum otomatik ayarlanır.
4. Sol paneldeki çubuklar joystick'leri gösterir. Bir eksen ters çalışıyorsa yanındaki **ters** kutusunu işaretle.
   - Joystick'ler breadboard'a yan takılıysa X ve Y eksenleri yer değiştirir. **X↔Y** kutularıyla düzeltebilirsin.
   - Drone ve A380'in ters ayarları ayrı tutulur ve tarayıcıda kaydedilir.

Dosyaya çift tıklayınca bağlantı çalışmazsa oyunu yerel bir sunucuyla aç:

```bash
python -m http.server 8765 -d oyun
```

Sonra tarayıcıda `http://localhost:8765` adresine git.

## Kontroller

Sol joystick butonu ve **C** tuşu kamera değiştirir: takip, FPV/kokpit, kuş bakışı ve otomatik uçan A380.

Sağ joystick butonu:
- **Kısa bas** (veya **R**): yeniden başla
- **~1 sn basılı tut** (veya **V**): drone ile A380 arasında geçiş yap

### Drone

| Kontrol | Joystick | Klavye |
|---------|----------|--------|
| Yüksel / alçal | Sol joystick yukarı / aşağı | W / S |
| Sola / sağa dön | Sol joystick sol / sağ | A / D |
| İleri / geri | Sağ joystick yukarı / aşağı | ↑ / ↓ |
| Sola / sağa kay | Sağ joystick sol / sağ | ← / → |

Joystick ortadayken drone olduğu yerde asılı kalır. **Sarı** halka sıradaki hedeftir. Süre kalkışta başlar, en iyi süre rekor olarak kaydedilir.

### A380 (kırmızı kuyruklu)

| Kontrol | Joystick | Klavye |
|---------|----------|--------|
| Gazı aç / kıs (bırakınca gaz olduğu yerde kalır) | Sol joystick yukarı / aşağı | W / S |
| Dümen (yerde tekerlekle döner) | Sol joystick sağ / sol | D / A |
| Burun yukarı / aşağı | Sağ joystick geri çek / ileri it | ↓ / ↑ |
| Yatış (ne kadar itersen o kadar yatar) | Sağ joystick sağ / sol | → / ← |

- **Kalkış:** Gazı sonuna kadar aç. Hız **202 km/sa**'i geçince sağ joystick'i hafifçe geri çek.
- **Dönüş:** Kanatları yatır. Sert dönüşte irtifa kaybedersin, burnu biraz yukarıda tut.
- **Stall:** Çok yavaşlarsan uçak burun aşağı düşer. Gazı açıp burnu indirerek kurtar.
- **İniş:** Gazı yaklaşık %10'a indir, piste hizalan ve yavaşça alçal. Dikey hıza göre ⭐⭐⭐ / ⭐⭐ / ⭐ alırsın.
- **Kaza olan durumlar:** pist dışına iniş, çok sert iniş, kanatlar yatıkken iniş, binaya ya da diğer A380'e çarpma.

## Ayar yapmak

Oyunun hissini `oyun/index.html` içindeki sabitlerle değiştirebilirsin:

| Sabit | Ne işe yarar |
|-------|--------------|
| `YATAY_IVME`, `DIKEY_HIZ`, `DONUS_HIZI` | Drone'un hızı ve çevikliği |
| `ITKI`, `VR`, `STALL` | A380'in motor gücü, kalkış hızı ve stall hızı |
| `DONUS_CARPANI`, `MAX_YATIS` | A380'in ne kadar keskin döndüğü |
| `OLU_BOLGE` | Joystick ortasındaki tepkisiz bölge |

## Seri veri biçimi

ESP32 her 20 ms'de bir satır gönderir (115200 baud):

```
J,solX,solY,sagX,sagY,solButon,sagButon
```

Eksenler 0-4095 arasıdır, butonlar basılıyken 1 olur. Aynı biçimi gönderen başka bir kart (Arduino, Pico vb.) da oyunla çalışır.

## Sorun giderme

- **Port listesinde kart görünmüyor:** Kablo yalnızca şarj kablosu olabilir, veri taşıyan bir kabloyla dene. Gerekirse CP210x veya CH340 sürücüsünü kur.
- **"Failed to open serial port":** Arduino Seri Port Ekranı açık kalmış olabilir, kapat.
- **Araç kendi kendine kayıyor:** Joystick'ler ortadayken **Kalibre Et**'e bas.
- **Bir eksen hiç hareket etmiyor:** O eksenin kablosunu ve GPIO numarasını kontrol et.
- **Sahne boş, sadece paneller görünüyor:** İnternet bağlantısını kontrol et, Three.js CDN'den yükleniyor.
