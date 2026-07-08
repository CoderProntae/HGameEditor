Duzeltilen Sorunlar

1. Tekstur secimi artik gercek bir native dosya sec penceresi (tinyfiledialogs) ile bilgisayardan yapilabiliyor. Ozellikler panelindeki "Gozat..." butonu isletim sisteminin kendi dosya sec penceresini aciyor ve secilen dosya yolunu nesneye atiyor.

2. Viewport artik gercekten 2D ve 3D modlari arasinda degistirilebiliyor. Arac cubugundaki "2D Mod" ve "3D Mod" butonlari calisir durumda; 3D modda sahne, OpenGL 3.3 ile gercek zamanli olarak render ediliyor (kamera sag tik ile dondurulebiliyor, fare tekerlegi ile yakinlastirma yapilabiliyor).

3. Kup, Silindir ve Kure nesneleri artik gercek 3D geometriler (vertex/index buffer ile uretilen mesh'ler) olarak sahnede render ediliyor, sadece ikon degil.

4. Yardim menusundeki "Hakkinda" ogesi artik gercekten bir bilgi penceresi (modal popup) aciyor.

5. Pencere menusundeki Varliklar, Ozellikler, Dosya Gezgini ve Viewport ogeleri artik gercek acik/kapali (checkbox) durumunu yansitiyor ve tiklandiginda ilgili paneli acip kapatiyor. Panel pencereleri kapatma (X) butonuyla kapatildiginda menudeki isaret de otomatik guncelleniyor.

6. Duzen menusundeki "Geri Al" ve "Yinele" artik calisan bir undo/redo yigini uzerinden gercekten islev goruyor (Ctrl+Z / Ctrl+Y kisayollari da eklendi). Nesne ekleme, silme, tasima, dondurme, boyutlandirma, renk ve tekstur degisiklikleri geri alinabiliyor.

7. Tasima, Rotasyon ve Boyutlandirma butonlari artik gercekten calisiyor:
   - 3D modda ImGuizmo tabanli gercek bir gizmo ile secili nesne sahnede dogrudan tasinabiliyor, dondurulebiliyor ve olceklenebiliyor.
   - 2D modda ayni butonlar secili nesnenin ust gorunumde surukleyerek tasinmasini, dondurulmesini ve olceklenmesini saglıyor.

8. Tel Kafes (wireframe) secenegi artik 3D render'da gercekten etkili oluyor; isaretlendiginde tum nesneler cizgi (wireframe) modunda gosteriliyor.

9. Dosya menusune gercek islevler eklendi: Yeni Sahne, Sahneyi Ac ve Kaydet/Farkli Kaydet artik ozel bir .gescene metin formatinda sahneyi diskten native dosya pencereleriyle acip kaydedebiliyor. Cikis butonu uygulamayi gercekten kapatiyor.

Kullanilan Ek Kutuphaneler

- GLAD 2 (OpenGL 3.3 core fonksiyon yukleyici)
- GLM (matris/vektor matematigi)
- ImGuizmo (3D gizmo: tasima/rotasyon/olcekleme)
- tinyfiledialogs (native dosya ac/kaydet pencereleri)
- stb_image (tekstur dosyalarini yukleme)

Derleme Adimlari

Gereksinimler: CMake 3.16+, C++17 destekleyen bir derleyici, Python3 (GLAD2'nin CMake entegrasyonu icin), internet baglantisi (FetchContent bagimliliklari indirir).

mkdir build
cd build
cmake ..
cmake --build . --config Release

Derleme tamamlandiktan sonra olusan GameEngineEditor calistirilabilir dosyasi baslatildiginda sol tarafta Varliklar, sag tarafta Ozellikler, alt tarafta Dosya Gezgini ve ortada Viewport paneli docking duzeninde acilir.
