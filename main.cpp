#include <opencv2/opencv.hpp>
#include <opencv2/video.hpp>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace cv;
using namespace std;

// =====================================================
// ORTAK FONKSIYONLAR
// =====================================================

bool goruntuKontrol(const Mat& img)
{
    if (img.empty())
    {
        cout << "Goruntu acilamadi!" << endl;
        return false;
    }

    return true;
}

double dosyaBoyutu(const string& dosyaAdi)
{
    ifstream dosya(dosyaAdi, ios::binary | ios::ate);

    if (!dosya.is_open())
        return 0;

    return static_cast<double>(dosya.tellg()) / 1024.0;
}

void goruntuBilgisi(const Mat& img, const string& dosya)
{
    cout << "Cozunurluk: "
         << img.cols << " x " << img.rows << endl;

    cout << "Kanal sayisi: "
         << img.channels() << endl;

    cout << "Dosya boyutu: "
         << dosyaBoyutu(dosya) << " KB" << endl;
}

// =====================================================
// 1. GOREV - RENK UZAYLARI ARASTIRMASI
// =====================================================

void gorev1()
{
    cout << "\n--- RENK UZAYLARI ---\n";

    cout << "\nRGB:" << endl;
    cout << "Kirmizi, yesil ve mavi kanallarindan olusur." << endl;
    cout << "Avantaj: Ekran ve kamera sistemlerine uygundur." << endl;
    cout << "Dezavantaj: Isik degisimlerinden etkilenir." << endl;
    cout << "Kullanim: Renkli goruntuler ve ekranlar." << endl;

    cout << "\nHSV:" << endl;
    cout << "Hue, Saturation ve Value kanallarindan olusur." << endl;
    cout << "Avantaj: Renk tabanli nesne tespiti kolaydir." << endl;
    cout << "Dezavantaj: Dusuk doygunlukta renk kararsiz olabilir." << endl;
    cout << "Kullanim: Ten ve trafik levhasi tespiti." << endl;

    cout << "\nHSI:" << endl;
    cout << "Hue, Saturation ve Intensity kanallarindan olusur." << endl;
    cout << "Avantaj: Renk ve yogunluk ayri incelenebilir." << endl;
    cout << "Dezavantaj: Donusum hesaplamasi daha karmasiktir." << endl;
    cout << "Kullanim: Goruntu iyilestirme ve segmentasyon." << endl;

    cout << "\nYUV:" << endl;
    cout << "Parlaklik ve renk bilgilerini ayirir." << endl;
    cout << "Avantaj: Video sikistirmaya uygundur." << endl;
    cout << "Dezavantaj: Dogrudan renk yorumlamak zordur." << endl;
    cout << "Kullanim: Video ve televizyon sistemleri." << endl;

    cout << "\nCIE Lab:" << endl;
    cout << "L, a ve b kanallarindan olusur." << endl;
    cout << "Avantaj: Insan renk algisina daha yakindir." << endl;
    cout << "Dezavantaj: Donusum islemleri daha karmasiktir." << endl;
    cout << "Kullanim: Renk farki ve kalite kontrol." << endl;

    cout << "\nGray Scale:" << endl;
    cout << "Tek kanalli gri tonlu goruntudur." << endl;
    cout << "Avantaj: Daha az bellek ve islem gerektirir." << endl;
    cout << "Dezavantaj: Renk bilgisi kaybolur." << endl;
    cout << "Kullanim: Kenar tespiti ve sekil analizi." << endl;

    cout << "\nYCrCb:" << endl;
    cout << "Parlaklik ve renk farki kanallarini ayirir." << endl;
    cout << "Avantaj: Ten tespitinde kullanislidir." << endl;
    cout << "Dezavantaj: Esik degerleri ortama gore degisebilir." << endl;
    cout << "Kullanim: Ten tespiti ve goruntu sikistirma." << endl;
}

// =====================================================
// MANUEL HSI DONUSUMU
// =====================================================

Mat BGRtoHSI(const Mat& img)
{
    Mat hsi(img.rows, img.cols, CV_8UC3);

    for (int y = 0; y < img.rows; y++)
    {
        for (int x = 0; x < img.cols; x++)
        {
            Vec3b pixel = img.at<Vec3b>(y, x);

            double B = pixel[0] / 255.0;
            double G = pixel[1] / 255.0;
            double R = pixel[2] / 255.0;

            double toplam = R + G + B;

            double H = 0;
            double S = 0;
            double I = toplam / 3.0;

            if (toplam > 0)
            {
                double pay =
                    0.5 * ((R - G) + (R - B));

                double payda = sqrt(
                    max(0.0,
                        (R - G) * (R - G) +
                        (R - B) * (G - B))
                );

                if (payda > 0.000001)
                {
                    double theta = acos(
                        max(-1.0, min(1.0, pay / payda))
                    );

                    if (B <= G)
                        H = theta;
                    else
                        H = 2.0 * CV_PI - theta;
                }

                S = 1.0 -
                    (3.0 * min(R, min(G, B)) / toplam);
            }

            uchar h = saturate_cast<uchar>(
                H * 255.0 / (2.0 * CV_PI));

            uchar s = saturate_cast<uchar>(S * 255.0);
            uchar i = saturate_cast<uchar>(I * 255.0);

            hsi.at<Vec3b>(y, x) = Vec3b(h, s, i);
        }
    }

    return hsi;
}

// =====================================================
// 2. GOREV - 1000x1000 BMP VE GRI TONLAMA
// =====================================================

void gorev2()
{
    cout << "\n--- 2. GOREV ---" << endl;

    Mat resim = imread("resim.bmp", IMREAD_COLOR);

    if (!goruntuKontrol(resim))
        return;

    Mat boyutlu, gri;

    resize(resim, boyutlu, Size(1000, 1000));

    imwrite("1000x1000_renkli.bmp", boyutlu);

    cvtColor(boyutlu, gri, COLOR_BGR2GRAY);

    imwrite("gri_resim.bmp", gri);

    cout << "\nRenkli goruntu:" << endl;

    goruntuBilgisi(
        boyutlu, "1000x1000_renkli.bmp");

    cout << "\nGri goruntu:" << endl;

    goruntuBilgisi(
        gri, "gri_resim.bmp");

    cout << "\nRenkli / gri dosya boyutu orani: "
         << dosyaBoyutu("1000x1000_renkli.bmp") /
            max(1.0, dosyaBoyutu("gri_resim.bmp"))
         << endl;

    imshow("1000x1000 Renkli", boyutlu);
    imshow("Gri Tonlama", gri);

    cout << "2. gorev tamamlandi." << endl;

    waitKey(0);
    destroyAllWindows();
}

// =====================================================
// 3. GOREV - 8K GORUNTU VE SURE OLCUMU
// =====================================================

void gorev3()
{
    cout << "\n--- 3. GOREV ---" << endl;

    Mat resim = imread("resim.bmp", IMREAD_COLOR);

    if (!goruntuKontrol(resim))
        return;

    Mat sekizK;

    resize(resim, sekizK, Size(7680, 4320));

    if (!imwrite("8K_resim.bmp", sekizK))
    {
        cout << "8K goruntu kaydedilemedi." << endl;
        return;
    }

    Mat acilan = imread("8K_resim.bmp", IMREAD_COLOR);

    if (!goruntuKontrol(acilan))
        return;

    Mat duzeltilmis(acilan.size(), acilan.type());

    // Sadece piksel duzenleme suresi olculur.

    int64 baslangic = getTickCount();

    for (int y = 0; y < acilan.rows; y++)
    {
        const Vec3b* kaynak = acilan.ptr<Vec3b>(y);
        Vec3b* hedef = duzeltilmis.ptr<Vec3b>(y);

        for (int x = 0; x < acilan.cols; x++)
        {
            hedef[x][0] = kaynak[x][0] / 2;
            hedef[x][1] = kaynak[x][1] / 2;
            hedef[x][2] = kaynak[x][2] / 2;
        }
    }

    int64 bitis = getTickCount();

    double sure =
        (bitis - baslangic) / getTickFrequency();

    imwrite("8K_duzeltilmis.bmp", duzeltilmis);

    cout << "\nOrijinal 8K goruntu:" << endl;
    goruntuBilgisi(acilan, "8K_resim.bmp");

    cout << "\nDuzenlenmis 8K goruntu:" << endl;
    goruntuBilgisi(
        duzeltilmis, "8K_duzeltilmis.bmp");

    cout << fixed << setprecision(6);

    cout << "\nPiksel duzenleme suresi: "
         << sure * 1000.0 << " ms" << endl;

    cout << "Piksel sayisi: "
         << acilan.total() << endl;

    cout << "Islenen kanal degeri sayisi: "
         << acilan.total() * acilan.channels() << endl;

    Mat onizleme1, onizleme2;

    resize(acilan, onizleme1, Size(1000, 563));

    resize(duzeltilmis, onizleme2, Size(1000, 563));

    imshow("8K Orijinal", onizleme1);
    imshow("8K Piksel Degerleri Yarim", onizleme2);

    cout << "3. gorev tamamlandi." << endl;

    waitKey(0);
    destroyAllWindows();
}

// =====================================================
// 4. GOREV - RENK UZAYI DONUSUMLERI
// =====================================================

void gorev4()
{
    cout << "\n--- 4. GOREV ---" << endl;

    Mat resim = imread("resim.bmp", IMREAD_COLOR);

    if (!goruntuKontrol(resim))
        return;

    Mat rgb, hsv, hsi, yuv, lab;

    cvtColor(resim, rgb, COLOR_BGR2RGB);
    cvtColor(resim, hsv, COLOR_BGR2HSV);

    hsi = BGRtoHSI(resim);

    cvtColor(resim, yuv, COLOR_BGR2YUV);
    cvtColor(resim, lab, COLOR_BGR2Lab);

    // OpenCV BMP kaydinda BGR kanal sirasi kullanir.
    imwrite("RGB.bmp", resim);

    // Donusturulen kanal degerleri BMP olarak saklanir.
    imwrite("HSV.bmp", hsv);
    imwrite("HSI.bmp", hsi);
    imwrite("YUV.bmp", yuv);
    imwrite("Lab.bmp", lab);

    imshow("Orijinal RGB Goruntu", resim);
    imshow("HSV Kanal Gosterimi", hsv);
    imshow("HSI Kanal Gosterimi", hsi);
    imshow("YUV Kanal Gosterimi", yuv);
    imshow("CIE Lab Kanal Gosterimi", lab);

    cout << "RGB donusumu tamamlandi." << endl;
    cout << "HSV donusumu tamamlandi." << endl;
    cout << "HSI donusumu tamamlandi." << endl;
    cout << "YUV donusumu tamamlandi." << endl;
    cout << "CIE Lab donusumu tamamlandi." << endl;

    cout << "\nNot: BMP renk uzayi bilgisini saklamaz." << endl;
    cout << "Gosterilen renkler kanal degerlerinin" << endl;
    cout << "BGR olarak gorsellestirilmesidir." << endl;

    waitKey(0);
    destroyAllWindows();
}

// =====================================================
// TEN TESPITI FONKSIYONLARI
// =====================================================

Mat rgbTenMaskesi(const Mat& resim)
{
    Mat rgb;

    cvtColor(resim, rgb, COLOR_BGR2RGB);

    Mat maske = Mat::zeros(
        resim.size(), CV_8UC1);

    for (int y = 0; y < rgb.rows; y++)
    {
        for (int x = 0; x < rgb.cols; x++)
        {
            Vec3b p = rgb.at<Vec3b>(y, x);

            int R = p[0];
            int G = p[1];
            int B = p[2];

            bool ten =
                R > 95 &&
                G > 40 &&
                B > 20 &&
                R > G &&
                R > B &&
                abs(R - G) > 15 &&
                max(R, max(G, B)) -
                min(R, min(G, B)) > 15;

            if (ten)
                maske.at<uchar>(y, x) = 255;
        }
    }

    return maske;
}

Mat hsvTenMaskesi(const Mat& resim)
{
    Mat hsv, maske;

    cvtColor(resim, hsv, COLOR_BGR2HSV);

    inRange(
        hsv,
        Scalar(0, 20, 50),
        Scalar(25, 180, 255),
        maske
    );

    return maske;
}

Mat ycrcbTenMaskesi(const Mat& resim)
{
    Mat ycrcb, maske;

    cvtColor(resim, ycrcb, COLOR_BGR2YCrCb);

    inRange(
        ycrcb,
        Scalar(0, 133, 77),
        Scalar(255, 173, 127),
        maske
    );

    return maske;
}

Mat kirmiziGoster(const Mat& resim, const Mat& maske)
{
    Mat sonuc = resim.clone();

    Mat tenOlmayan;

    bitwise_not(maske, tenOlmayan);

    sonuc.setTo(
        Scalar(0, 0, 255), tenOlmayan);

    return sonuc;
}

// =====================================================
// 5. GOREV - RGB, HSV VE YCrCb TEN TESPITI
// =====================================================

void gorev5()
{
    cout << "\n--- 5. GOREV ---" << endl;

    Mat resim = imread("resim.bmp", IMREAD_COLOR);

    if (!goruntuKontrol(resim))
        return;

    Mat rgbMaske = rgbTenMaskesi(resim);

    Mat hsvMaske = hsvTenMaskesi(resim);

    Mat ycrcbMaske = ycrcbTenMaskesi(resim);

    Mat rgbSonuc = kirmiziGoster(
        resim, rgbMaske);

    Mat hsvSonuc = kirmiziGoster(
        resim, hsvMaske);

    Mat ycrcbSonuc = kirmiziGoster(
        resim, ycrcbMaske);

    imwrite("ten_RGB.bmp", rgbSonuc);
    imwrite("ten_HSV.bmp", hsvSonuc);
    imwrite("ten_YCrCb.bmp", ycrcbSonuc);

    imwrite("ten_RGB_mask.bmp", rgbMaske);
    imwrite("ten_HSV_mask.bmp", hsvMaske);
    imwrite("ten_YCrCb_mask.bmp", ycrcbMaske);

    imshow("Orijinal Resim", resim);
    imshow("RGB Ten Tespiti", rgbSonuc);
    imshow("HSV Ten Tespiti", hsvSonuc);
    imshow("YCrCb Ten Tespiti", ycrcbSonuc);

    cout << "RGB ten piksel sayisi: "
         << countNonZero(rgbMaske) << endl;

    cout << "HSV ten piksel sayisi: "
         << countNonZero(hsvMaske) << endl;

    cout << "YCrCb ten piksel sayisi: "
         << countNonZero(ycrcbMaske) << endl;

    cout << "5. gorev tamamlandi." << endl;

    waitKey(0);
    destroyAllWindows();
}

// =====================================================
// ROI GENISLETME
// =====================================================

Rect roiGenislet(Rect roi, int pay, Size boyut)
{
    Rect genisletilmis(
        roi.x - pay,
        roi.y - pay,
        roi.width + 2 * pay,
        roi.height + 2 * pay
    );

    Rect sinir(0, 0, boyut.width, boyut.height);

    return genisletilmis & sinir;
}

// =====================================================
// 6. GOREV - WEBCAM HAREKET VE ROI TEN TESPITI
// =====================================================

void gorev6()
{
    cout << "\n--- 6. GOREV ---" << endl;

    VideoCapture kamera(0);

    if (!kamera.isOpened())
    {
        cout << "Web kamera acilamadi!" << endl;
        return;
    }

    Ptr<BackgroundSubtractor> arkaPlan =
        createBackgroundSubtractorMOG2(
            500, 25, false);

    Mat frame, hareketMaskesi;

    Mat oncekiGri, simdikiGri, fark, farkMaskesi;

    Mat kernel = getStructuringElement(
        MORPH_ELLIPSE, Size(9, 9));

    cout << "Kamera acildi." << endl;
    cout << "Cikmak icin Q tusuna basin." << endl;

    int kareSayisi = 0;

    while (true)
    {
        kamera >> frame;

        if (frame.empty())
            break;

        kareSayisi++;

        Mat sonuc = frame.clone();

        cvtColor(frame, simdikiGri, COLOR_BGR2GRAY);

        GaussianBlur(
            simdikiGri, simdikiGri, Size(5, 5), 0);

        arkaPlan->apply(frame, hareketMaskesi);

        threshold(
            hareketMaskesi, hareketMaskesi,
            200, 255, THRESH_BINARY);

        // Pes pese gelen kareler arasindaki fark.
        if (!oncekiGri.empty())
        {
            absdiff(oncekiGri, simdikiGri, fark);

            threshold(
                fark, farkMaskesi,
                20, 255, THRESH_BINARY);

            dilate(farkMaskesi, farkMaskesi, kernel);

            bitwise_and(
                hareketMaskesi,
                farkMaskesi,
                hareketMaskesi);
        }
        else
        {
            hareketMaskesi.setTo(0);
        }

        simdikiGri.copyTo(oncekiGri);

        morphologyEx(
            hareketMaskesi, hareketMaskesi,
            MORPH_OPEN, kernel);

        morphologyEx(
            hareketMaskesi, hareketMaskesi,
            MORPH_CLOSE, kernel);

        dilate(
            hareketMaskesi, hareketMaskesi,
            kernel, Point(-1, -1), 2);

        vector<vector<Point>> konturlar;

        findContours(
            hareketMaskesi.clone(),
            konturlar,
            RETR_EXTERNAL,
            CHAIN_APPROX_SIMPLE);

        vector<Point> tumNoktalar;

        // Arka plan modelinin ilk karelerde oturmasi beklenir.
        if (kareSayisi > 20)
        {
            for (const auto& kontur : konturlar)
            {
                if (contourArea(kontur) < 500)
                    continue;

                tumNoktalar.insert(
                    tumNoktalar.end(),
                    kontur.begin(),
                    kontur.end());
            }
        }

        if (!tumNoktalar.empty())
        {
            Rect roi = boundingRect(tumNoktalar);

            roi = roiGenislet(
                roi, 20, frame.size());

            if (roi.area() > 0)
            {
                Mat roiGoruntu = frame(roi);

                Mat tenMaskesi =
                    hsvTenMaskesi(roiGoruntu);

                // Ten tespiti sadece ROI icinde uygulanir.
                sonuc(roi).setTo(
                    Scalar(0, 0, 255), tenMaskesi);

                rectangle(
                    sonuc, roi,
                    Scalar(0, 255, 0), 2);

                putText(
                    sonuc,
                    "Hareketli ROI",
                    Point(roi.x, max(20, roi.y - 10)),
                    FONT_HERSHEY_SIMPLEX,
                    0.6,
                    Scalar(0, 255, 0),
                    2);
            }
        }

        imshow("Webcam - Hareket ve ROI", sonuc);
        imshow("Hareket Maskesi", hareketMaskesi);

        int tus = waitKey(30);

        if (tus == 'q' || tus == 'Q' || tus == 27)
            break;
    }

    kamera.release();
    destroyAllWindows();

    cout << "6. gorev tamamlandi." << endl;
}

// =====================================================
// TRAFIK LEVHASI - HSV KIRMIZI MASKESI
// =====================================================

Mat trafikHSVMaskesi(const Mat& resim)
{
    Mat hsv, maske1, maske2, maske;

    cvtColor(resim, hsv, COLOR_BGR2HSV);

    inRange(
        hsv,
        Scalar(0, 80, 50),
        Scalar(10, 255, 255),
        maske1);

    inRange(
        hsv,
        Scalar(170, 80, 50),
        Scalar(179, 255, 255),
        maske2);

    bitwise_or(maske1, maske2, maske);

    return maske;
}

// =====================================================
// TRAFIK LEVHASI - YCrCb KIRMIZI MASKESI
// =====================================================

Mat trafikYCrCbMaskesi(const Mat& resim)
{
    Mat ycrcb, maske;

    cvtColor(resim, ycrcb, COLOR_BGR2YCrCb);

    inRange(
        ycrcb,
        Scalar(0, 150, 0),
        Scalar(255, 255, 135),
        maske);

    return maske;
}

// =====================================================
// HOUGH CIRCLE ILE LEVHA TESPITI
// =====================================================

int levhaTespit(
    const Mat& resim,
    Mat maske,
    Mat& sonuc)
{
    sonuc = resim.clone();

    Mat kernel = getStructuringElement(
        MORPH_ELLIPSE, Size(3, 3));

    morphologyEx(
        maske, maske, MORPH_CLOSE, kernel);

    vector<vector<Point>> konturlar;

    findContours(
        maske.clone(),
        konturlar,
        RETR_EXTERNAL,
        CHAIN_APPROX_SIMPLE);

    int tespitSayisi = 0;

    for (const auto& kontur : konturlar)
    {
        double alan = contourArea(kontur);

        if (alan < 30)
            continue;

        Rect sinir = boundingRect(kontur);

        if (sinir.width < 10 || sinir.height < 10)
            continue;

        double oran =
            static_cast<double>(sinir.width) /
            sinir.height;

        if (oran < 0.6 || oran > 1.4)
            continue;

        int pay = max(
            5, min(sinir.width, sinir.height) / 5);

        Rect roi = roiGenislet(
            sinir, pay, resim.size());

        if (roi.width < 10 || roi.height < 10)
            continue;

        Mat gri, bulanik;

        cvtColor(
            resim(roi), gri, COLOR_BGR2GRAY);

        GaussianBlur(
            gri, bulanik, Size(5, 5), 1.5);

        int minYaricap = max(
            3, min(sinir.width, sinir.height) / 4);

        int maxYaricap = max(
            minYaricap + 1,
            max(sinir.width, sinir.height) * 3 / 4);

        vector<Vec3f> daireler;

        HoughCircles(
            bulanik,
            daireler,
            HOUGH_GRADIENT,
            1.2,
            max(10.0, roi.rows / 2.0),
            100,
            20,
            minYaricap,
            maxYaricap);

        double enIyiSkor = 0;
        Point enIyiMerkez;
        int enIyiYaricap = 0;

        for (const auto& daire : daireler)
        {
            Point merkez(
                cvRound(daire[0]) + roi.x,
                cvRound(daire[1]) + roi.y);

            int yaricap = cvRound(daire[2]);

            // Dairenin cevresindeki kirmizi pikseller kontrol edilir.
            int kirmiziSayisi = 0;
            int toplam = 0;

            for (int aci = 0; aci < 360; aci += 5)
            {
                double radyan = aci * CV_PI / 180.0;

                int x = merkez.x +
                    cvRound(yaricap * cos(radyan));

                int y = merkez.y +
                    cvRound(yaricap * sin(radyan));

                if (x >= 0 && x < maske.cols &&
                    y >= 0 && y < maske.rows)
                {
                    toplam++;

                    if (maske.at<uchar>(y, x) > 0)
                        kirmiziSayisi++;
                }
            }

            double skor = toplam > 0
                ? static_cast<double>(kirmiziSayisi) / toplam
                : 0;

            if (skor > enIyiSkor)
            {
                enIyiSkor = skor;
                enIyiMerkez = merkez;
                enIyiYaricap = yaricap;
            }
        }

        if (enIyiSkor >= 0.25 && enIyiYaricap > 0)
        {
            circle(
                sonuc, enIyiMerkez, enIyiYaricap,
                Scalar(0, 255, 0), 2);

            circle(
                sonuc, enIyiMerkez, 2,
                Scalar(255, 0, 0), -1);

            tespitSayisi++;
        }
    }

    return tespitSayisi;
}

// =====================================================
// 7. GOREV - TRAFIK LEVHASI TESPITI
// =====================================================

void gorev7()
{
    cout << "\n--- 7. GOREV ---" << endl;

    vector<String> dosyalar;

    // Kaggle veri setindeki goruntuleri ara.
    vector<string> uzantilar = {
        "*.bmp",
        "*.jpg",
        "*.jpeg",
        "*.png",
        "*.ppm"
    };

    for (const auto& uzanti : uzantilar)
    {
        vector<String> bulunanlar;

        try
        {
            glob(
                "traffic_signs/" + uzanti,
                bulunanlar,
                true);

            dosyalar.insert(
                dosyalar.end(),
                bulunanlar.begin(),
                bulunanlar.end());
        }
        catch (const cv::Exception&)
        {
            // Klasor bulunamazsa diger secenek denenir.
        }
    }

    sort(dosyalar.begin(), dosyalar.end());

    dosyalar.erase(
        unique(dosyalar.begin(), dosyalar.end()),
        dosyalar.end());

    // Veri seti yoksa ornek goruntu kullanilir.
    if (dosyalar.empty())
    {
        cout << "traffic_signs klasorunde goruntu bulunamadi." << endl;
        cout << "Ornek olarak isik.bmp kullanilacak." << endl;

        dosyalar.push_back("isik.bmp");
    }

    int sayac = 0;
    int toplamHSV = 0;
    int toplamYCrCb = 0;

    cout << "Bulunan dosya sayisi: "
         << dosyalar.size() << endl;

    cout << "Sonraki goruntu icin herhangi bir tusa basin." << endl;
    cout << "Cikmak icin Q tusuna basin." << endl;

    for (const auto& dosya : dosyalar)
    {
        Mat resim = imread(dosya, IMREAD_COLOR);

        if (resim.empty())
        {
            cout << "Goruntu acilamadi: "
                 << dosya << endl;

            continue;
        }

        Mat hsvMaske = trafikHSVMaskesi(resim);

        Mat ycrcbMaske = trafikYCrCbMaskesi(resim);

        Mat hsvSonuc, ycrcbSonuc;

        // Iki renk uzayi birbirinden bagimsiz test edilir.

        int hsvSayisi = levhaTespit(
            resim, hsvMaske.clone(), hsvSonuc);

        int ycrcbSayisi = levhaTespit(
            resim, ycrcbMaske.clone(), ycrcbSonuc);

        sayac++;

        toplamHSV += hsvSayisi;
        toplamYCrCb += ycrcbSayisi;

        string numara = to_string(sayac);

        imwrite(
            "trafik_HSV_" + numara + ".bmp",
            hsvSonuc);

        imwrite(
            "trafik_YCrCb_" + numara + ".bmp",
            ycrcbSonuc);

        imwrite(
            "trafik_HSV_mask_" + numara + ".bmp",
            hsvMaske);

        imwrite(
            "trafik_YCrCb_mask_" + numara + ".bmp",
            ycrcbMaske);

        cout << "\nIslenen goruntu: "
             << dosya << endl;

        cout << "HSV levha sayisi: "
             << hsvSayisi << endl;

        cout << "YCrCb levha sayisi: "
             << ycrcbSayisi << endl;

        imshow("Orijinal Trafik Levhasi", resim);
        imshow("HSV Tespit", hsvSonuc);
        imshow("YCrCb Tespit", ycrcbSonuc);
        imshow("HSV Maske", hsvMaske);
        imshow("YCrCb Maske", ycrcbMaske);

        int tus = waitKey(0);

        destroyAllWindows();

        if (tus == 'q' || tus == 'Q' || tus == 27)
            break;
    }

    cout << "\n--- TRAFIK TESPIT SONUCLARI ---" << endl;

    cout << "Islenen goruntu sayisi: "
         << sayac << endl;

    cout << "Toplam HSV tespiti: "
         << toplamHSV << endl;

    cout << "Toplam YCrCb tespiti: "
         << toplamYCrCb << endl;

    cout << "7. gorev tamamlandi." << endl;
}

// =====================================================
// ANA PROGRAM
// =====================================================

int main()
{
    int secim = -1;

    do
    {
        cout << "\n====================================" << endl;
        cout << "       RENKLI GORUNTULER ODEVI" << endl;
        cout << "====================================" << endl;

        cout << "1 - 1000x1000 BMP ve Gri Tonlama" << endl;
        cout << "2 - 8K Goruntu ve Piksel Islemi" << endl;
        cout << "3 - Renk Uzayi Donusumleri" << endl;
        cout << "4 - RGB, HSV, YCrCb Ten Tespiti" << endl;
        cout << "5 - Ilk 5 Gorevi Calistir" << endl;
        cout << "6 - Webcam Hareket ve ROI" << endl;
        cout << "7 - Trafik Levhasi Tespiti" << endl;
        cout << "8 - Renk Uzaylari Arastirmasi" << endl;
        cout << "0 - Cikis" << endl;

        cout << "\nSeciminiz: ";

        if (!(cin >> secim))
        {
            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n');

            cout << "Lutfen bir sayi girin." << endl;

            continue;
        }

        try
        {
            switch (secim)
            {
            case 1:
                gorev2();
                break;

            case 2:
                gorev3();
                break;

            case 3:
                gorev4();
                break;

            case 4:
                gorev5();
                break;

            case 5:
                gorev1();
                gorev2();
                gorev3();
                gorev4();
                gorev5();
                break;

            case 6:
                gorev6();
                break;

            case 7:
                gorev7();
                break;

            case 8:
                gorev1();
                break;

            case 0:
                cout << "Program kapatiliyor..." << endl;
                break;

            default:
                cout << "Hatali secim!" << endl;
                break;
            }
        }
        catch (const cv::Exception& hata)
        {
            cout << "OpenCV hatasi: "
                 << hata.what() << endl;

            destroyAllWindows();
        }

    } while (secim != 0);

    return 0;
}
