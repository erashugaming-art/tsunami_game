# Başlangıç PIE testi · 16 Aralık 2026
L_Moda0417 · [Ham olaylar](QA/Stage1/events.log) · [Kareler](QA/Stage1/frames.csv)

1. Enter ve Boşluk ile başlangıç geçildi. Oyuncu (485, 1535, 1623) cm, 5. kat. W ile (662, 1472, 1623) konumuna ulaştı.
2. Otomatik hareket girdisiyle masaya yaklaşıldı. Bakış test hedefi için programatik yöneltildi. E ile Moda_ItemBase2 alındı. FirstAid 0 → 1 ve görev değişti.
3. Input.MouseX komutu tanınmadı. Alternatif kontrolcü girdisinde kamera yaw −52,97° → −12,97°, pitch −23,56° → −36,06°. Fiziksel fare doğrulanmadı.
4. 42.03 saniye, 2506 kare, ortalama 59.62 FPS, 16.774 ms. P95 16.6711 ms, P99 17.7813 ms, en uzun 61.6162 ms. 33,34 ms üstü 5 kare. Editör örneği açılışı içeriyor. Tam afet veya Windows paket performansı değildir.
5. İlk oturum sonlandırıldı. Daha sonra açılan ikinci oturumda aynı Set IsJammed hatası yeniden kaydedildi. Turnkey aygıt hatası, iki AutomationTest Condition failed ve HTTP ad çözümleme uyarısı da görüldü. Bunların oynanışa etkisi ayrıştırılmadı. PIE sırasında editör dünyasına erişim denemesi reddedildi, sınıf incelemesi salt okunur nesne taramasıyla sürdürüldü.

## 37 · Dikey merdiven

[PIE ölçümleri](QA/Ladder/PIE.log). Arıza ve kabin başlangıcı test için ayarlandı. 5 ile 6 arasında Z 1677,5 konumundaki kabinden E ve W ile kapak geçildi. 234 cm seviyesinde ikinci tutunma beklendi. Tekrar E ve W sonrası 457,5 cm sonunda 7. kat Z 2233. Hareket modu MOVE_WALKING, giriş kilidi ve montaj kapalı. Gerçek elektrik arızasından başlayan rota denenmedi. Kuyu geçişi görünmez hareket hattıdır.

Geçici 100 cm testinde üstten giriş, S ile alt çıkış, 350 puan/sn hızlandırılmış tüketimde rezerv sıfırlanınca ayrılma doğrulandı. PIE içinde deprem Active ve su yükseklik parametreleri test için değiştirildi. Su Z 2492 → 2560 iken karakter yukarı çıktı, bekledi ve Space ile ayrıldı. Gerçek deprem takvimi veya 360 saniyelik tam rota denenmedi. Sayaç 600 kaldı. Dinamik IK teması ve kamera titremesi doğrulanmadı. BP_DestructionManager Set IsJammed hatası sürüyor.

## 17 Aralık · Altı dakikalık akış
Tek PIE, test konumlarına doğrudan geçiş. 360 saniye, Start ve Impact, 5. kat kapısında 90° → 0° → 90°, 02 A anahtar çifti, kilitli ve açık servis girişi, yüzme ve oksijen 100 → 92 → 100 doğrulandı. Sığınak için 0. katta (900, −150) yakınında E, ardından (900, −550) yakınında E kullanılır. Geçiş kontrolü Blueprint ile yapılır. Yeni görsel kapı eklenmedi. Çatı için mevcut kapı ve telsiz akışı korundu.

İlk testte su yükselmedi. BP_Ascent gecikmesi 54 olarak düzeltildi ve BP_TsunamiManager zaman çarpanı kayan nokta olarak doğrulandı. İki dosya derlendi ve referansları kontrol edildi. Bu düzeltme PIE içinde tekrar denenmedi. Tam rotalar, iki sonuç ekranı, boğulma ve tüm deprem dizisi denenmedi. [Ölçümler](QA/Stage1/SixMinutes.log)
