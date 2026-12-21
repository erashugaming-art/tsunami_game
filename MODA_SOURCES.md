# İç mekân modelleri ve kaynak bildirimleri

15 Aralık 2026 • Yerel `Downloads/blend` klasöründen 25 model grubu. Kaynak dosyalarda değişiklik yapılmadı. İçe aktarılan varlıklarla haritada yerleştirilip Windows paketine giren varlıklar farklı olabilir.

| Kaynak klasörü veya dosyası | Üretilen statik modeller | Lisans bilgisi |
|---|---|---|
| apartment_interior_kit_free_sample_cc0 | SM_Nightstand, SM_Lamp, SM_FloorLamp, SM_Chair, SM_Table, SM_SideTable, SM_Books, SM_Mug, SM_Kettle, SM_Basket, SM_Vase, SM_Cactus, SM_Plant, SM_Pillow | Vuena, Free Sample CC0 1.0. Örnek paketteki ahşap dokuların kaynağı Poly Haven, Jenelle van Heerden. |
| wall_radiator_heather | SM_Radiator | Marcos Silva, CC BY 4.0. Aşağıdaki atıf paylaşımda korunmalı. |
| bedroom_1.blend | SM_Bed, SM_Curtain | Kullanıcı tarafından sağlandı. Yerel lisans belgesi görülmedi. |
| modern_closet_wardrobe_dresser_cabinet | SM_Wardrobe | Kullanıcı tarafından sağlandı. Yerel lisans belgesi görülmedi. |
| vintage-sofa-185mb | SM_Sofa | Kullanıcı tarafından sağlandı. Yerel lisans belgesi görülmedi. |
| toilet, sink | SM_Toilet, SM_Sink | Kullanıcı tarafından sağlandı. Yerel lisans belgesi görülmedi. |
| outlets | SM_Outlet, SM_Switch | Kullanıcı tarafından sağlandı. Yerel lisans belgesi görülmedi. |
| fire-hose-cabinet, post-apocalyptic-fire-extinguisher | SM_FireCabinet, SM_Extinguisher | Kullanıcı tarafından sağlandı. Yerel lisans belgesi görülmedi. |

This work is based on "Wall Radiator Heather" (https://sketchfab.com/3d-models/wall-radiator-heather-87acdad7d761456587a54c427aacbe19) by Marcos Silva (https://sketchfab.com/marcosramone25) licensed under CC-BY-4.0 (http://creativecommons.org/licenses/by/4.0/).

Changes to the radiator include mesh simplification, orientation, scaling and adaptation of materials for Unreal Engine.

## İşleme

Blender 5.3 arka planda fabrika ayarlarıyla ve otomatik betik çalıştırma kapalı olarak kullanıldı. Gereken bileşenler ayrıldı, aynı modelde birleştirildi, gereksiz köşeler azaltıldı ve eksik UV'ler yüz normaline göre izdüşümle üretildi. Blender'ın FBX dışa aktarımında koordinat dönüşümünü otomatik algılamak için yerel eksenlerde ofset uygulandı. Yerleştirme fonksiyonu ofseti telafi ediyor ve modelin taban merkezini hedef koordinata getiriyor. Doğrudan statik modeli elle taşıyan tasarımcı bu ofseti hesaba katmalı.

Çoklu yerleşimlerde HISM ve yakındaki küçük nesneler için uzaklık sınırı kullanıldı. Görsel modeller çarpışma üretmiyor. Geçiş için kritik mobilyaların çarpışmaları harita geometrisinde ayrıca tanımlanmalı. Kaynakta bulunan tüm görseller, animasyonlar ve doku setleri projeye taşınmadı.

Yayından önce lisansı belirsiz modellerin ve bunlara bağlı dokuların ticari kullanım ve dağıtım hakları doğrulanmalı.


## Siyah fare

Kullanıcının sağladığı blackrat_free_fbx klasöründeki blackrat.fbx ve yedi PNG kullanıldı. Dönüşümler arasında deformasyon iskeletinin dışa aktarımı, kliplerin hazırlanması, üç ek hareket, Unreal gövde, göz ve kürk materyalleri yer alıyor. Sesler proje için sentezlendi. Kaynak klasöründe lisans belgesi bulunmadı. Ticari kullanım ve dağıtım izni doğrulanmadı. Bu paket yerel test içindir.
