# Renkli Görüntüler Projesi

## Proje Hakkında

Bu proje, C++ programlama dili ve OpenCV kütüphanesi kullanılarak renkli görüntü işleme tekniklerinin uygulanması amacıyla geliştirilmiştir.

Proje kapsamında görüntü boyutlandırma, gri tonlama, renk uzayı dönüşümleri, ten rengi tespiti, hareket algılama ve trafik levhası tespiti gerçekleştirilmiştir. Kullanıcı, menü sistemi üzerinden istediği işlemi seçebilmektedir.

## Kullanılan Teknolojiler

- C++
- OpenCV 4.14.0
- Visual Studio 2022

## Proje İçeriği

### 1. Görüntü Boyutlandırma ve Gri Tonlama

- Görüntünün 1000×1000 çözünürlüğüne dönüştürülmesi
- BMP formatında kaydedilmesi
- Gri tonlamaya dönüştürülmesi
- Çözünürlük, kanal sayısı ve dosya boyutlarının karşılaştırılması

### 2. 8K Görüntü İşleme

- Görüntünün 7680×4320 çözünürlüğüne dönüştürülmesi
- Üç renk kanalındaki piksel değerlerinin yarıya indirilmesi
- Hassas işlem süresi ölçümü
- Orijinal ve işlenmiş görüntülerin karşılaştırılması

### 3. Renk Uzayı Dönüşümleri

- RGB
- HSV
- HSI (manuel matematiksel hesaplama)
- YUV
- CIE Lab

Dönüştürülen kanal değerleri BMP formatında kaydedilir. BMP formatı renk uzayı bilgisini doğrudan saklamadığından bu görüntüler kanal değerlerinin görselleştirilmesi amacıyla kullanılır.

### 4. Ten Rengi Tespiti

- RGB, HSV ve YCrCb renk uzaylarında bağımsız ten tespiti
- Ten olmayan bölgelerin kırmızı renkle gösterilmesi
- Maske görüntülerinin oluşturulması
- Tespit edilen ten piksellerinin sayılması
- Farklı renk uzaylarının sonuçlarının karşılaştırılması

### 5. Hareket Algılama ve ROI

- Webcam üzerinden gerçek zamanlı görüntü alınması
- MOG2 ile arka plan çıkarımı
- Ardışık görüntü karelerinin karşılaştırılması
- Morfolojik işlemlerle hareket maskesinin düzenlenmesi
- Hareketli bölgelerin ROI ile sınırlandırılması
- ROI içerisinde HSV ile ten rengi tespiti

### 6. Trafik Levhası Tespiti

- HSV ve YCrCb renk uzaylarında bağımsız kırmızı renk maskelerinin oluşturulması
- Morfolojik işlemlerle maskelerin düzenlenmesi
- Hough Circle Transform ile dairesel levha tespiti
- Tespit edilen levhaların ve merkezlerinin işaretlenmesi
- Farklı renk uzaylarının sonuçlarının karşılaştırılması

Program, `traffic_signs` klasöründeki görüntüleri desteklemektedir. Veri seti bulunmadığında `isik.bmp` görseli üzerinden çalışmaktadır.

### 7. Renk Uzayları Araştırması

RGB, HSV, HSI, YUV
