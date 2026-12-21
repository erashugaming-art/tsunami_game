# SHELTER 12 — Son Vapur

## 16 Aralık · Dinamik fareler

L_Moda0417 artık beş BP_Rat örneği, ABP_Rat ve 35 hayvan varlığı içeriyor. Oyuncudan uzaklaşma, depremle saklandığı yerden çıkış, su baskınında yüzme ve merdivenlerden kaçış PIE içinde kaydedildi. Mevcut Windows paketi bu çalışmayı içeriyor.

[Son sürümün testleri ve sınırları](RAT_REPORT.md) · [Fotoğraflar ve zaman çizelgesi](QA/Rat/index.html) · [Paket günlüğü](Saved/Logs/RatLanesShipping.log)

### Son PIE ölçümleri

| Rota | Süre | Kare | FPS | CPU | GPU | p95 | En uzun | 33,34 ms üstü |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| [Komşu](QA/Rat/frames.csv) | 129,02 sn | 7.708 | 59,74 | 9,116 ms | 4,781 ms | 16,67 ms | 113,43 ms | 7 |
| [Anahtar](QA/Rat/frames_key.csv) | 189,02 sn | 11316 | 59,87 | 9,026 ms | 4,89 ms | 16,67 ms | 103,47 ms | 6 |

## Önceki sürümün kaydı

Aşağıdaki sayımlar, eski paketleme süreleri ve performans verileri önceki çalışmaya aittir.

16 Aralık 2026 · Unreal Engine 5.8 · Win64

[Oyuncu rehberi](Releases/SonVapur/Windows/OYNA.md) · [Görsel test kaydı](QA/SonVapur/index.html) · [Ham olaylar](QA/SonVapur/events.log) · [Model kaynakları](MODA_SOURCES.md)

## Bu sürüm

Yeni harita `/Game/TsunamiEscape/Levels/L_Moda0417` editör ve oyun başlangıcıdır. Mevcut Shelter12.uproject korunur. L_SonSinyal ve prototipler eski çalışmaları incelemek için duruyor. Önceki haritaların test sonuçları bu sürümün sonuçlarına dahil edilmedi. Bu bölümde tek kurtuluş helikopterdir.

Deniz, Moda'da 05 A dairesinde uyanır. Annesinin uyarısı iki olası yol gösterir. 02 A'ya inerek görevlinin anahtarını almak zaman ve su riski taşır. 09'daki yaralıya yardım etmek ise bir ilk yardım seti harcar. İki seçim de teras erişimi verir. Son adım çatıdaki telsizdir.

- **Dünya** — Zemin, 1–11. katlarda ikişer daire ve 12. katta teras var. 305 cm kat aralığı, çift kollu merdivenler, asansör, servis alanları ve kıyı çevresi yeni yerleşimle kuruldu. İçeride 25 yeni statik model var. Kaynak Blender dosyaları değiştirilmedi.
- **Oynanış** — Mevcut karakter, etkileşim, envanter, afet, elektrik, asansör ve NPC Blueprint altyapısı kullanıldı. BP_ModaMode, BP_Passage, BP_Weather, BP_FloodDepth, BP_Ascent ve BP_Horizon bu bölümde oyun modunu, görevi, suyu, sinematikleri ve HUD'ı yönetiyor. Oyun için Python veya C++ oynanış modülü gerekmiyor. Editör üretim ve test araçları Python ile yazıldı.
- **Görüntü ve ses** — LS_Alarm, LS_Landfall, LS_Isolation, LS_After ve LS_LastFerry kamera veya çevredeki nesneler için sekanslar içeriyor. AK_Ferry, AK_Rain, AK_Lift ve AK_Return sentezlenmiş sesler. Duvar, beton, cam, pas, köpük ve Marmara yüzeyi için materyaller oluşturuldu. İç mekân parçaları ve kıyı yapıları gruplandırıldı. Tekrarlanan parçalar HISM bileşenlerini kullanıyor.

## Davranış testleri

İki uçtan uca koşuda test sürücüsü karaktere hareket vektörleri ve bakış yönü verdi, etkileşim için E girdisini kullandı. Bu koşularda kat atlatma, doğrudan anahtar atama veya sonuç yazma yok. Diğer satırlarda başlangıç konumu ve hata koşulu ayarlanan deneyler ayrıca belirtilmiştir.

| Deneme | Gözlem |
|---|---|
| Anahtar yolu | 05 A → merdiven → 02 A → masa → 12 → kapı → telsiz. Anahtar değişimi ve kapı kaydedildi. Tahliye anında 427 sn, can 100, sonuç 2. Bu ilk koşuda sayaç final sırasında ilerliyordu. |
| Daha hızlı komşu yolu | 05 A'dan alınan set 9. katta 1'den 0'a indi. Yardım 1, alternatif erişim açık. Kapı ve telsiz çalıştı. Sonuç 2, can 100. Düzeltilmiş sayaç 490 sn'de kaldı. Sonuç ekranında 5 NPC güvende, 1 yardım ve 1 kullanılan set görüldü. |
| Anahtarsız teras | Karakter test için kapının önüne yerleştirildi. Hedef doğruyken E sonrası kapı kapalı ve sonuç 0 kaldı. |
| Eğilme, eşya, envanter | Sol Ctrl ile kapsül yarı yüksekliği 96 → 40 → 96 cm. E ile alınan ilk yardım bildirimi göründü. Tab ile çanta açıkken süre 593 → 591, kapatınca 590. |
| Elektrik ve tedavi | 1. kat elektrik tehlikesine yerleştirildi. Can 100 → 76. İkinci örnekte 76 kaldı. H ile 100'e çıktı ve çanta adedi 1 → 0. |
| Asansör | 5. kattaki dış panele E, yürüyerek giriş ve aşağı ok. İlk denemede döşeme kapsülü tuttu. Şaft boşluğu 13 seviyede düzeltildi. Tekrarda kabin Z 1525 → 1220 ve karakter merkezi 1628 → 1323 cm. Kapı aralığı 82 → 0 → 82 cm. |
| Ara katta arıza | Yukarı giderken TestQuake ile arıza enjekte edildi. Z 1310,88'de acil duruş, kapı 0, mahsur durumu açık. Arıza testi kaldırılıp R verildiğinde 5. katta kapı açıldı. Kalıcı arıza sürerken bütün tahliye seçenekleri sınanmadı. |
| Su ve boğulma | Ayrı deneyde su eğrisi 195 saniye ileri alındı. Yüzme başladı, oksijen 100 → 0, can 100 → 78 → 28 → 0, neden Drowning, sonuç 3. Sonraki tekrarda Q ile merkez Z 96'ya indi, Z tuşuyla 189'a çıktı. Akıntı ekseninde hareket kaydedildi. |
| Menü ve yeniden başlatma | Ses %25, büyük yazı, dil ve altyazı değişimi ile Boşluk geçişi denendi. P duraklamasında iki örnek 599, devam sonrası 598. Başarısızlık sonrası Enter ile yeniden başlatmada 5. kat, 600 sn, 100 can, sıfır eşya ve su −310 cm. |
| Mekân kontrolleri | 112 koridor ve daire hattında ayakta duran karakter kapsülüyle statik çarpışma taraması yapıldı. Engelli hat 0. Hareketli kapılar ve NPC'ler bu tarama dışında. |

## Sınırlar

Bu sürüm oynanabilir bir geliştirme sürümü. El yapımı geometri, tekrarlanan daireler, basitleştirilmiş kıyı yapıları ve Manny/Quinn karakterleri kullanılıyor. Konuşmalar altyazı ve ses işaretleriyle aktarılıyor. Profesyonel seslendirme, özgün yüz animasyonu, fotoğraf gerçekçiliği, tam İngilizce yerelleştirme, tüm erişilebilirlik seçenekleri ve her ayarın kalıcı kaydı tamamlanmadı. Su bir eğri, yerel derinlik ve hareketli yüzeylerle hesaplanıyor. Yıkım bölgesel olaylara dayanıyor. Tam akışkan veya bina simülasyonu yok.

Her NPC'nin tahliye rotası, bütün kat ve arıza kombinasyonları, yanlış kat sonrası geri dönüş, tüm fareli envanter işlemleri, farklı donanım ve çözünürlükler bu sürümde tek tek doğrulanmadı. Güvende sayılan NPC sayısı koşu sırasında değişebilir. Seslerin son miksajı için dinleme doğrulaması yapılmadı. Bazı kullanıcı modellerinde lisans belgesi bulunmadı. Harici dağıtım öncesi kaynak envanterini kontrol edin.

## On dakikalık kesintisiz PIE testi

[Zaman serisi](QA/SonVapur/clock.csv) · [Özet](QA/SonVapur/summary.json) · [Süre sonu](QA/SonVapur/Zaman.png)

600'den 0'a kadar 601 farklı sayaç değeri gözlendi. Bu koşuda oyun süresi hızlandırılmadı. Açılışta sayaç bekledi. 05 A'dan ilk yardım alınıp merdivenlerle 9'a çıkıldı. Yaralıya yardım edildikten sonra 12'de teras açıldı. Telsiz hedefi doğrulandı, çağrı yapılmadı. Saat bittiğinde su yüksekliği 3.428,7 cm, karakter merkezi 3.758 cm, can 100 ve oksijen 100'dü. Sıfırın ilk örneğinde sonuç hâlâ 0 idi. Takip eden oyun durumu kaydında sonuç 3 oldu ve ekranda “Süre doldu” görüldü.

11 farklı deprem başlangıcı kaydedildi. Başlangıç 8,03 sn, çarpma 6,00 sn, ilk artçı 3,04 sn, orta sarsıntı 5,03 sn, geç sarsıntı 6,04 sn ve son sarsıntı 8,04 sn sürdü. Komşu rotasında ayrıca cam, asansör, elektrik, moloz ve çatı olayları vardı. 510 sn eşiğindeki dalga ile kamera sarsıntısı ayrı çalışıyor. Elektrik olayından sonraki bekleme nedeniyle sarsıntı sayaç 504 iken başladı. Ölçülen en kısa boşluk 15,00 sn. Aynı olayın yinelendiği görülmedi. Su ve çevre örnekleri ile sarsıntı bilgileri durum değişikliklerinde kaydedildi, her fizik karesinde örnekleme yapılmadı.

## Son düzeltmeler ve teslim

- Eski güvenli bölge bağımlılığı yeni haritanın su ölçümünden çıkarıldı. Dinamik navigasyon için katman ve karo sınırı genişletildi. Düzeltme sonrasındaki editör günlüğünde Accessed None ve karo limiti hataları yeniden görülmedi.
- 11 materyalde çoklu statik model desteği kaydedildi. Windows'ta kareli duvar ve opak pencere sorunu düzeldi. Kameranın önüne giren oyuncu modeli açılışta gizlenip kontrol devrinde görünür yapıldı. Finalde de gizleniyor.
- Son kamera düzenlemesinden sonra test amacıyla anahtar ve kapı yakınına konumlandırılan karakter anahtarı aldı, kapıyı açtı, telsize yürüdü ve E ile tahliye oldu. Sonuç 2 ve 586 sn sinematik sonunda da sabit kaldı. Bu kısa kontrol normal kaçış süresi olarak kullanılmadı.
- Son harita sayımı 664 aktör ve 12.835 HISM örneği. Yeni dizinde 96 uasset ve bir harita bulunuyor. Kontrol edilen altı bölüm Blueprint'inde hata işaretli düğüm yok. Önceki dizinlerdeki ortak bağımlılıklar korunmalı.
- [Windows oyunu](Releases/SonVapur/Windows/Shelter12.exe) • [Paket günlüğü](Saved/Logs/SonVapurFinal.log) • [SHA-256 dosya listesi](QA/SonVapur/windows.sha256). Win64 Shipping paketlemesi 56,43 sn, çıkış kodu 0. İçerik hazırlama özetinde 0 hata ve 2 ana makine adı çözümleme uyarısı var. Paketli oyunda menü, Enter, açılış, oda, pencere, Tab ve Esc gözlendi. İki uçtan uca kaçış, asansör, hasar ve uzun süre testi editörde çalıştırıldı.

## Performans
RTX 4060 Laptop GPU, D3D12, UE 5.8 PIE, 1076 × 550, ses kapalı. Menü ve ilk merdiven yürüyüşünü içeren 35 saniyelik örnekte 2.059 kare ölçüldü. [Kare verileri](QA/SonVapur/frames.csv)

| Ölçüm | Değer |
|---|---|
| Ortalama kare süresi | 17,024 ms |
| Ortalama FPS | 58,74 |
| Kare süresi 95. yüzdelik | 16,67 ms |
| En uzun kare | 425,36 ms |
| 250 ms üzeri kare | 1 |
| Oyun iş parçacığı | 8,608 ms |
| GPU | 5,285 ms |

Bu ölçüm, anahtar rotası sırasında yapılan kısa bir editör profili. Son görsel düzenlemelerden önce alındı. Windows Shipping sürümünün tüm oyun boyunca sağlayacağı performansı göstermez. Tüm katlar için bellek ve kare bütçesi doğrulanmadı.
