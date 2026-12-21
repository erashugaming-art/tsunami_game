# Son Vapur • 16 Aralık 2026

[Yeni iç mekân modellerinin kaynakları](MODA_SOURCES.md). AK_Ferry, AK_Lift, AK_Rain ve AK_Return proje için sentezlendi. Önceki sürümden taşınan Epic karakterleri, motor bileşenleri ve temel modellerin kaynakları aşağıda yer alıyor.

---

## Önceki sürümlerin arşiv kayıtları

<!-- Previous sections before Moda -->
# Kaynak ve lisans envanteri

| İçerik | Kaynak ve durum |
|---|---|
| Unreal Engine 5.8, temel şekiller, motor materyalleri, varsayılan font ve çalıştırma dosyaları | Epic Games kurulumundan. Dağıtım için projeye uygulanacak Unreal Engine lisans koşulları ve motorun üçüncü taraf bildirimleri dikkate alınmalı. |
| SKM_Manny_Simple, SKM_Quinn_Simple ve ABP_Unarmed | Projedeki Characters/Mannequins dizini. Epic şablon varlıkları. Özgün insan modellemesi yapılmadı. |
| Kontroller ve karakter altyapısı | Mevcut FirstPerson, Input ve Shelter12 içeriğinden geliştirildi. Önceden mevcut tüm varlıkların lisans zinciri ayrıca doğrulanmadı. |
| Bina, ev donanımı, çevre, helikopter, SM_Soft, SM_Tide, SM_Norvegicus, SM_Blatta | Projede oluşturulan geometri, Geometry Script ve motor primitiflerinden düzenlenmiş parçalar. |
| SM_Key, SM_Kit ve SM_Lamp | Proje içinde üretilen Kiyi modelleri. |
| Residence materyalleri, desenler ve beş envanter ikonu | Prosedürel proje içeriği. İkon üretimi Saved/Integration/slot_art.py. |
| KiyiAir, KiyiSignal, KiyiEnd, S12 sesleri | Bu çalışma sırasında oluşturulan sentezler. S12 sesleri için kaynak Saved/Integration/score.py. Kayıtlı oyuncu sesi yok. |
| Windows paketindeki üçüncü taraf bileşenleri | [Paketle gelen bildirim](Releases/SonSinyal/Windows/NOTICES.txt) ve kurulu motorun dağıtım belgeleri. |

Bu geliştirme turunda harici model, müzik veya ses paketi indirilmedi. Kullanıcının Blender klasörü içe aktarılmadı. Ücretli işlem yapılmadı. Bu envanter ticari yayın öncesi hak incelemesinin tamamlandığı anlamına gelmez.


## Siyah fare

Kullanıcının sağladığı blackrat_free_fbx klasöründeki blackrat.fbx ve yedi PNG kullanıldı. Dönüşümler arasında deformasyon iskeletinin dışa aktarımı, kliplerin hazırlanması, üç ek hareket, Unreal gövde, göz ve kürk materyalleri yer alıyor. Sesler proje için sentezlendi. Kaynak klasöründe lisans belgesi bulunmadı. Ticari kullanım ve dağıtım izni doğrulanmadı. Bu paket yerel test içindir.
