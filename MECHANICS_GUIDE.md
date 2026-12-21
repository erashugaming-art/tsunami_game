# Mekanik kullanım rehberi
Shelter12.uproject ile L_Moda0417 açılır. World Settings ve PIE sınıflarını birlikte kontrol et. Aktif zincir BP_ModaMode → BP_ShelterPlayerController → BP_PlayerCharacter. HUD BP_Horizon, durum BP_ShelterGameState.

## Var olan yapı
Content/Shelter12/Blueprints içinde temel sistemler, Content/TsunamiEscape altında harita ve sahneye özel sistemler bulunuyor. Envanterde paket yolundan arama yap. Mevcut yapıyı koru. Yeni klasör veya taşıma gerekmedi.

## Sonraki aşamaların tasarım ilkesi
Yeni bileşenlerde model, animasyon ve ses için düzenlenebilir varlık referansları, hız için cm/sn, süre için saniye, hasar ve etkileşim mesafesi için ayrı alanlar kullan. Bunlar bu aşamada eklenmiş alanlar değildir. Oyuncu etkileşimlerini Interaction, envanteri Inventory ve BPI_Inventory, yaşamsal değerleri Survival üzerinden takip et. Input eşlemelerini Content/Input altında kontrol et.

## Regresyon
5. kat doğuşu, yürüme, kamera, E ile toplama ve Output Log kontrolünü tekrarla. Hedef akış 360 saniye içinde 02 A'dan iki anahtar, ardından 0. kat izolasyonu veya 12. kat tahliyesi. İki rotayı ayrı oturumlarda kanıtla. Fare ve görsel varlıkları koru.

## Dikey merdiven ve kabin tahliyesi

Content/Gameplay/Climbing altındaki BP_Ladder örneğinin StaticMeshComponent alanına merdiven modeli atanabilir. Varsayılan görünür model yoktur. Normal basamaklar değişmedi. Oyuncu için düz ve engelsiz bir tırmanma hattı bırak. Mesh pivotu alt girişte olmalı. Ofsetler dünya eksenlerinde santimetredir. BPC_LadderClimbing bileşeninde BottomEntry alt ayak konumunu, TopExit üstten çıkış ofsetini belirler. EmergencyLift kapalıyken LadderHeight 305, Reach 125, RungSpacing 30, SpeedCm 95 ve CostPerSecond 6 varsayılandır. Karakter merkezi için 98 cm eklenir. Bu sürüm Shelter12 karakterini ve L_Moda0417 yöneticilerini kullanır.

E tutunma, W yükselme, S alçalma, tuşları bırakma bekleme, Space ayrılma. Arızalı kabinde E ile kapağı açıp W ile yüksel. Kuyu uyarısında E’ye tekrar bas ve W ile devam et. Lift_Ladder örneği kabini takip etmek için kabin konumundan hesap yapar. Kat yüksekliği FloorPitch, kapı çıkışı +Y yönünde 231 cm. Üst çıkış güvenli konuma K2_TeleportTo kullanır. Sürekli bir çıkış adımı değildir. En üstte yeterli boşluk olmayan katlarda giriş kısıtlıdır.

IK_LadderSource ve IK_LadderPlayer, RTG_Ladder ile bağlıdır. Clips altındaki karaktere uyarlanmış Animation Sequence referansları Clip_ alanlarından değiştirilebilir. ABP_Unarmed içindeki DefaultSlot dinamik montajları oynatır. El ve ayak IK ofsetleri ayrılmıştır, çalışma anında basamak temasına uygulanmaz. Basamak aralığı hareket kliplerinin oynatma hızını değiştirir.
