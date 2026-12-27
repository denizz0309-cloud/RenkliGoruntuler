# Renkli Görüntüler Projesi

## Proje Hakkında

Bu proje, C++ programlama dili ve OpenCV kütüphanesi kullanılarak görüntü işleme tekniklerinin uygulanması amacıyla geliştirilmiştir.

Proje kapsamında renk uzayları, görüntü boyutlandırma, gri tonlama, ten rengi tespiti, hareket algılama ve trafik levhası tespiti gibi farklı görüntü işleme uygulamaları gerçekleştirilmiştir.

## Kullanılan Teknolojiler

- C++
- OpenCV 4.14.0
- Visual Studio

## Proje İçeriği

### 1. Görüntü Boyutlandırma ve Gri Tonlama
- Görüntünün 1000x1000 boyutuna dönüştürülmesi
- BMP formatında kaydedilmesi
- Gri tonlamaya dönüştürülmesi
- Görüntü boyutu, kanal sayısı ve dosya boyutlarının karşılaştırılması

### 2. 8K Görüntü İşleme
- Görüntünün 7680x4320 çözünürlüğüne dönüştürülmesi
- Piksel değerlerinin yarıya indirilmesi
- Piksel işleme süresinin ölçülmesi

### 3. Renk Uzayları
Görüntüler aşağıdaki renk uzaylarına dönüştürülmüştür:
- RGB
- HSV
- HSI
- YUV
- CIE Lab

### 4. Ten Rengi Tespiti
- RGB renk uzayında ten tespiti
- HSV renk uzayında ten tespiti
- YCrCb renk uzayında ten tespiti
- Ten olmayan bölgelerin kırmızı renkle gösterilmesi

### 5. Hareket Algılama ve ROI
- Webcam üzerinden görüntü alınması
- MOG2 yöntemiyle arka plan çıkarımı
- Hareketli bölgelerin tespit edilmesi
- ROI içerisinde HSV kullanılarak ten rengi tespiti

### 6. Trafik Levhası Tespiti
- HSV ve YCrCb renk uzaylarının kullanılması
- Kırmızı bölgelerin maskelenmesi
- Hough Circle Transform ile dairesel levha tespiti

## Çıktılar

Proje çalıştırıldığında işlenen görüntüler BMP formatında kaydedilir. Ayrıca sonuçlar OpenCV pencerelerinde görüntülenir.

## Kurulum ve Çalıştırma

1. OpenCV kütüphanesini bilgisayarınıza kurun.
2. Projeyi Visual Studio ile açın.
3. OpenCV include ve library yollarını yapılandırın.
4. Gerekli DLL dosyalarının erişilebilir olduğundan emin olun.
5. Projeyi derleyip çalıştırın.

## Geliştirici

C++ ve OpenCV kullanılarak geliştirilmiş bir görüntü işleme projesidir.
