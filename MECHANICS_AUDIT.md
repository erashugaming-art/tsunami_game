# Sığınak 12 · Aşama 1 teknik denetimi
16 Aralık 2026 · UE 5.8 · L_Moda0417

## Öncelikli bulgular
1. BP_DestructionManager içinde Set IsJammed hedefi GetActorOfClass dönüşüne doğrudan bağlı. Dönüş tipi BP_FireDoor. Haritada bu sınıf yok, 13 BP_StairScreen var. İki PIE başlangıcında Accessed None oluştu. Sonraki düzeltmede doğru kapı referansı ve geçerlilik denetimi gerekiyor.
2. BP_ShelterGameState 600 saniye başlatıyor. 360 saniyeye geçerken deprem ve su eşiklerini birlikte gözden geçir. Mevcut görev ilk yardım ve 9. katı gösteriyor. 02 A çift anahtar ile 0. kat izolasyonu için uçtan uca kanıt yok.
3. Registry taramasında BP_WobbleTarget ve LV_JVAD3D_Pro_Glass_A için [iki çözülemeyen paket](QA/Stage1/refs.txt) bulundu. Aktif haritada etkileri doğrulanmadı.
4. Global BP_ShelterGameMode yerine PIE BP_ModaMode çalıştırdı. Lab ve Shore sınıfları da bulunuyor. Benzer adlar tek başına silme gerekçesi değil.

## Sistemler
Doğrulama sadece belirtilen davranışı kapsar. Eksik sınıfı, hedef bağlantının mevcut haritada gösterilemediği durumları da içerir.

| Sistem | Durum | Dayanak ve sınır |
|---|---|---|
| GameMode | Mevcut ve test edilerek çalıştığı doğrulandı | PIE BP_ModaMode, varsayılan pawn ile doğan sınıf aynı |
| GameInstance | Mevcut ve test edilerek çalıştığı doğrulandı | BP_ShelterGameInstance aktif |
| Player Controller | Mevcut ve test edilerek çalıştığı doğrulandı | BP_ShelterPlayerController hareket ve kamera girdilerini işledi |
| Player Character | Mevcut ve test edilerek çalıştığı doğrulandı | BP_PlayerCharacter beşinci katta doğdu |
| Enhanced Input | Mevcut ve test edilerek çalıştığı doğrulandı | W ve E doğrulandı, diğer eylemler ayrı test gerektiriyor |
| Kamera | Mevcut ve test edilerek çalıştığı doğrulandı | Kontrolcü yaw ve pitch değişimi kameraya aktarıldı |
| Oyuncu hareketleri | Mevcut ve test edilerek çalıştığı doğrulandı | W ile yürüdü. Koşma ve eğilme denenmedi |
| Merdiven hareketleri | Mevcut ancak test edilmedi | Basamak çıkışı yeniden denenmedi |
| Etkileşim | Mevcut ve test edilerek çalıştığı doğrulandı | Hedefteki ilk yardım çantası E ile alındı |
| Kapılar | Mevcut ancak hatalı | Yıkım yöneticisinin aradığı BP_FireDoor yok |
| Can | Mevcut ancak test edilmedi | Başlangıç 100, hasar uygulanmadı |
| Dayanıklılık | Mevcut ancak test edilmedi | Survival bileşeni var, tüketim ölçülmedi |
| Oksijen | Mevcut ancak test edilmedi | Su altında tüketim denenmedi |
| Envanter | Mevcut ve test edilerek çalıştığı doğrulandı | FirstAid 0 → 1. Taşıma ve kullanım denenmedi |
| Anahtarlar | Mevcut ancak eksik | ShiftFile ve HasRoofKey var, iki anahtarın birlikte edinimi doğrulanmadı |
| Geri sayım | Mevcut ancak hatalı | 600 → 564, hedef 360 |
| Deprem | Mevcut ancak hatalı | 13 tetikleyici var, başlangıçta yıkım zinciri hata veriyor |
| Tsunami | Mevcut ancak test edilmedi | TsunamiManager ve TsunamiImpact var |
| Su fiziği | Mevcut ancak test edilmedi | Su yüzeyi örneklerde Z −310, yükselme testi yok |
| Yüzme ve dalma | Mevcut ancak test edilmedi | Q ve Z atanmış, suya girilmedi |
| Elektrik | Mevcut ancak test edilmedi | PowerManager ve 11 panel var |
| Asansör | Mevcut ancak test edilmedi | 13 çağrı düğmesi, kabin ve 28 kapı var |
| Tırmanma | Mevcut değil | Bağımsız merdiven tırmanma sistemi tespit edilmedi |
| NPC yapay zekâsı | Mevcut ancak test edilmedi | NPCBase örneği sabit kaldı, kaçış tetiklenmedi |
| Fare yapay zekâsı | Mevcut ve test edilerek çalıştığı doğrulandı | Beş fare var, örneklenen fare konum değiştirdi. Afet davranışı denenmedi |
| Görev | Mevcut ve test edilerek çalıştığı doğrulandı | Çanta toplandıktan sonra 09 Yaralıya yetiş hedefine geçti |
| Diyalog | Mevcut ancak test edilmedi | DT_NPCDialogue mevcut, dallanma denenmedi |
| Sığınak rotası | Mevcut ancak eksik | BP_ShelterDoor sınıfı var, haritada örneği yok. İzolasyon zinciri doğrulanmadı |
| Helikopter rotası | Mevcut ancak test edilmedi | ShoreExit ve Ascent mevcut, bu oturumda finale gidilmedi |
| HUD ve Widget | Mevcut ancak test edilmedi | BP_Horizon aktif, widget işlemleri denenmedi |
| Sinematikler | Mevcut ancak test edilmedi | Açılış atlandı, sekanslar izlenmedi |
| Ses | Mevcut ancak test edilmedi | CoastalAudio mevcut, işitsel test yapılmadı |
| Ölüm ve yeniden başlatma | Mevcut ancak test edilmedi | Enter eşlemesi var, ölüm tetiklenmedi |

## Statik inceleme
[227 kayıt](QA/Stage1/inventory.json), [harita sınıfları](QA/Stage1/actors.json). 156 Blueprint derleme çağrısı tamamlandı. Event Graph ve Construction Script üzerinde 0 hata işaretli düğüm. Fonksiyonların tüm çalışma yolları doğrulanmadı. LevelScriptBlueprint ve LevelScriptActor taraması Moda için sonuç vermedi, bağlantı yokluğu kesinleştirilemedi.
 
Source dizini yok. LabEditor eklentisindeki LabAI, LabRows ve LabEditor C++ modülleri editör, navigasyon, tablo ve grafik araçları içeriyor. BPI_Inventory, ABP_Rat, ABP_Unarmed, ABP_FP_Copy ve iki tablo envanterde. Oyuncuda Survival, Inventory, Interaction, CharacterMovement, FirstPersonCamera ve EnhancedInputComponent bulundu.

IMC_Default 28, IMC_MouseLook 1 varsayılan giriş içeriyor. Aynı tuşa çift atama görülmedi. Enter başlangıç ve yeniden başlatmada durum kontrolü gerektiriyor. [Gerçek eşlemeler](QA/Stage1/events.log) default_key_mappings üzerinden okundu. JSON içindeki eski keys alanı boş. Profil geçersiz kılmaları test edilmedi.

Bağlı Tick başlıkları (31) — UI_Thumbstick, BP_PlayerCharacter, BP_ElevatorCabin, BP_InventoryPreview, BP_Cabinet, BP_Drawer, BP_DroppedTorch, BP_PickupBase, BP_FireDoor, BP_Ascent, BP_Passage, BP_FloodDepth, BP_Weather, BP_Rat, BP_NPCCaretaker, BP_NPCInjured, BP_NPCRescueOfficer, BP_NPCTrapped, BP_LabGameMode, BP_ShoreMode, BP_ModaMode, BP_NPCSurvivor, BP_ApartmentDoor, BP_AutomaticDoor, BP_DoubleDoor, BP_JammedDoor, BP_LightSwitch, BP_LockedDoor, BP_ShelterDoor, BP_TerraceDoor, BP_Window. Kalıtılan çağrıların maliyeti ayrı ölçülmedi. Gereksiz Tick veya sonsuz olay döngüsü kesinleşmedi. BP_DoorFrame, BP_JumpPad ve BP_WobbleTarget yapım grafiklerinde ikiden fazla bağlı düğüm var. Haritada 279 ResidenceBatch bulunuyor. Açılışta eski dekoru yeniden üreten bir zincir doğrulanmadı. Harici kurulum betiklerini otomatik çalıştırma.
