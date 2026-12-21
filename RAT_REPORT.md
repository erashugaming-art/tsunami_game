# Son Vapur · Apartmandaki fareler

16 Aralık 2026 · UE 5.8 · L_Moda0417

[Windows sürümünü aç](Releases/SonVapur/Windows/Shelter12.exe) · [Oyun içi fotoğraflar ve zaman çizelgesi](QA/Rat/index.html) · [Oyuncu rehberi](Releases/SonVapur/Windows/OYNA.md)

![Suyun üzerinde ilerleyen giriş faresi](QA/Rat/Yuzme.png)

## Nerede gözlenir

Oyuna başlayıp 05 A dairesinden koridora çık. İlk bakılacak yer, ahşap bankın altı. Yakından yaklaşınca fare duvar boyunca uzaklaşır. Girişte ve depoda iki ayrı kaçış rotası merdivenlere bağlanır. Su döşemeye ulaşmadan önce koşmaya başladıkları için hareketleri oyuncuyu yaklaşan tehlikeye karşı uyarır. Oyuncuya saldırı veya hasar vermezler.

| Aktör | İlk kat | Hareket alanı |
|---|---:|---|
| Rat_Porter | 0 | Giriş bankı, duvar ve sahanlık |
| Rat_Store | 0 | Tesisat deposu, açık raflar ve servis yolu |
| Rat_Pipes | 2 | Borulara yakın koridor |
| Rat_Service | 5 | Ahşap bank ve duvar kenarı |
| Rat_Stairs | 8 | Merdiven ve servis boşluğu |

## Yapılan değişiklikler

- Mevcut projenin [Rat klasörüne](Content/TsunamiEscape/Characters/Animals/Rat/) kullanıcıdan gelen blackrat.fbx ile yedi PNG işlendi. Kaynak klasörüne yazılmadı. Yeni bir proje veya harita üretilmedi. L_Moda0417 üzerinde önceki üretici kaldırıldı. Haritada beş sabit başlangıç aktörü var. Eski haritaların ortak varlıkları korundu.
- Kaynakta gövde, göz yüzeyleri ve kürk, 359 kemikli rig, 12 hareket ve durağan poz bulundu. Deformasyon için gereken kemikler ve üst zincirler dışa aktarıldı. Ölçek kontrolünde Unreal sınır kutusu kuyruk dahil 43,58 × 10,62 × 10,33 cm ölçüldü. Dinamik pozlarda değerler değişebilir.
- [BP_Rat](Content/TsunamiEscape/Characters/Animals/Rat/BP_Rat.uasset) bir Character Blueprint. 594 düğümlü olay grafiğinde algı, rota seçimi, su geçişi, animasyon, ses ve hareket bölümleri bulunuyor. [ABP_Rat](Content/TsunamiEscape/Characters/Animals/Rat/ABP_Rat.uasset) 23 animasyon grafiği düğümüyle 8 klibi harmanlıyor. Projede toplam 15 animasyon kaydedildi. Koklama, ürkme ve yüzme için kaynak hareketlerden türetilen Scent, Alarm ve Paddle klipleri eklendi. Oyun sırasında editör betikleri gerekmiyor.
- Doku bağlantıları gövde, göz ve iki taraflı maskeli kürk için ayrı kuruldu. Renk ve normal dışında beş harita 1024 piksel üst sınırla kullanılıyor. Kuyruk, pati ve kulak maskeleri, kürk saydamlığı, parlaklık ve pürüzlülük ayrı işleniyor. Temas gölgesi suya girince kapanıyor. Yüzme izi güncel su yüksekliğini izliyor.
- Yeni banklar, pompa rafları, rulo ve kutular, dolap altı boşlukları, vanalar ve 13 kata yayılan tesisat elemanları eklendi. Harita sayımı 679 aktör ve 13.359 HISM örneği verdi. Tekrarlanan parçalar gruplandı.
- Yürüme, kaçış ve yüzme hızları sırasıyla 38, 137 ve 83 cm/sn. Algı eşiği 158 cm, sakinleşme eşiği 220 cm. Kat başına 305 cm. Kara hareketinde yarıçapı 7,4 cm, yarı yüksekliği 9 cm olan kapsül, yer çekimi ve azami 18,7 cm basamak kullanılıyor. Statik yüzeylerle çarpışma var. Oyuncuyu ve diğer piyonları engellememesi için Pawn çarpışması kapalı. Birbirlerini fiziksel olarak itmezler.
- Rotalar haritaya özel geçiş noktalarıyla düzenlendi. Su yüksekliği BP_TsunamiManager üzerinden, deprem durumu BP_EarthquakeManager üzerinden okunuyor. Suya girince CharacterMovement bileşeninin MOVE_Flying modu, çarpışma açık halde su yüzeyine dikey düzeltme için kullanılıyor. Sudan çıkınca yer çekimi geri geliyor. Her fare için ayrı yaklaşma eşiği ve merdiven şeridi var. Dinamik engeller etrafında serbest NavMesh yol planlaması yok. Harita değişirse PathX, PathY, FloorBase, Lane ve SignalLead değerleri tekrar kontrol edilmeli.
- Mesafeye göre karar bekleme süresi 0,108 saniyeden 0,44 saniyeye, animasyon durumu güncelleme aralığı 0,083 saniyeden 0,38 saniyeye çıkarılıyor. Bunlar zamanlayıcıların alt sınırları. Yüzmede seviye daha sık okunuyor. Görünmeyen iskeletlerde poz güncellemesi sınırlandı. Hafif adım ve kısa sesler için dört sentezlenmiş ses, mesafe, bekleme süresi ve perde çeşitliliğiyle tetikleniyor.

## Gerçek oyun testleri

PIE test sürücüsü, haritadaki aktörleri ve karakter hareketini kaydetti. Yakın çekimler için test kamerası zemine indirildi. Bu kamera Shipping sürümünde oyuncu görüşünü değiştirmiyor. Testlerde sonuç, erişim veya eşya sayısı doğrudan yazılmadı.

| Deneme | Gözlem |
|---|---|
| [Oyuncuya yaklaşma](QA/Rat/rat_wake.csv) | Test karakteri bankın yanına yerleştirildi. 5. kattaki fare 136 cm mesafede alarma geçti. Yaklaşık 1,1 sn sonra 205 cm uzaktaydı. Kaçış hızı 137 cm/sn oldu. |
| [Normal süreli dalga](QA/Rat/rat_moda.csv) | Su yükselmesi değiştirilmedi. İlk sürüm düzeltmelerinden sonra giriş ve depo fareleri 140,8 ve 147,6 sn civarında birinci katta ayrı noktalara sığındı. Bu koşuda oyuncu konumu ayrıca değiştirildi. |
| [Su ve merdiven testi](QA/Rat/rat_accept.csv) | Dalga test için öne alındı. Girişteki fare yaklaşık 12,34 sn’de yüzmeye başladı. 61,63 sn’de merdivende tekrar yürüyordu. İki alt kat faresinin yüzme sırasındaki kapsül merkezi suyun medyan 7 cm üstünde kaldı. Depo faresinde ilk geçişte bir örnek suyun 3 cm altında ölçüldü. Kapsül merkezi burun konumunu ölçmez. |
| [Saklanma ve deprem](QA/Rat/rat_accept.csv) | 81,61 ve 82,88 sn’de iki fare ikinci katta dolap altına ayrı ayrı ulaştı. 86. saniyede oyuncu test amacıyla 7. kata taşındı. 86,41 sn’de deprem algılandı. İkisi de o sırada kuru olan ikinci katı terk edip üçüncü katta tekrar saklandı. 105,52 sn’de yeni bir olay görüldü. |
| [Komşu rotası](QA/Rat/rat_roof.csv) | 05 A → ilk yardım → 9. kattaki yaralı → teras kapısı → telsiz. 1 set tüketildi. Tahliye sonucu 2, can 100, kalan süre 486 sn, kurtulan 5. [Sonuç ekranı](QA/Rat/Tahliye.png) |
| [Anahtar rotası](QA/Rat/rat_key.csv) | 05 A → 02 A’daki anahtar → merdiven → teras kapısı → telsiz. Tahliye sonucu 2, can 100, kalan süre 421 sn, kurtulan 4. Giriş faresi üç, depo faresi iki kat çıktı. [Sonuç ekranı](QA/Rat/Anahtar.png) |

İki tam tahliyede karakter hareket vektörleri, bakış ve E girdisiyle kontrol edildi. Kat değiştirmek için ışınlama yapılmadı. Normal oyun rotalarında su ve deprem zamanlamaları değiştirilmedi. Komşu testi son şerit ve su izi ayarından önce alındı. Anahtar testi su izi düzeltmesinden sonra yapıldı. İki tam tahliye ve paketli envanter testi son sahanlık düzenlemesinden önce alındı. Sahanlık değişikliğinden sonra dalga ve deprem deneyi ayrıca tekrarlandı.

## Sahanlık düzeltmesinin tekrarı

Önceki kayıtta sahanlıkta iki farenin kapsül merkezleri en yakın örnekte 2,45 cm’ye kadar yaklaşıyordu. Sahanlığın iki ucunda da ayrı dönüş hedefleri verdim. Son testte 1343 eşzamanlı ölçümde sahanlıktaki en küçük mesafe 63,6 cm, kat çıkışındaki en küçük mesafe 65,2 cm oldu. Giriş faresi 3, depo faresi 3 kat çıktı. Ölçümler iki farenin merkezlerine aittir. Kuyruk temasını göstermez. [Ölçümler](QA/Rat/rat_lanes.csv)

## Performans ve Windows paketi

GeForce RTX 4060 Laptop GPU · D3D12 · PIE 1076 × 550 · Ses kapalı. UE CSV Profiler ile kaydedildi. Ortalama FPS, 1000’in ortalama kare süresine bölümüdür. CPU sütunu oyun iş parçacığını gösterir.

| Koşu | Süre | Kare | FPS | CPU | GPU | p95 | En uzun | 33,34 ms üstü |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| [Komşu](QA/Rat/frames.csv) | 129,02 sn | 7.708 | 59,74 | 9,116 ms | 4,781 ms | 16,67 ms | 113,43 ms | 7 |
| [Anahtar](QA/Rat/frames_key.csv) | 189,02 sn | 11316 | 59,87 | 9,026 ms | 4,89 ms | 16,67 ms | 103,47 ms | 6 |

Editörde dalga testi sırasında işlem çalışma kümesi 8,05 GiB, o ana kadarki tepe 8,33 GiB ölçüldü. Ekran kartında sistem genelinde 8.188 MiB belleğin 1.969 MiB’ı doluydu. Bu rakam editöre veya farelere özel VRAM ölçümü değildir.

Windows paketini 1920 × 1080 ekranda çalıştırdım. Ana menüyü, Enter ile başlangıcı, ara sahneyi, beşinci kat görevini, TAB ile açılan sekiz normal ve üç korumalı alanı, ESC ile oyuna dönüşü gözledim. Geri sayım 09.50’den 09.20’ye ilerledi. Çanta açıkken Shelter12-Win64-Shipping işlem çalışma kümesi 1,54 GiB, o ana kadarki tepe 1,67 GiB, ayrılmış özel bellek 3,78 GiB idi. Sistem genelinde 2.488 MiB GPU belleği kullanılıyordu. Paketli oyunda tüm tahliye rotaları ve fareler ayrıca izlenmedi. Bu doğrulamalar PIE oturumlarında yapıldı.

[Son paketleme günlüğü](Saved/Logs/RatLanesShipping.log) · [SHA-256 listesi](QA/SonVapur/windows.sha256) · [PIE olayları](QA/Rat/events.log)

Win64 Shipping paketlemesi 48,45 saniyede kod 0 ile tamamlandı. İlk çalıştırmada eksik kimlik uyarısı veren altı Blueprint yorum kutusu yeniden yüklenip kaydedildi. Son derlemede 0 hata ve 2 ana makine adı çözümleme uyarısı kaldı. Oyuncu rehberi ve kaynak notları dahil teslimde 28 dosya var.

## Sınırlar

- Testler örneklenmiş hareket, konum, animasyon durumu ve oyun görüntülerini kapsıyor. Her karede pati ve kuyruk temasını garanti eden dört ayak IK kurulmadı. Dar dönüşlerde ve basamaklarda küçük kaymalar olabilir. İlk aktarımda MikkTSpace sıfır uzunluklu normal mesajı verdi. Çok yakından bakıldığında ince kürk kenarlarında pütürlenme görülebiliyor.
- Su izi yüzey efektidir. Ayrı bir akışkan simülasyonu yok. Dört ses dosyası ve tetikleme düğümleri oluşturuldu. Seslerin oyundaki dengesi dinlenerek doğrulanmadı. PIE ölçümleri sabit 60 FPS ya da bütün donanımlarda eşdeğer sonuç vaat etmez.
- Bu tur fareler, ilgili çevre düzeni ve iki kaçış yolunu kapsıyor. Bütün odalar, NPC çeşitleri, dil seçenekleri, envanter birleşimleri, asansör arızaları ve uzun süreli kararlılık bu sürümde baştan sona yeniden doğrulanmadı. Ticari haklar için [kaynak listesi](MODA_SOURCES.md) kontrol edilmeli. Steam’e yükleme yapılmadı.

