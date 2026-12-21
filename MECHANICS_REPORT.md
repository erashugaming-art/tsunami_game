# SHELTER 12 — Son Vapur
## 16 Aralık · 02 A ve merdiven kapıları

Son düzenlemede 22 dairedeki 449 geçici parça 98 mobilyayla değiştirildi. 17 eski model örneğine de yeni mesh atandı. Toplam 115 mobilya ve 19 sabit iç kapı 10 HISM grubunda kontrol edildi. 21 doku için akış ve en fazla 1024 veya 2048 piksel sınırı ayarlandı. Üç SM_Bed örneği korundu. 19 kapı kullanılmayan servis alanlarını kapatıyor, etkileşimli merdiven kapılarından bağımsız. Modern Door geometrisi düzeltildi ve 2.846 üçgenle kaydedildi.

Masa ve kutu, kapı emayesi, metal alt plaka ve sıva malzemeleri güncellendi. Son mobilya ve sümen değişimlerinden önceki testler aşağıda. Son yerleşim editörde kontrol edildi, sonrasında PIE tekrarlanmadı.

L_Moda0417 içinde [KloWorks masası](ASSET_LICENSES.md) kullanıldı. Koridor bölmeleri kaldırıldı, merdiven korkulukları, cam ve sıva ayarları değiştirildi. Yatak ve fare varlıkları korundu. Sahne kontrolünde beş fare ve 13 BP_StairScreen örneği bulundu. BP_Passage, BP_ShiftFile ve BP_StairScreen grafiklerinde hata işaretli düğüm yok. Harita kaydedildi.

- 5. katta E ile kapı açık konumdan kapalıya ve yeniden açığa geçti. Y konumu 132 → −41 → 132 cm. Tüm kapılar tek tek denenmedi.
- PIE içinde 5. kattan merdivenle 02 A’ya yüründü. İlk E ile kapak 44 cm kaydı, anahtar henüz alınmadı. Tekrar hedef alıp E ile anahtar alındı. Merdivenle 12. kata çıkıldı. Kapı açıldı ve telsiz çağrısı sonucunda Outcome 2, can 100, kalan süre 417 saniye kaydedildi.
- 198,02 saniye, 9.499 kare, ortalama 47,97 FPS. Ortalama kare 20,85 ms, P95 33,10 ms, P99 67,76 ms. Oyun iş parçacığı 19,16 ms ve GPU 3,41 ms. 250 ms üstünde altı kare var. Görüntü alanı finalde değişti. Bu editör ölçümünde 60 FPS sağlanmadı.
- Win64 Shipping paketleme başarılı. Ölçümler ve rota doğrulaması PIE oturumuna ait. Yeni paketin bağımsız rota testi yapılmadı.
- Üç Fab ürününden dokuz farklı model kullanıldı. İnsan modelleri, yeni afet efektleri, diğer mobilya ve mimari setlerin Fab dönüşümü tamamlanmadı.

[Olaylar](QA/Fab/events.log) · [Kareler](QA/Fab/frames.csv) · [Kutu](QA/Fab/ScreenShot00245.png) · [Anahtar](QA/Fab/ScreenShot00246.png) · [Final](QA/Fab/ScreenShot00254.png) · [Windows doğrulama](QA/SonVapur/windows.sha256)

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

---

## Önceki sürümlerin arşiv kayıtları

<!-- Previous sections before Moda -->
# KIYI 12 — Son Sinyal · 14 Aralık 2026

## Güncel sürüm

Ana harita [L_SonSinyal](Content/Shelter12/Levels/L_SonSinyal.umap). Eski L_Kiyi ve L_IlkMekanikler korunuyor. Aşağıdaki arşivde başka başlangıç haritalarına ilişkin eski ifadeler var. Güncel sürüm için bu bölüm ve [teslim raporu](FINAL_GAME_REPORT.md) esas alınmalı.

## Test yöntemi

PIE içinde kamerayı hedefe çeviren ve AddMovementInput ile kontrol edilen normal karakter kullanıldı. İki kaçışta da karakter koordinatı, anahtar, kapı, can, sayaç veya sonuç değişkeni test amacıyla atanmadı. Kabin paneli E ve fareyle, eşya, kapı ve final panelleri E ile kullanıldı. Bu testler otomasyon destekliydi. [Olay kaydı](QA/route_events.log) ve [örnekler](QA/timeline.csv) ayrı koşular içeriyor.

| Senaryo | Gözlem |
|---|---|
| Sığınak | 05 A → asansör → 02 A → iki anahtar → asansör → 0 → kapı → izolasyon paneli. İlk sonuç örneği 501 sn, 100 can, Outcome 1. |
| Teras | 05 A → asansör → 02 A → iki anahtar → 10 kat batı merdiveni → 12 → kapı → tahliye paneli. İlk sonuç örneği 431 sn, 100 can, Outcome 2. |
| Kilit denemesi | Anahtarsız yeni koşuda E ardından ileri yürüyüş yapıldı. Karakter X 1403'te kaldı, iki anahtar false, Outcome 0. Hedefe yürüyüşün zaman aşımı bu testte beklenen sonuç. |
| Daire geçişleri | 11 normal kat × 2 konut × 5 güzergâh. 34 cm yarıçap ve 96 cm yarı yükseklikli kapsül izi. Giriş/mutfak yaklaşımı, salon, yatak odası, banyo, balkon. 110 güzergâhın 110'u açık. Kapı kanatları ve canlılar hariç tutularak görünürlük kanalı kullanıldı. Tam karakterle her oda gezilmedi. [Sorgular](QA/room_checks.json) |
| Kontroller | Ctrl ile kapsül 96 → 40 → 96 cm. Shift ile dayanıklılık 100 → 76. F ile TorchOn true. E ile UsedTV true. |
| Çanta | E ile fener ve ilk yardım alındı. İlk üç hücrenin kodları önce −1,1,0 ardından takasla 1,−1,0 ve taşımayla 1,0,−1 oldu. Panel dışına bırakınca aynı kaldı. Sağ tık Page 1, İncele Page 2. Hareket engellendi ve sayaç 417'den 369'a ilerledi. Tam canda H sonrası adet 1 kaldı. |
| Komşu | 5. katta yaralıya E ile yardım. İlk yardım 1 → 0, Helped 0 → 1. Daha sonra kurtarılan toplamı 4 → 5 oldu. |
| Menü | Başlangıçta 600 bekledi. Ayarlar Sheet 2. F6 ve F7 ile Quality 2 ve 3. 6 ve 7 ile VolumeMode 2 ve 1. Ses şiddeti akustik olarak ölçülmedi. |
| Canlılar | NPC konumları, panik, yaralı, mahsur ve kurtarıldı durumları kaydedildi. Batı merdiveni için güzergâh değişti. İlk tekrar koşusunda fare ve böcek üst kata çıktı. Birden çok farenin birbirini durdurduğu görüldü. Uzun koşuda 146 saniye kala bu aktörlerin çarpışma nesne tipi Pawn olarak denendi. Sabit dünya engeli korunarak geçiş tekrar başladı. |

Final koşuları son ses, hayvanlar ve envanter görsel düzenlemelerinden önce yapıldı. Sonraki uzun koşu farklı bir senaryodur. Her tuş, eşya birleştirme, her arıza türü ve bütün HUD durumları yeni haritada uçtan uca doğrulanmadı.

## Kesintisiz koşu ve yeniden başlatma

İlk L_SonSinyal denemesi editör kapanınca 287 saniye kala bitti. İkinci deneme 600,38 saniye sürdü. 599 örnek alındı. 5 → 12 → 5 → 3 → 12 güzergâhı oynandı. Sayaç baştan sona gerçek zamanda çalıştı. Hayvan çarpışma ayarı test sırasında değiştirildi. Oyuncu güvenliğini, süreyi veya kazanmayı değiştiren bir test komutu kullanılmadı.

- Su −310 cm'den 3.431,65 cm'ye çıktı. 37 örnekte yüzme, 4 örnekte su altında kalma görüldü. Oksijen 84'e düştü ve sonra düzeldi. Hasar ve boğularak ölüm bu koşuda gerçekleşmedi.
- Başlangıç, cam, asansör, kesinti, çarpma, moloz, çatı, ilk artçı, yangın kapısı, orta, geç ve son sarsıntı olmak üzere 12 benzersiz olay gözlendi. 1. kat ziyaret edilmedi. Cam ve asansör tekrar geçişlerde yinelenmedi. Çarpma sarsıntısı önceki olay sonrası bekleme nedeniyle yaklaşık 500 saniye kala gözlendi. Son sarsıntı 30 saniyede başladı ve 22 civarında söndü.
- Son zaman örneği Outcome 0 iken alındı. Bir sonraki sorguda 0 saniye ve Outcome 3 görüldü. Sinyal Kesildi ekranı süre dolmasını gösterdi. Enter dünyayı yeniden yükledi. 8 saniye sonra 592 saniye, kat 5, can 100, anahtarlar kapalı, ilk yardım 0, fener yok, yardım 0 ve Outcome 0 okundu.
- Yeniden derlemeden sonraki ayrı koşuda hayvan nesne tipi Pawn olarak doğrulandı. Fener incelemesi SM_Lamp ile açıldı. Yakınlaştırma 1 → 1,45, ölçek 2,68 → 3,886 ve açı yaklaşık 159° oldu. İlk yardım seçildi, Bırak ile 1 → 0, BP_PickupBase 840/1181/1549 konumunda oluştu. E ile geri alındığında 0 → 1 oldu.

## Önceki sürüm kayıtları

# Shelter 12 • Mekanik doğrulama • 14 Aralık 2026

## Kıyı 12 — Son Sinyal · 14 Aralık 2026

### Yeni başlangıç haritası

L_Kiyi, mevcut Shelter12 projesinin açılış ve oyun haritası oldu. Eski haritalar silinmedi. Bu sürüm oynanabilir bir prototiptir. 0–12 arası 13 kat, kat başına 305 cm, çift kollu merdiven, asansör, görevli masası, deniz, kent silueti, pist ve helikopter mevcut. Kat levhaları, 13 malzeme, üç yeni statik model ve üç özgün ses var. Projedeki Manny ve Quinn ile silahsız hareket animasyonları beş NPC üzerinde kullanıldı. Dışarıdan paket ya da Blender modeli alınmadı.

Ada 5. katta başlar. Boşluk açılışı atlar. Fener ve sağlık çantası başlangıç masasındadır. Asansörde panele bakıp E ile menüyü açın, 2'ye tıklayın ve çarpıyla kapatın. Karşı uçtaki görevli masasından iki anahtarı E ile ayrı ayrı alın. Giriş katı veya 12. kattaki işaretli çıkışa bakıp E kullanın. İlgili anahtar yeterlidir. Enter finalden yeniden başlatır. Su yükseldikçe giriş katına erişim zorlaşır.

BP_ShoreMode, BP_ShoreDirector, BP_ShoreHUD ve BP_ShoreExit mevcut karakter, kat, envanter, asansör, deprem, su ve NPC sistemlerini kullanıyor. Kamera hareketi, altyazı, atlama, süreye bağlı telsiz mesajları, görev ve final ekranları Blueprint grafikleriyle yürür. Ortam sesi SpawnSound2D ile bileşen üzerinden başlatıldı. Karakter seslendirmesi yoktur.

### PIE doğrulaması

- İlk geçişte masaya yapılan bakış izi anahtarları kaçırdı. Konum, model ve çarpışma değişti. Sonraki denemelerde iki bayrak sırayla false/false, true/false ve true/true oldu.
- Sığınak rotasında karakter hareket komutlarıyla yürüdü. Kabin paneli E ile açıldı. Fareyle 2 ve ardından 0 seçildi. Kabin 1525, 610 ve yaklaşık 0 cm yüksekliklerine geldi. Çıkışta E ile Outcome 1, can 100 ve 515 saniye kaldı. SIĞINAKTA ekranı görüldü.
- Enter ile aynı harita yeniden yüklendi. İlk ölçümde 598 saniye, 100 can, iki anahtar false, Outcome 0 ve kabin 1525 cm idi. Eski PIE dünyasına gönderilen test betiği tuş bırakma çağrısı TypeError verdi. Yeni dünyadaki değerler ayrıca okundu.
- Çatı rotasında yürüyüş, bakış ve E otomatik uygulandı. Kabin hedefi Command değişkenine verildi. Kabin hareketi ve taşıma gerçek PIE fiziğiyle gerçekleşti. 5 → 2 → 12 sonunda z 3758 cm, 532 saniye, 100 can, her iki anahtar true, Outcome 2 ve TAHLİYE ekranı görüldü.
- 11 Blueprint yeniden derlendi. ShoreDirector, ShoreHUD, ShoreExit, ShoreMode, FloorManager, NPCBase, NPCManager, ElevatorCabin, EarthquakeManager, TsunamiManager ve PlayerCharacter Event Graph taramasında hatalı düğüm bulunmadı. HUD ve yönetmen son değişiklikten sonra ayrıca derlendi.
- İlk sığınak denemesinden sonra editör PythonScriptPlugin içinde erişim ihlaliyle kapandı. Kaydedilmiş harita yeniden açıldı. Sonraki testler yeni oturumda çalıştı. Navigasyonun katman bütçesi 3'ten 32'ye çıkarıldı. Günlük Saved/Logs/Kiyi.log içinde bulunur.

- Son tam çatı tekrarı 527 saniye kala Outcome 2 verdi. Pist ışıkları kısıldıktan sonra son kadraj ayrıca Outcome 2 elle atanarak incelendi. Bu son görsel kontrol rota testine dahil edilmedi. Son oturumda kaydedilmemiş içerik ve harita listeleri boştu.

### Sınırlar

Çıkışlar anahtarla etkileşimde sonlanıyor. Kapıdan geçerek fiziksel tahliye ve helikoptere binme sahnesi yok. Helikopter geometrik bir model. Karakterler hazır mankenler. Bazı eski test bildirimleri ve İngilizce durum adları görülebilir. Yeni haritada 600 saniyelik kesintisiz koşu, bütün katlarda NPC navigasyonu, tüm su ve elektrik arızaları, hayvan davranışları, bütün envanter işlemleri ve paketlenmiş sürüm doğrulanmadı. Bu haritanın performansına ilişkin ölçüm yapılmadı.

### Önceki laboratuvar çalışması

L_IlkMekanikler doğu kanadında 13 bölgeli elektrik paneli, oda anahtarı, sigorta, jeneratör, kablo, fener ve NPC testleri eklendi. LabAI editör modülü Behavior Tree ve navigasyon üretimine yardım eder. Oynanış Blueprint üzerinde kaldı. BB_NPC, BT_NPC, karakter rolleri, konuşma tablosu ve NPC durumları kuruldu.

Laboratuvar PIE oturumunda fareyle 10. bölge kesildiğinde şebeke açık ve 0. kat normal kaldı. Fener pili 100 → 98,9, kablo temasında can 100 → 72 oldu. 0. kat kesilince hasar durdu. İlk yardım 1 → 0, yardım ve kurtarma sayaçları 1 oldu. Merdivende NPC yüksekliği 90 → 174 cm izlendi. Yapay su testinde oksijen 100 → 36 → 0 ve can 80 oldu. Derin suda NPC hâlâ yürüyüş navigasyonunu kullanıyor. Sıkışmış NPC'nin kurtulmuş sayılması sorunu açık. Önceki 1899 karelik laboratuvar ölçümü ortalama 59,34 FPS verdi. Bu değer L_Kiyi'yi temsil etmez.



## Deprem tetikleyicileri ve dinamik aydınlatma • 14 Aralık 2026

### Uygulanan sistem

L_IlkMekanikler üzerinde BP_EarthquakeManager, BP_EarthquakeTrigger, BP_FloorManager, BP_DisasterManager ve BP_DestructionManager birlikte çalışıyor. DT_EarthquakeEvents tablosu ST_EarthquakeEvent yapısını ve E_EarthquakeTriggerType ile E_EarthquakeIntensity seçeneklerini kullanıyor. Altı zaman olayı ve yedi bağımsız kat olayı mevcut. 5. kat ve 600 saniye aynı Start satırını kullanır. Sahnedeki 13 tetikleyici, RowKey alanıyla birer satır okur. UseTable kapatıldığında örneğin Blueprint değerleri geçerlidir. HasTriggered oyun sırasında örnekte tutulur. Kalıcı tabloya yazılmaz.

Aynı anda yalnızca bir deprem çalışır. Önce zamana bağlı olaylar, ardından giriş sırasıyla kat olayları işlenir. Varsayılan Cooldown, önceki sarsıntının bitiminden itibaren 15 saniyedir. Kat algılama asansör hareket ederken de çalışır. Bu nedenle hızlı bir yolculukta sıradaki olay oyuncu ilgili kattan ayrıldıktan sonra başlayabilir. Eşik ve gerçekleşme zamanı farklı olabilir.

BP_DestructionManager kameraya yalnızca hesaplanan açının önceki değere göre farkını uygular. Başlangıç ve bitiş geçişleri vardır. CameraScale tüm tabloya uygulanır. Sığınak içinde şiddet %18'e iner. Yeni yıkım ve deprem parçası hasarı engellenir. Sürekli bina hareketi kullanılmaz. Laboratuvardaki dalga, Impact olayına bağlandı. Bütün laboratuvarı otomatik olarak su altında bırakmadan dalga cephesini gösterir.

### Parkur

Başlangıç konumu deprem istasyonlarına bakar. Yakındaki ikinci düğme sırası 510 saniye, 1. kat, şiddet, süre, aynı kata tekrar giriş, çakışma, kamera, tam geri sayım ve yeniden başlatma içindir. Düğmeye bakarak E tuşuna basın. 600 sn ve YENIDEN düğmeleri aynı haritayı yeniden yükler. Test girdileri 0,7 saniye sonra temizlenir. Bir defalık olaylar yeniden başlatmaya kadar harcanmış sayılır.

### PIE sonuçları

- Karakter kabine yürüdü. Hedefler Command alanından verildi. Katlar arası ışınlama yapılmadı. 1. kat borusu sızdırdı. 0. kata dönüp tekrar 1. kata çıkıldığında olay seri numarası 2 olarak kaldı. 5. kattan geçerken başlangıç olayı tekrarlanmadı.
- 4. kat yangın kapısı sıkıştı. 7. katın altı cam parçası ayrıldı. 8. kat olayı EmergencyStop üretti. 10. kat olayı şebeke ve kabin enerjisini kesti. 11. katın üç moloz parçası Z 3599'dan 3372'ye düştü. 12. kat hafif sarsıntısı 187–189 oyun saniyelerinde çalıştı.
- Çakışma düğmesine yürüyerek ulaşıldı. E ile 510 ve 4. kat test girdileri aynı anda alındı. Önce Impact, sonra FireDoor çalıştı. Bir başka denemede manuel sarsıntıdan 15,00 saniye sonra Impact başladı. Zafer ve diğer oyun sonu testlerinde Outcome doğrudan değiştirildi. Dört bekleyen olayın tamamı iptal edildi.
- ShelterInside doğrudan etkinleştirildi. Şiddetli testte 0,45 yerine 0,081 kamera genliği ölçüldü ve EnableDestruction kapalıydı. Sonunda genlik sıfırlandı, kamera giriş açısına döndü ve yürüyüş hızı 260 cm/sn idi.
- 0 ve 10. katta ikişer BP_GridLight bulunuyor. Güç arızası testinde ana ışık 2100'den sıfıra, yedek ışık sıfırdan 650'ye geçti. Güç geri verildiğinde ikisi de eski değerine döndü. Dalga oyuncu kamerasına ikinci bir sallantı eklemedi.
- 14 etkileşim sınıfında Event Interact bağlantısı ve asansörde 11 adlandırılmış durum doğrulandı. OnEarthquake bildirimi çalışan istasyonlarda alındı. Önceki aşamalara ait aşağıdaki kayıtlar tarihseldir.

### Kesintisiz geri sayım

Tek PIE oturumu içinde merkezi sayaç 600'den 0'a indi. 601 farklı sayaç değeri kaydedildi. Oyun saati 600,54 saniyeyi, ölçüm saati 630,953 saniyeyi gösterdi. Arka planda çalışan editörde yaklaşık 30 saniyelik bir gecikme görüldü. Tablo süreleri oyun saatiyle ölçüldü. Bu oturum ön plan FPS testi değildir.

| Kalan saniye | Olay | Süre (sn) | En yüksek kamera genliği |
|---:|---|---:|---:|
| 600 | Start | 8,001 | 0,52 |
| 510 | Impact | 6,000 | 0,68 |
| 405 | FirstAftershock | 3,000 | 0,17 |
| 270 | Midpoint | 5,000 | 0,32 |
| 120 | Late | 6,000 | 0,52 |
| 30 | Final | 8,000 | 0,68 |

Altı olay da birer kez tetiklendi. Süreleri çakışmadı. Sarsıntılar arasında kamera genliği sıfırlandı. Envanter açıkken sayaç 515'ten 501'e indi ve Impact olayı çalıştı. Zaman aşımında Outcome 3, bekleyen olay sayısı 0, kamera genliği 0 oldu.

YENIDEN düğmesine yürüyerek ulaşıldı. Sayaç 591 iken E ile aynı harita yeniden yüklendi. İlk ölçümde sayaç 599, oyuncu (-523, 846, 98), seri numarası 1 ve olay Start idi. Bekleyen olay, boru hasarı, kapı sıkışması ve cam kırılması sıfırlandı.

### Kapsam ve doğrulanamayanlar

- Önceki iki deneme sırasıyla 498 ve 74 saniye kala kesildi. Bu denemeler tam test sayılmadı. Kayıt kilidi nedeniyle diske geçmeyen üç paket Unreal'ın oluşturduğu geçici kayıtlardan geri yüklendi. Ardından editör yeniden açıldı ve 90 Blueprint, Widget Blueprint ve arayüz için toplu derleme yapıldı. Event Graph hata sayısı sıfırdı. Kayıt sonrasında kirli harita veya içerik paketi kalmadı.
- LabEditor ve LabRows yalnızca editör araçlarıdır. Oynanış Blueprint grafiklerinde çalışır. Editör başlangıcında proje testinden önce iki genel LogAutomationTest Condition failed kaydı görüldü. Bunların nedeni belirlenmedi. Önceki karma ön plan ve arka plan CSV örneği 1191 karede 19,42 FPS, GameThreadTime 9,504 ms, GPUTime 4,921 ms ve Exclusive/AllWorkers/Physics 0,449 ms ortalaması verdi. 131 kare 250 ms'yi aştığından bu sonuç ön plan performansı olarak yorumlanamaz.
- Bu turda iki kaçış finali baştan sona tekrar oynanmadı. Sığınak koruması bir durum girdisi ile sınandı. Her yıkım türünün gerçek temas hasarı, tüm NPC ve fare tepkileri, bütün test düğmelerinin tek tek fare ve klavyeyle kullanımı ve profesyonel ışık tasarımı tamamlanmış sayılmıyor.
- Test kanıtları Saved/Logs/Schedule.log, Saved/Logs/Shelter12.log ve Saved/Integration/VerifiedTimeline.jsonl dosyalarında bulunuyor.



## Asansör ve acil tahliye • L_IlkMekanikler • 14 Aralık 2026

Başlangıç kabine bakıyor. Mavi iç panele E ile bakarak kat seçin. Turuncu panel alarm ve kurtarma için. Arızada R kurtarma hareketini başlatır. Kapak için yukarı bakıp E tuşunu basılı tutun. Kat hizasındaki manuel duruşta E ile kapıyı zorlayabilirsiniz. Dış test panosunda DUR, SU, DEPREM ve ARA KAT anahtarları bulunuyor.

### PIE ölçümleri

- Zemin katta yürüyerek kabine girildi. Birinci kat fareyle seçildi. Sonraki duraklar Blueprint Command girişine 2, 2 ve 3–12 dizisi verilerek sınandı. 1–12 sırasıyla kaydedildi. Her durakta ilgili katın iki kanadı açıldı. Kabin yüksekliği kat başına 305 cm, oyuncunun merkezi zeminden 103 cm yukarıdaydı. Bu testlerde oyuncu ışınlanmadı.
- Panel açıkken sayaç 528’den 472’ye indi. Envanter açıkken R tahliyeyi başlatmadı.
- Eşikte oyuncu varken kabin 305 cm'de ve açıklık 82 cm'de kaldı. Geri çekilince kabin 610 cm’ye çıktı. Birinci kattaki dış düğmeye E ile basınca boş kabin 305 cm’ye geri geldi.
- Güç yöneticisinin kesinti durumu tetiklendi. Kabin 572 cm’de durdu. Normal ışık söndü, acil ışık yandı. R kurtarmasıyla 610 cm’ye ulaştı ve açıklık 82 cm oldu. Güç dönünce DoorOpen gözlendi.
- Ara kat duruşunda 196,48 cm’de kapılar kapalıydı. Kapak etkileşimi ile kabin tavanı geçiş seviyesine hizalandı. E basılıyken ilerleme tamamlandı. Oyuncu tırmandı ve 1. kat sahanlığında Z 403 cm’de kontrolü geri aldı. Dayanıklılık 100’den 85’e indi.
- Son eklenen manuel açma testinde ManualStop doğrudan etkinleştirildi. Kat hizasında E basılıyken ilerleme %24 ve %80 üzerinden tamamlandı. Pried doğru oldu, açıklık 0’dan 82 cm’ye çıktı. Yenilenme ile son dayanıklılık 91 oldu.
- TestFlood ile Flooded görüldü. Su altında oksijen 94’ten 84’e düştü, yüzeye dönünce 100’e çıktı. Doğal tsunami dalgası ve elektrikle eşzamanlı hasar bu turda doğrulanmadı.
- DEPREM düğmesine yürüyerek gidilip E ile basıldı. EmergencyStop başladı. BP_LabFracture parçalarının sekizi de 283 cm’den ayrılıp fizik simülasyonuyla 6–23 cm merkez yüksekliğinde durdu. Oyuncuyu engellememeleri için Pawn çarpışması kapalı. Harita PIE içinde OpenLevel ile yeniden yüklenince sekizi de başlangıç konumuna döndü, test anahtarı sıfırlandı ve kabin paneli yeniden açıldı.
- Merkezi etkileşim değişikliğinden sonra apartman kapısına yüründü. E ile Closed 0’dan Open 1’e geçti. Bütün kapı türleri bu turda tekrar sınanmadı.

### Derleme ve açık işler

78 Blueprint, arayüz ve Widget Blueprint için toplu derleme ve kayıt kontrolünde Event Graph hatası bulunmadı. Son elle açma değişikliği sonrasında BP_ElevatorCabin ayrıca derlendi ve kaydedildi. 613 düğüm, sıfır grafik hatası ve kaydedilmemiş sıfır harita veya içerik paketi görüldü. PIE kapatıldı. Editör L_IlkMekanikler üzerinde kaldı. Ölçümler Saved/Logs/Shelter12_2.log içindeki IV satırlarında bulunuyor.

BPI_Interactable için oyuncudaki arayüz sorgusu ve Interact mesajı bağlı. Hedef sınıflara arayüz ataması tamamlanmadı. Bu sınıflar mevcut ApplyDamage ve AnyDamage yolunu kullanıyor. E_ElevatorState tipli değişken bağlı, editördeki enum seçenekleri varsayılan adlarda. Oyun durum metni ayrıca üretiliyor. ESC, bütün panel tuşları, oyun içi yeniden başlatma düğmesi, son değişiklik sonrası bütün rotaların tekrarı ve çevresel yıkımın tamamı doğrulanmadı. Önceki bölümler daha eski test kayıtlarıdır.


## Tek deneme alanı • L_IlkMekanikler • 14 Aralık 2026

Son düzenlemeler yalnızca L_IlkMekanikler ve bu alana ait Blueprint'lerde yapıldı. Başlangıç konumu ilk kapıya bakıyor. Önceki harita testleri aşağıda tarihsel kayıt olarak korunuyor.

- Düz ilerleyip yeşil işaretlerde E ile etkileş. 01 daire, 02 kilit, 03 sıkışmış kapı, 04 otomatik kapı, 05 çekmece, 06 dolap, 07 pencere, 08 ışık, 09 çift kanat. Turuncu kutu sığınak anahtarı. Sığınak 0. kattaki hareket parkurunun sonunda.
- Sağdaki asansörün yanındaki yeşil kutu teras anahtarıdır. Turuncu pano elektrik devresini açıp kapatır. Asansörde yukarı ve aşağı okları hedef katı değiştirir. R acil tahliye. 4. katta E basılı tutularak zorlanan kapı var. 12. katta teras ve E ile çalışan yeşil tahliye hedefi var. Ara katlar platform olarak bırakıldı.
- T ile deneme derinliği değişir. Y, beş saniye sonra dalgayı tetikler. Y sonrası T suyu geri çeker. Kırılan cam için yeni PIE oturumu gerekir. 
- Aynı seviyede PIE ile kabin 0 → 4 → 12 hareketi ve kapı aralığı 82 ölçüldü. Kat yöneticisi 340 cm ayarından dolayı 12 yerine 11 gösteriyordu. Haritadaki değer 305 cm yapıldı. Tekrarda 4. katta ekranda ve değişkende 4 doğrulandı. 12. kat platformundaki ayrı ölçümde CurrentFloor 12 oldu.
- Konumlar arasında ışınlanılan sığınak testinde turuncu kutudan E ile anahtar alındı. Kanat 90° açıkken sonuç 0, içeride kapanırken 58,5° ve sonuç 0, tamamen kapandıktan sonra 0° ve sonuç 1 görüldü. 
- Kontrollü testte konumlar arasında ışınlanarak yeşil kutu E ile alındı, teras 90 derece açıldı, girişte sonuç hâlâ 0 iken tahliye etkileşimi sonucu 2 oldu. Y testinde Hit ve IsDamaged doğru, su 49 cm, T sonrası su −200 cm ve güç arızası kapalı ölçüldü.
- Önceki 600 saniye tekrarında L_GameplayPrototype normal hızda 605,16 oyun saniyesine ulaştı. Test için karakter başlangıçta 12. kata taşındı. Sayaç 601,16. saniyede sıfır, can 100, dış su 3856,7 cm, sığınak −6 cm, sonuç 3 idi. Neden Injury kalmıştı. Düzeltme sonrasında L_IlkMekanikler içinde sayaç 2'ye ayarlanarak sıfıra kadar çalıştırıldı ve Timeout ile sonuç 3 ölçüldü. Bu kısa tekrar tam süre koşusundan ayrıdır.

### Doğrulama sınırları

BPI_Interactable içinde Interact işlevi oluşturuldu. Uygulayan sınıf bağlantısı tamamlanamadı. Etkileşimler kamera izi ve mevcut Blueprint olaylarıyla çalışıyor. Kilitli kapıların duvarlara ve her açıya göre dinamik açıklık hesabı yok. Çarpışma koruması, açılma alanı ve geçici hareket sınırları kullanılıyor. Cam parçaları kontrollü hareket ediyor. Serbest fizik simülasyonu yok. Su basıncı bölgesel bir yaklaşımla hesaplanıyor. Farklı odalar arasında hacim korumalı akış simüle edilmiyor. Bu haritada iki rotanın tamamı baştan sona yürünerek tekrarlanmadı. Aşağıdaki tam rota sonuçları önceki haritada alındı.

## Kapılar, kilitler, hareketli nesneler ve asansör • 14 Aralık 2026

Bu bölüm 14 Aralık PIE sonuçlarını içeriyor. Aşağıdaki 13 Aralık kayıtları önceki sürümlere aittir.

### Nerede denenir

- L_IlkMekanikler başlangıcında sola dön. Y = −825 cm çizgisinde X = 180 cm'den başlayıp her 440 cm'de bir istasyon var. Daire, kilitli kapı, sıkışmış kapı, otomatik kapı, çekmece, dolap, pencere, ışık ve çift kanat sırasıyla yerleştirildi. Sığınak anahtarı dolapta. T yalnızca bu haritada su seviyesini değiştirir.
- L_GameplayPrototype içinde 4. kattaki yangın kapısında E'yi basılı tut. Asansörde yukarı ve aşağı oklarıyla kat seç. Elektrik kesilirse R, su seviyesine göre erişilebilir en yakın kata tahliye başlatır. Kabin hareketi suyun üstünde kalabilecek en üst kata kadar sınırlandırılır. En üst kat da su altındaysa güvenli alan garantisi yoktur.
- Ana projeyi UE 5.8.4 içinden aç. Windows dosya ilişkilendirmesi denemede 5.7.4 başlattı. Bu sürüm haritayı okuyamadı. 5.7 ile harita kaydedilmedi.

### Blueprint uygulaması

- BP_MovingFixture ortak üst sınıftır. Gerçek Timeline oynatma konumu kapı dönüşünü ve ray hareketini besler. HingePivot, DoorLeafMesh, DoorFrameMesh, HandleMesh, CollisionComponent ve InteractionPoint ayrı bileşenlerdir. Ses alanlarına geçici sesler atandı. Kanat yönü ve hızı değiştirilebilir. Çocuk sınıflar farklı ayarlarla aynı grafiği kullanır.
- BP_DoorBase ana rotaların ortak üst sınıfıdır. BP_ShelterDoor ve BP_TerraceDoor ikişer kanat olarak ana haritaya kondu. Bu kanatlar mevcut zamanlayıcılı Swing mekanizmasını kullanır. Sığınak girişinde BP_SafeZone seviyesi korunur. Anahtar kimlikleri korumalı slotlarda −2 ve −3 olarak tutulur.
- BP_ItemBase içindeki ContainerID ile çekmece ve dolap eşyalarının görünürlüğü ve çarpışması yönetilir. BP_Window kırıldığında dört geçici parça kontrollü düşer ve rüzgâr ses olayı çalışır. BP_LightSwitch, BP_PowerManager üzerinden beslenen yerel ışığı kontrol eder.
- 65 Blueprint, Widget Blueprint ve arayüz toplu derlendi. Grafik hata listesi ve kaydedilmemiş proje paketi listesi boştu. Test otomasyonu Saved/Integration/test_door_lab.py ve test_escape_routes.py içindedir. Oynanış Blueprint grafiklerindedir.

### PIE ölçümleri

- E ile normal kapı Closed → Open → Closed. Kapalı kanada doğru süpürmeli hareket X 5'ten 140,7 cm'ye kadar ilerledi ve kanadı geçmedi. Eşikte kapanma talebi geldiğinde konum (175, −825, 98) sabit ve açıklık 1,0 kaldı. Geri çekilince açıklık 0,0 oldu. Otomatik kapı yaklaşınca açılıp uzaklaşınca kapandı. Çift kanadın açıldığı gözlendi.
- Kilitli kapı anahtarsız ve yanlış anahtarla açılmadı. GridAction içindeki Kullan işlemi test için doğrudan çağrıldı. Yanlış anahtar −3 yuvasında kaldı. Doğru anahtar −2 yuvasında kaldı ve kapı açıldı. Fareyle Kullan düğmesi bu testte ayrıca tıklanmadı.
- Sıkışmış kapıda kısa basış tamamlanmadı. 4. kat yangın kapısında ilerleme 0 → 0,15 → 1 ve dayanıklılık 100 → 92 → 55. Kapı Open oldu. Ana rota bu kapıya bağımlı değil.
- Çekmecedeki paket E ile alındı ve FirstAid 0 → 1 oldu. Dolap kapalıyken iki eşya için Exposed ve çarpışma kapalıydı. Açılınca ikisi de etkinleşti. Not alındı ve HasNote doğru oldu. Işık durumu Closed / görünmez → Open / görünür. Pencere Broken durumuna geçti, ShardTime 0,62 → 1,15 ve WindPlayed doğru ölçüldü.
- Basınçlı çift kanat testinde Pressure 0,605 ve oyuncuda sürüklenme görüldü. İlk uzun oturumda 4. kat kapısı arkasında 93,2 cm ve kırık pencere bölgesinde 822,5 cm birikim ölçüldü. Sığınak −6 cm'de kaldı.
- İki rota ayrı yeni PIE oturumunda hareket ve E girdileriyle tamamlandı. Rotalarda ışınlanma veya anahtar verme yapılmadı. Sığınak kapısı 90° açıkken Outcome 0, oyuncu içeride ve açı 0° iken Outcome 1 ve 553 saniye kaldığı gözlendi. Teras kapısı 78° açılırken Outcome 0, helikopter etkileşimi sonrası Outcome 2 ve 543 saniye kaldığı gözlendi. İki testte de can 100 ve iki görev anahtarı korundu. Sonuç ekranının görünümü ayrıca kontrol edilmedi.
- Kabin 5'ten 6'ya çıkarken PIE içinde pano devresi kesildi. Z 1599'da kabin durdu, kapı aralığı 0 ve Stranded doğru oldu. R ile Emergency etkinleşti. Kabin Z 1525'e, oyuncu Z 1629'a döndü ve kapı aralığı 82 oldu. Tahliye katının su nedeniyle yukarı değiştiği özel durum ayrıca sınanmadı.
- İlk normal hız koşusunda oyuncu 12. kata taşındı. Son ölçüm 588. saniyede sayaç 13 ve can 100 idi. PIE sıfırdan önce kapandı.


# Shelter 12 • Mekanik doğrulama • 13 Aralık 2026

## Dinamik su • 13 Aralık 2026 • PIE

L_IlkMekanikler açık bırakıldı. T kuru, 45, 105, 205 ve 460 cm arasında ilerler. Sol Ctrl karada eğilme, suda dalma, Space yükselme. Ana senaryo L_GameplayPrototype içindedir. T yalnızca çalışma haritasında etkin. Testler editör otomasyonuyla gerçekleştirildi. Oynanış Blueprint üzerinden çalışıyor.

### Uygulama

- BP_TsunamiManager, CF_FloodRise eğrisini saniye ve kat cinsinden okur. Ana haritada gecikme 90 s, başlangıç −8 cm, kat 305 cm. StoreyHeight su eğrisini ölçekler. Bina geometrisini taşımaz.
- BP_WaterSurface, BP_WaterVolume, BP_SafeZone ve BP_WaterCurrent su yüzeyini, yerel derinliği, ayrı sığınak seviyesini ve iki yönlü koridor akıntısını yönetir. BP_WaterLeak eşikleri kapı, merdiven ve pencere konumlarına yerleştirildi. BP_TsunamiImpact dalga ve kamera girdisini tetikler.
- BP_FloodZone pano durumunu izler. BP_FloatingObject ağırlığa göre çarpışma taramalı hareket uygular. Sekiz geçici nesne türü kutu geometrisi kullanır. BP_SurvivalComponent başın konumuna göre oksijeni ve boğulmayı işler.
- 51 Blueprint, Widget Blueprint ve arayüz toplu derlemeden geçti. Event Graph hata listesi ve kaydedilmemiş içerik paketi listesi boştu. PIE kapatıldı. Blender modeli eklenmedi.

### Ölçümler

- Ana haritada otomatik hareket ve tuş girdileriyle 5 → 2 → 0 ve 5 → 2 → 12 rotaları tamamlandı. İki anahtar, can 100, Outcome 1 ve 2. İlk hareketten sonuca yaklaşık 37 ve 53 saniye. İkisi de ilk dalgadan önce. Zafer ekranının görünümü ayrıca incelenmedi.
- Gecikme kısaltılan ayrı PIE koşusunda eğri 1,00 / 2,33 / 4,33 / 6,33 saniyede 7,86 / 29,01 / 60,73 / 92,45 cm üretti. Tab açıkken kalan süre 563 → 557. Çarpma anında başlangıç konumundan cam tetiklendi ve moloz Z 1745 → 1545 oldu. İlk denemedeki mesafe engeli düzeltildi.
- 62 cm suda yürüme çarpanı 0,726. 190 cm'de akıntıya karşı S ile X −599 → −652. Ctrl ile merkez Z 146 → 97, baş su altında. Space ve yüzeye dönüşle oksijen yenilendi. −8 cm'de yüzme kapandı. Karada Ctrl testi Z 98 → 42 → 98. Laboratuvarda kısa T girdisi düzeltildikten sonra 205 cm, oksijen 96 → 93 → 100 ölçüldü.
- Derin su testi için PIE içinde su 2800 cm ve oksijen 15 yapıldı. Oksijen 8'de düşük nefes, sıfırda can 27 → 21 → 0, LastCause Drowning ve Outcome 3. Harita yeniden yüklemesinde 1800 cm ve oksijen 82 durumundan −8 cm, oksijen 100, yüzme kapalı, Hit kapalı durumuna dönüldü.
- 195 cm suda hafif nesne Z 18 → 194 ve X 182 → −12, ağır moloz Z 18. Duvar çarpışması her nesne için ayrıca ölçülmedi.
- Çift elektrik hasarı kaldırıldı. Su 360 cm, can 100 → 86 → 79. Pano olayından sonra GridOnline ve LiveWater kapandı, can 79'da kaldı. Kapı açık durumu verilince sığınak −6 → 45,7 cm oldu. Kapatıldıktan sonra dış su 360 cm iken iç seviye 45,7 cm'de kaldı.
- Su yükselirken NPC, fare ve böcek Z değerleri 1617 / 1527 / 1528 → 1702 / 1739 / 1740 oldu. 1830 cm'de üçü de Submerged durumuna geçti. Asansör arıza durumu gözlendi. Bu koşuda pano da kapalı olduğundan yalnızca suyun etkisi ayrı ölçülmedi.
- Performans örneğinde simge durumundaki editörde 6 saniyede 18 Slate aralığı, 2,99 Hz ve en uzun aralık 375 ms. Bu veri ön plandaki oyun FPS'sini göstermiyor.

- Son tam çatı tekrarı 527 saniye kala Outcome 2 verdi. Pist ışıkları kısıldıktan sonra son kadraj ayrıca Outcome 2 elle atanarak incelendi. Bu son görsel kontrol rota testine dahil edilmedi. Son oturumda kaydedilmemiş içerik ve harita listeleri boştu.

### Sınırlar

- Su bölgesel yükseklik ve eşiklerle modelleniyor. Sızıntılar ayrı odalara debi dağıtmıyor. Hareket, yüzey takibi olan Flying modu ile çalışıyor. Canlılar sınırlı yüksekliğe kaçıyor ve tamamen su altında kalabiliyor.
- Ses, kamera sarsıntısı, HUD ve sonuç ekranları için görsel veya işitsel kalite doğrulaması yapılmadı. Tam 600 saniyelik kesintisiz oynanış, ön plan FPS ve tüm su seviyelerinde kaçış denenmedi. Rota testleri son laboratuvar ve çevre düzenlemelerinden önce yapıldı.


## Envanter
- L_IlkMekanikler içinde başlangıcın sağındaki masadan E ile paket, fener, not ve teras anahtarı alındı. Tab açılıp kapandı. Sayaç panel açıkken azaldı. Hareket engeli ve JumpMaxCount kapanınca geri alındı. ESC testi Unreal konsolunun simüle edilmiş tuş girdisini kullandı. Editörün fiziksel Esc kısayolu PIE'yi durdurabilir.
- Sekiz dolu kutu test verisiyle hazırlandı. Normal paket yerinde kaldı, teras anahtarı korumalı alana eklendi. İki paket birleştirildi, fenerle yer değiştirildi. Panel dışına bırakıldığında miktarlar korunmuştu.
- PIE fare girdileriyle seçme, sağ tık menüsü, kuşanma, okuma, döndürme ve ölçekleme denendi. Önizleme geçici geometri kullanıyor. Kullan ile can 42 → 82, çift tık ile 55 → 95 oldu. Tam canda paket tüketilmedi. Yere bırakılan paket E ile geri alındı. Masa önünde bırakma engellendi, açık zeminde başarılı oldu. Fener ışığı kameraya bağlı, F çanta açıkken çalışmadı.
- WBP katmanları OnPaint kullanıyor. BP_PlayerCharacter kutu durumunu ve OnInventoryChanged olayını, BP_InventoryComponent kapasite ve seçilen eşya kurallarını yönetiyor. BPI_Inventory.RefreshInventory oluşturuldu ancak bileşene bağlanması doğrulanmadı. Seçim yenilemesi periyodik dispatcher üzerinden gerçekleşiyor.
- Fiziksel masaüstü sürüklemesi ilk denemede tutarsızdı. Doğrulanmış taşıma testleri PIE içinde fare basma, konum ve bırakma girdileri ile yapıldı.

## L_GameplayPrototype
A ve B testlerinde karakter hareket girdisi ve bakış yönü otomasyonla yönetildi. Asansör ve etkileşim için tuş simülasyonu kullanıldı. Başarılı kesintisiz koşularda karakter ışınlanmadı ve anahtar ya da sonuç değişkenleri elle verilmedi. Tekrar testi Saved/Integration/test_escape_routes.py içinde.
- A geçti. 5 → 2 → 0. İki anahtar korundu. Sığınak kapısı kapandı, Outcome 1 ve SHELTER | SAFE görüldü.
- B geçti. 5 → 2 → 12. Teras kapısı açıldı. Boarding noktasına bakılarak E kullanıldı, Outcome 2 ve HELICOPTER | EVACUATED görüldü.
- C hızlandırılmış PIE testi. Yalnızca oturumdaki su başlangıç yüksekliği ve gecikmesi değiştirildi. Başlangıç oksijeni 6, ilk yardım adedi 1 olarak ayarlandı. Su 1957 cm'den 2048 cm'ye yükseldi. Yüzme ve su altında kalma etkinleşti. Oksijen 0, can 70, H sonrasında can 96 ve paket 0, ardından can 0 ve Outcome 3 ölçüldü. Normal 600 saniyelik sürenin tamamı beklenmedi.
- D ayrı PIE denemeleri. 2. kat E çağrısı, 5 → 4 taşıma, 5 → 12 çıkış ve yaya çıkış doğrulandı. Şebeke arızası testte Tripped ile tetiklendi. Kabin 1410 cm'de durdu, R ile zemine indi, DoorGap 82 oldu ve karakter dışarı yürüdü. 12. katta şaft geçişinde sadece karakter kapsülü ve Tower_Facade arasındaki hareket çarpışması geçici olarak yok sayılıyor. Kalıcı cephe modeli geldiğinde açıklık geometriye işlenmeli.
- E kontrollü test. NPC konuşması Talked değerini değiştirdi. Yaklaşınca fare kaçtı. Yükselen su sırasında NPC Triggered, fare FloodRisk ve Fleeing etkinleşti. Koridor boyunca çarpışma kontrolü açık hareket denemesinde NPC Y 131,7 ve fare Y 137,3 cm'de durdu. Fare oyuncuyla doğrudan çarpışmayı yok sayıyor. Bu test tüm yapay zekâ davranışlarını kapsamıyor.

## Sınırlar
- Testlerin bir kısmında otomatik konumlandırma, zamanlama ve başlangıç durumu kullanıldı. PIE testleri paketlenmiş oyun doğrulaması değildir.
- Önizleme model seçimi geçici geometrilerle sınırlı. BPI bağlantısı, fiziksel ESC ve tüm ekran ölçeklerinde hızlı fare hareketleri açık doğrulama konuları. Tam Phase 01 kabulü yapılmadı.
- Aşağıdaki daha eski durum metinleri tarihsel kayıttır. Yukarıdaki sonuçlar çelişki halinde önceliklidir.

---

# Shelter 12 — Phase 01 | 13 Aralık 2026

UE 5.8.4, Shelter12.uproject. Kurulu diğer sürüm 5.7.4. Unreal'ın 20 karakter uyarısı nedeniyle dosya adı kısa tutuldu. Yeni proje Epic First Person BP tabanlıdır. Eski proje kullanılmadı. Oynanışta C++ veya Python yoktur.

## Diskte doğrulanan dosyalar
- Content\Shelter12\Blueprints\Audio\BP_AmbientManager.uasset
- Content\Shelter12\Blueprints\Characters\BP_PlayerCharacter.uasset
- Content\Shelter12\Blueprints\Core\BP_ShelterGameInstance.uasset
- Content\Shelter12\Blueprints\Core\BP_ShelterGameMode.uasset
- Content\Shelter12\Blueprints\Core\BP_ShelterGameState.uasset
- Content\Shelter12\Blueprints\Core\BP_ShelterPlayerController.uasset
- Content\Shelter12\Blueprints\Disaster\BP_DisasterManager.uasset
- Content\Shelter12\Blueprints\Environment\BP_FloorManager.uasset
- Content\Shelter12\Blueprints\Environment\BP_PowerManager.uasset
- Content\Shelter12\Blueprints\Objectives\BP_ObjectiveManager.uasset
- Content\Shelter12\Blueprints\Water\BP_TsunamiManager.uasset
- Content\Shelter12\Maps\L_GameplayPrototype.umap
- Content\Shelter12\Maps\L_MechanicsTest.umap

## Kapsam ve testler

- Content/Shelter12 klasörleri açıldı. Enhanced Input, PythonScriptPlugin ve EditorScriptingUtilities etkin. Şablondaki hareket, bakış ve zıplama grafikleri miras alındı. Tuşların tümü tek tek sınanmadı.
- BlueprintEditorLibrary ile 11 Blueprint derleme çağrısı ve kayıt yapıldı. Saved/Logs/TsunamiEscape_Shelter12.log içinde ShelterSaved ve ShelterSetupDone kayıtları var. Komut satırındaki CompileAllBlueprints doğrulanamadı.
- İlk şablon PIE testi BP_FirstPersonGameMode kullandı. Proje ayarları güncellendi. Yeniden açılışta Saved/Logs/Shelter12.log içindeki S12REF satırları GameMode üzerinde karakter, kontrolcü ve GameState bağlantılarını doğruladı. GameInstance ayarı yapılandırıldı.
- L_MechanicsTest merdiven, basamak ve alçak geçit içeriyor. L_GameplayPrototype 340 cm aralıklı 13 döşeme, sahanlıklar, merdivenler ve 5. katta PlayerStart içeriyor. Koruyucu duvarlar ve odalar yok. Bunlar geçici geometrilerdir.
- İki haritada BP_ShelterGameMode_C ile PIE başlangıcı ve Server logged in kaydı görüldü. Bu kısa testlerde Blueprint runtime hatası gözlenmedi. Rota, hareket, yük ve performans testi yapılmadı.
- Turnkey Windows cihaz adını tanımadı. Başlangıçta iki LogAutomationTest Condition failed kaydı var. Nedeni doğrulanmadı. Paketleme denenmedi.

## Açık işler

Altı yönetici haritalarda yer alıyor ancak işlevleri yazılmadı. E_GameState ve durum geçişleri, gelişmiş hareket ve ek tuşlar, etkileşim, hayatta kalma, envanter, kapılar, sayaç, su, kat takibi, asansör, deprem, çevre olayları, NPC ve hayvan yapay zekâsı, görev verisi, iki final ve widget'lar eksik. İki kaçış rotası oynanabilir değil. Bütünleşik test yapılmadı.

## L_IlkMekanikler — 13.12.2026 PIE
Daylight spawn and HUD verified. Forward movement 260, sprint 520, stamina drain, jump over obstacle, crouch tunnel and stair ascent verified. Automated movement included repositioning to the stair lane. Separate interaction checks used repositioning and IA_Use. UsedTV true, FirstAid 1, HasShelterKey true, door leaves 90 degrees. Repositioning inside safe zone triggered Outcome 1 and completion HUD. RestartRun initially opened prototype. After Blueprint correction PIE reloaded L_IlkMekanikler at spawn. No continuous full run or A-E certification from this lab.

## L_IlkMekanikler — 13.12.2026 giriş düzeltmesi
IMC_Default içinde 17 geçersiz eşleme düzeltildi. Önceki doğrudan eylem testleri klavye bağlantılarını doğrulamıyordu. BP_PlayerCharacter eğilme kamera düzeltmesi ve BP_LabHUD derlendi.
PIE masaüstü tuş testi Ctrl+W, Tab, Space. Unreal tuş simülasyonunda Ctrl+W tünel geçişi ve C basma/bırakma kamera Z 167.52 → 111.52 → 167.52 cm. Shift+W hız 260 → 520 → 260. İstasyonlara ayrı konumlandırma sonrası E ile TV, paket, anahtar ve kapı. H ile test canı 50 → 90 ve paket 1 → 0. W ile kapıdan geçiş ve Outcome 1. Diğer haritalar ve tüm yardımcı tuşlar tekrar sınanmadı.







