<div align="center">

<img src="icon.png" width="96" alt="Program simgesi">

# Kingdom Two Crowns Türkçe Yama

Kingdom Two Crowns'un metinlerini Türkçeye çeviren, tek tıkla kurulan hayran yapımı yama

![Platform](https://img.shields.io/badge/platform-Windows%2064--bit-0078D6)
![Sürüm](https://img.shields.io/badge/s%C3%BCr%C3%BCm-1.1-F2B83B)
![Oyun](https://img.shields.io/badge/oyun-Steam%20s%C3%BCr%C3%BCm%C3%BC-1b2838)

[**Son sürümü indir**](https://github.com/popmarley/kingdom-two-crowns-turkce-yama/releases/latest)

<img src="ekran.png" width="460" alt="Program penceresi">

</div>

## Özellikler

- Menüler, ayarlar ve oyun içi metinler Türkçe.
- **ğ, ı, İ, ş** gibi Türkçe harfler oyunun kendi yazı tipine eklendi.
- Oyun klasörünü kendisi bulur, tek düğmeyle kurar.
- Kurmadan önce yedek alır, tek düğmeyle eski haline döner.
- Oyunun sürümü uyumlu değilse hiçbir dosyaya dokunmaz.

## Kurulum

1. [Releases](https://github.com/popmarley/kingdom-two-crowns-turkce-yama/releases/latest) sayfasından `KingdomTurkceYama.exe` dosyasını indir.
2. Oyunu kapat ve programı aç.
3. **Yamayı Kur** düğmesine bas.
4. Oyunu aç, dil menüsünden **Türkçe** seçeneğini seç.

> Türkçe, dil listesinde **Portekizce (Brezilya)** yerine gelir. Yama kuruluyken o dil kullanılamaz, diğer diller aynen kalır.

Oyun bulunamazsa **Seç** düğmesiyle Kingdom Two Crowns klasörünü göster. Kurulum için diskte yaklaşık 300 MB boş yer gerekir.

## Güncelleme

Yamanın eski sürümü kuruluysa kaldırmana gerek yok. Oyunu kapat, yeni programı aç ve **Yamayı Güncelle** düğmesine bas.

## Kaldırma

Oyunu kapat, programı aç ve **Kaldır** düğmesine bas. Program sende yoksa Steam'de oyuna sağ tıklayıp *Özellikler > Yüklü Dosyalar* bölümünden dosya bütünlüğünü doğrulamak da yamayı kaldırır.

## Sık sorulan sorular

**Oyun güncellendi, Türkçe gitti.**
Güncellemeler oyunun dosyalarını yeniler. Programı açıp yamayı tekrar kur. "Oyunun bu sürümü desteklenmiyor" yazarsa yamanın yeni sürümünü beklemen gerekir.

**Arkadaşımla online oynarken ikimize de gerekli mi?**
Hayır. Yama yalnızca kurulu olduğu bilgisayarda metinleri değiştirir. Türkçe görmek isteyen herkes kendi bilgisayarına kurar.

**Oyun klasörüne yazılamadı uyarısı alıyorum.**
Programa sağ tıklayıp **Yönetici olarak çalıştır** seçeneğini seç.

**Windows uyarı veriyor.**
Program dijital olarak imzalı olmadığı için SmartScreen uyarı gösterebilir. Kaynak kodunun tamamı bu sayfadadır.

**Çeviride hata buldum.**
[Issues](https://github.com/popmarley/kingdom-two-crowns-turkce-yama/issues) bölümünden bildirebilirsin. Çevirinin tamamı `ceviri.txt` dosyasındadır.

## Nasıl çalışır?

Bu projede oyunun veri dosyaları yer almaz. Program, bilgisayarındaki oyun dosyalarını okur, çeviriyi ve Türkçe harfli yazı tiplerini ekleyip yeniden yazar. Bu yüzden oyunun sende yüklü olması gerekir.

| Dosya | İçerik |
|---|---|
| `ceviri.txt` | Türkçe çeviri |
| `Kingdom.ttf`, `KingdomMenu.ttf` | Türkçe harf eklenmiş yazı tipleri |
| `yama.h` | Kurma ve kaldırma işlemleri |
| `main.cpp` | Program penceresi |

Derlemek için mingw-w64 kurulu bir sistemde `sh derle.sh` komutunu çalıştır.

## Dosya doğrulama

Sürüm 1.1 `KingdomTurkceYama.exe` SHA-256:

```
221df53fb7de2b574a1b1d92ca69eeecb9925383afef6c0301da70308fa3ab72
```

## Yazı tipleri

"KINGDOM Main v2" ve "KINGDOM Menu v2" yazı tipleri **noio** tarafından hazırlanmıştır ve [Creative Commons Attribution 3.0](https://creativecommons.org/licenses/by/3.0/) ile lisanslanmıştır. Main, [Mike Krylov](https://fontstruct.com/fontstructors/show/1345243/dinosmike)'un "KINGDOM-rus", Menu ise "Kingdom Menu - Rus" çalışmasına dayanır. Her ikisi de [noio](https://fontstruct.com/fontstructors/show/1203469/noio)'nun ilk sürümlerinden türemiştir. Menu yazı tipinin kökeni [MattThorson](https://fontstruct.com/fontstructors/show/629416/mattthorson)'ın "Archer" yazı tipidir. Bu projede ikisine de eksik Türkçe harfler eklenmiştir.

## Yasal uyarı

Bu proje hayran yapımıdır. Oyunun geliştiricisi ve yayıncısıyla bağlantısı yoktur. Kingdom Two Crowns adı ve tüm hakları sahiplerine aittir. Kullanım sorumluluğu kullanıcıya aittir.

---

<div align="center">Geliştirici: <a href="https://github.com/popmarley">Pop Marley</a></div>
