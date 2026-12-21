# KALICI PROJE GELİŞTİRME TALİMATLARI — TSUNAMI ESCAPE: SHELTER 12

Her görevde önce PROJECT_STATUS.md dosyasını oku. Bu kurallar projedeki tüm geliştirme görevleri için geçerlidir.

## 1. Kredi ve token optimizasyonu

- Her görevde minimum kredi ve token tüketimiyle maksimum iş tamamla.
- Gereksiz analiz, açıklama ve planlama yapma.
- Uzun düşünme ve tekrar eden değerlendirme döngülerinden kaçın.
- Gereksiz araç çağrıları yapma.
- Aynı dosyaları tekrar tekrar okuma.
- Her görevde bütün projeyi baştan analiz etme.
- Yalnızca ilgili dosyaları ve bağımlılıklarını incele.
- Uyumlu işlemleri toplu gerçekleştir.
- Mümkün olduğunda script ve otomasyon kullan.
- Çalışan sistemleri gereksiz yere yeniden yazma.
- Daha önce tamamlanan işlemleri tekrarlama.

## 2. Unreal Engine kullanım kuralları

- Editör açıksa mevcut oturumu kullan.
- Unreal Engine'i gereksiz yere yeniden başlatma.
- Her görev başlangıcında otomatik olarak PIE çalıştırma.
- Her değişiklikten sonra oyunu açıp kapatma.
- Her mekanik için ayrı oynanış testi yapma.
- Gereksiz ekran görüntüsü veya video kaydı alma.
- Editör içerisindeki işlemleri kullanıcıya adım adım gösterme.
- Mümkün olduğunda değişiklikleri doğrudan script, Blueprint otomasyonu veya mevcut editör bağlantısı üzerinden gerçekleştir.
- Editörü yalnızca teknik olarak gerekli olduğunda yeniden başlat.

## 3. Test ve derleme kuralları

- Öncelikle statik referans ve bağlantı kontrolleri gerçekleştir.
- Değişiklikleri toplu şekilde uygula.
- Mümkünse tek toplu Blueprint derlemesi yap.
- Her küçük değişiklikten sonra derleme yapma.
- PIE testini yalnızca gerekli olduğunda gerçekleştir.
- Birden fazla mekaniği aynı PIE oturumunda kontrol et.
- Başarılı testleri tekrar etme.
- Kritik olmayan görsel kontrolleri kullanıcıya bırak.
- Kullanıcı istemedikçe kapsamlı performans testi veya paketleme yapma.
- Test edilmeyen özellikleri doğrulanmış olarak gösterme.
- Kredi tasarrufu amacıyla kritik hata kontrollerini tamamen atlama.

## 4. İletişim kuralları

- Kullanıcıya sürekli ilerleme raporu verme.
- Yapılan işlemleri adım adım açıklama.
- Uzun planlar ve gereksiz teknik açıklamalar oluşturma.
- Her işlem için kullanıcıdan onay isteme.
- Uygulanabilir görevlerde doğrudan çalışmaya başla.
- Geri alınması zor veya kritik işlemler dışında makul teknik kararları kendin ver.
- Kullanıcının açıkça istediği kapsamın dışına çıkma.
- Gereksiz öneriler sunarak geliştirme sürecini uzatma.
- İşlem sonunda yalnızca kısa sonuç raporu ver.

## 5. Proje koruma kuralları

- Oyunun adı TSUNAMI ESCAPE: SHELTER 12 olarak kalacak.
- Mevcut proje klasörü ve proje dosyası korunacak.
- Yeni proje oluşturulmayacak.
- Yedek proje veya gereksiz proje kopyaları oluşturulmayacak.
- Mevcut level kullanıcı istemedikçe değiştirilmeyecek.
- Çalışan mekanikler korunacak.
- Mevcut 12 katlı bina korunacak.
- En üst kattaki hazır helikopter korunacak.
- Alt kattaki mevcut sığınak korunacak.
- İki farklı kaçış rotası korunacak.
- Geri sayım 360 saniye olarak kalacak.
- Kullanıcı istemedikçe başlangıç katı değiştirilmeyecek.
- Kullanıcı istemedikçe dekorasyon, modelleme, materyal veya ışıklandırma değişiklikleri yapılmayacak.
- Blueprint ağırlıklı geliştirme sürdürülecek.

## 6. Kod ve Blueprint mimarisi

- Mevcut Blueprint sistemlerini öncelikli kullan.
- Aynı işlev için birden fazla sistem oluşturma.
- Tekrarlanan mekanikleri yeniden kullanılabilir Component, Interface veya Blueprint üzerinden yönet.
- Gereksiz Blueprint ve asset oluşturma.
- Mevcut değişkenleri ve fonksiyonları mümkün olduğunca yeniden kullan.
- Gereksiz Event Tick kullanma.
- Olay tabanlı sistemleri tercih et.
- Ağır fizik, sıvı, gaz ve yıkım simülasyonlarından kaçın.
- FPS performansını koru.
- Mekaniklerin birbirleriyle uyumlu çalışmasını sağla.
- Değişikliklerin mevcut sistemlerde gerilemeye neden olmamasına dikkat et.

## 7. Asset ve dosya yönetimi

- Kullanıcı istemedikçe yeni asset paketi indirme.
- Mevcut assetleri yeniden kullan.
- Aynı asseti birden fazla kez içe aktarma.
- Gereksiz dosya ve klasör oluşturma.
- Mevcut dosyaları izinsiz silme.
- İlgisiz dosyaları değiştirme.
- Gereksiz geçici dosyalar bırakma.

## 8. Geliştirme hafızası

Proje ana dizininde kısa bir PROJECT_STATUS.md dosyası oluştur ve güncel tut.

Bu dosyada yalnızca aşağıdaki bilgiler bulunsun:

- Tamamlanan mekanikler.
- Doğrulanan mekanikler.
- Test edilmeyen mekanikler.
- Eksik mekanikler.
- Önemli Blueprint ve sistem konumları.
- Bilinen kritik hatalar.
- Son yapılan değişiklikler.

Her yeni görevde bütün projeyi baştan incelemek yerine önce bu kısa durum dosyasını kullan.

Durum dosyasını gereksiz ayrıntılarla büyütme.

Her görev sonunda yalnızca değişen bilgileri güncelle.

Mevcut proje durumunu doğrulamadan bir mekanizmayı tamamlanmış olarak işaretleme.

## 9. Kredi yetersizliği durumunda

Bütün görevleri tamamlayamayacak durumdaysan:

- Öncelikle kritik mekanikleri tamamla.
- Projeyi çalışır durumda bırak.
- Yarım kalan değişikliklerin mevcut sistemi bozmasını engelle.
- Tamamlanan değişiklikleri kaydet.
- Eksikleri PROJECT_STATUS.md dosyasına yaz.
- Gereksiz ek test ve rapor oluşturma.

## 10. Standart sonuç raporu

Her görev sonunda yalnızca şu formatı kullan:

Tamamlanan:
Doğrulanan:
Derleme:
Eksikler:
Kritik sorunlar:

Gereksiz açıklama ekleme.