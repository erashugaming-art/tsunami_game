# Son Vapur • 16 Aralık 2026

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
# KIYI 12 — Ölçüm notları

14 Aralık 2026 · UE 5.8 · GeForce RTX 4060 Laptop GPU · 8.188 MiB ayrılmış grafik belleği

## Ana harita

L_SonSinyal üzerinde ana menüden Enter ile başlama, açılış, daireden çıkma ve batı merdivenine kadar yürüyüş sırasında Unreal CSV Profiler ile yaklaşık 35 saniye kaydedildi. Editör 1.586 × 866 pencere içindeydi. Oyun görünümü araç çubukları ve paneller nedeniyle daha küçüktü. Bu koşuda Shipping süreci henüz açılmamıştı.

| Ölçüm | Sonuç |
|---|---:|
| Geçerli kare | 1.806 |
| Ortalama FPS, kare sayısı / toplam süre | 51,55 |
| Ortalama kare süresi | 19,397 ms |
| Medyan | 18,23 ms |
| Yüzde 95 sınırı | 25,07 ms |
| Yüzde 99 sınırı | 35,18 ms |
| En uzun kare | 154,08 ms |
| 33,33 ms üstü | 29 kare |
| Oyun iş parçacığı ortalaması | 19,080 ms |
| GPU süresi ortalaması | 4,611 ms |
| Fizik çalışanları ortalaması | 0,870 ms |

[Örnekler](QA/frames.csv) · [Unreal CSV](Saved/Profiling/CSV/Profile%2820261214_214836%29.csv)

Aynı bölümde UnrealEditor çalışma kümesi tek örnekte 5.129.949.184 bayt, yaklaşık 4,78 GiB. nvidia-smi tüm cihaz için 1.834 MiB kullanım gösterdi. Bu değer oyuna ayrılan VRAM'i izole etmez. Bunlar tepe değer değildir. İlk Shipping kopyası editörle birlikte açıldığında ses tamponu boşaldı ve ciddi yavaşlama gözlendi. Ayrı bir Shipping FPS ölçümü bulunmuyor.

## Sonuç

60 FPS hedefi bu örneklemde sağlanmadı. Oyun iş parçacığı süreleri incelenmeli. HUD üzerinde her çizimde yapılan sınıf aramaları ve davranış güncellemeleri izleme adayları. Geometri 10.720 örneği toplu bileşenlerde tutuyor. Kıyı ayrıntılarında uzaklığa bağlı görünürlük uygulandı. Ölçümden sonra statik kök, ikonlar ve hayvan modelleri değişti. Sürüm kıyaslaması için aynı rotayı yeniden ölçmek gerekir. Ayar menüsündeki F5–F8 seçeneklerinin her biri için ayrı performans profili çıkarılmadı.
