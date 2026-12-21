# SHELTER 12 — Son Vapur • 16 Aralık 2026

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


Güncel oyun L_Moda0417 ile başlar. [Teslim ve doğrulama raporu](SON_VAPUR_REPORT.md) · [Test grafiği](QA/SonVapur/index.html) · [Kontroller](CONTROLS.md)

---

## Önceki sürümlerin arşiv kayıtları

<!-- Previous sections before Moda -->
# KIYI 12 — Son Sinyal
### SHORE 12 — Last Signal

**14 Aralık 2026 · Windows x64 · UE 5.8 · Dahili oynanabilir sürüm**

[Windows oyunu](Releases/SonSinyal/Windows/Shelter12.exe) · [Proje](Shelter12.uproject) · [Ana harita](Content/Shelter12/Levels/L_SonSinyal.umap) · [Kontroller](CONTROLS.md) · [Teknik doğrulama](MECHANICS_REPORT.md) · [Performans](PERFORMANCE.md) · [Kaynaklar](SOURCES_AND_LICENSES.md)

## Oynanış

Ada beşinci kattaki 05 A dairesinde başlıyor. Televizyon, ekrandaki anne mesajı ve görevlinin bıraktığı anahtarlar iki kaçışa yönlendiriyor. Erken inen oyuncu sığınağı mühürleyebiliyor. Zaman harcayan oyuncunun dönüşte suya ve asansör arızasına karşı merdivenleri kullanması gerekebiliyor. İlk yardımın bir komşuya ayrılması oyuncunun çanta miktarını ve sonuç ekranındaki yardım sayısını etkiliyor. Sonuç için çıkış kapısının ardındaki paneli kullanmak gerekiyor.

İki son aynı haritada oynandı. Karakter 05 A'dan çıktı, asansörde 2'yi seçti ve 02 A'da iki anahtarı aldı. Bir koşu 0'a asansörle, diğer koşu 12'ye merdivenle devam etti. İlk sonuç örnekleri sığınakta 501, terasta 431 saniye ve her ikisinde 100 can gösterdi. Bunlar güzergâhı bilen otomasyonun süreleri. İlk kez oynayanlar için süre dengesi ayrıca değerlendirilmelidir.

## İçerik ve yapı

- [Mimari plan](ARCHITECTURE.md) uyarınca batıda dönüşlü merdiven, asansör, ortak galeri, 11 konut katında ikişer daire, 0'da sığınak ve 12'de tahliye alanı inşa edildi. Daireler aynalama, giriş, yatak ve malzeme varyasyonları kullanıyor. Eski haritalar korunuyor.
- Dekor ve taşıyıcı geometri hiyerarşik örnekleme ile gruplandı. Yuvarlatılmış parçalar, donatılar, mutfak, banyo, balkon, araçlar, iskele, sahil silueti ve çok parçalı helikopter var. 19 Residence materyali, prosedürel doku ve normal haritaları, Lumen, atmosfer ve yerel ışıklar kullanıldı.
- Oynanış BP_ShoreMode, BP_ShoreDirector, BP_ShoreMission, BP_ShoreHUD, BP_ShoreExit, BP_ShorePanel, BP_ShoreHazard ve mevcut oyuncu, afet, asansör, NPC ve envanter Blueprint'leri üzerinden çalışıyor. LabEditor modülleri yalnızca editör hedefi için. Python hazırlık ve test amaçlı. [Grafik taraması](QA/blueprint_phase_review.json) 129 varlığı kapsıyor. Grafik derlemesi tüm davranışların doğrulandığını göstermez.
- 7 insan aktörü projedeki Manny ve Quinn ile ABP_Unarmed kullanıyor. BP_Rat ve BP_Cockroach için iki ayrı prosedürel model üretildi. Çevreye tepki ve merdivenden kaçış mevcut.
- [Sequencer](Content/Shelter12/Cinematics) içinde LS_Uyanis, LS_Siginak ve LS_Tahliye kamera sahnelerini, LS_Dalga, LS_Asansor ve LS_Artci kısa çevre hareketlerini içeriyor. Son üçü bağımsız oyunculuk veya tam afet sahneleri içermiyor.
- S12 ses setinde 11 sentez var. BP_CoastalAudio bunlardan 10'unu telefon, darbe, telsiz, güç, rotor, nabız, kıyı, gerilim, adım ve su altı durumları için çağırıyor. KiyiAir, KiyiSignal ve KiyiEnd ek katmanlar. Kayıtlı insan sesi yok.
- 8 normal yuva, 3 korumalı görev alanı, beş resimli ikon, seçme, sürükleme ve bağlam menüsü var. Ana menü, görüntü ve ses seçenekleri, kısa yardım, jenerik ve sonuç ekranları bulunuyor.

## Yayına kalan işler

Görsel dil hâlâ stilize. Tekrarlanan apartman modülleri, sade dış çevre, manken karakterler, hayvan animasyonları, ışık ve malzeme ayrıntıları nihai sanat kalitesine ulaşmadı. Bütün modellerde özel UV, LOD veya Nanite denetimi yapılmadı. Su yüzeyinde dalga ve köpük var. Oda bazında akışkan simülasyonu, kapsamlı sıçrama, yüzey ıslanması ve tam yıkım sinematiği yok. Ekip yardımıyla helikoptere binme animasyonu, özgün yüzler, yaş çeşitliliği ve seslendirme tamamlanmadı.

İngilizce kapsamı kısmi. Telefon bildirimi bir telefon uygulaması değil. Kayıt/devam, özel yükleme ekranı, tam ses miksajı, her çözünürlükte yerleşim ve yayın öncesi lisans incelemesi eksik. Fareler birbirine yaklaşırken artık birbirini durdurmuyor, çok yakın konumlarda örtüşme görülebilir. Bu sürümün mağazada dağıtıma hazır olduğu doğrulanmadı.

