#include <opencv2/video.hpp>
#include <vector>
#include <string>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <cmath>
#include <algorithm>

using namespace cv;
using namespace std;

// =====================================================
// ORTAK FONKSIYONLAR
// =====================================================

bool goruntuKontrol(Mat img)
{
    if (img.empty())
    {
        cout << "Goruntu acilamadi! resim.bmp dosyasini kontrol edin." << endl;
        return false;
    }

    return true;
}

double dosyaBoyutu(string dosyaAdi)
{
    ifstream dosya(dosyaAdi, ios::binary | ios::ate);

    if (!dosya.is_open())
        return 0;

    return (double)dosya.tellg() / 1024.0;
}

// =====================================================
// HSI DONUSUMU
// OpenCV'de hazir HSI donusumu olmadigi icin hesaplanir.
// =====================================================

Mat BGRtoHSI(Mat img)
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
                double pay = 0.5 * ((R - G) + (R - B));

                double payda = sqrt(
                    (R - G) * (R - G) +
                    (R - B) * (G - B)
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

                S = 1.0 - (3.0 * min(R, min(G, B)) / toplam);
            }

            // H: 0-360 derece, S ve I: 0-1
            // BMP icin 8 bitlik goruntuye donusturulur.

            uchar h = saturate_cast<uchar>(
                H * 255.0 / (2.0 * CV_PI)
            );

            uchar s = saturate_cast<uchar>(S * 255.0);
            uchar i = saturate_cast<uchar>(I * 255.0);

            hsi.at<Vec3b>(y, x) = Vec3b(h, s, i);
        }
    }

    return hsi;
}

// =====================================================
// 2. GOREV
// 1000x1000 BMP VE GRI TONLAMA
// =====================================================

void gorev2()
{
    cout << "\n--- 2. GOREV ---" << endl;

    Mat resim = imread("resim.bmp", IMREAD_COLOR);

    if (!goruntuKontrol(resim))
        return;

    Mat boyutlu;

    resize(resim, boyutlu, Size(1000, 1000));

    imwrite("1000x1000_renkli.bmp", boyutlu);

    imshow("1000x1000 Renkli Resim", boyutlu);

    Mat gri;

    cvtColor(boyutlu, gri, COLOR_BGR2GRAY);

    imwrite("gri_resim.bmp", gri);

    imshow("Gri Tonlama", gri);

    cout << "\nRenkli goruntu:" << endl;

    cout << "Cozunurluk: "
        << boyutlu.cols << " x " << boyutlu.rows << endl;

    cout << "Kanal sayisi: "
        << boyutlu.channels() << endl;

    cout << "Dosya boyutu: "
        << dosyaBoyutu("1000x1000_renkli.bmp")
        << " KB" << endl;

    cout << "\nGri goruntu:" << endl;

    cout << "Cozunurluk: "
        << gri.cols << " x " << gri.rows << endl;

    cout << "Kanal sayisi: "
        << gri.channels() << endl;

    cout << "Dosya boyutu: "
        << dosyaBoyutu("gri_resim.bmp")
        << " KB" << endl;

    cout << "\n2. gorev tamamlandi." << endl;

    waitKey(0);
    destroyAllWindows();
}

// =====================================================
// 3. GOREV
// 8K GORUNTU VE PIKSEL DEGERLERINI IKIYE BOLME
// =====================================================

void gorev3()
{
    cout << "\n--- 3. GOREV ---" << endl;

    Mat resim = imread("resim.bmp", IMREAD_COLOR);

    if (!goruntuKontrol(resim))
        return;

    Mat sekizK;

    resize(resim, sekizK, Size(7680, 4320));

    imwrite("8K_resim.bmp", sekizK);

    cout << "8K goruntu kaydedildi." << endl;

    // Kaydedilen 8K goruntuyu tekrar ac
    Mat acilan = imread("8K_resim.bmp", IMREAD_COLOR);

    if (!goruntuKontrol(acilan))
        return;

    cout << "Cozunurluk: "
        << acilan.cols << " x " << acilan.rows << endl;

    cout << "Kanal sayisi: "
        << acilan.channels() << endl;

    Mat duzeltilmis;

    // SADECE piksel isleminin suresi olculur.
    // Dosya acma ve kaydetme bu olcume dahil degildir.

    double baslangic = getTickCount();

    acilan.convertTo(duzeltilmis, CV_8UC3, 0.5);

    double bitis = getTickCount();

    double sure = (bitis - baslangic) / getTickFrequency();

    cout << "Piksel duzenleme suresi: "
        << sure * 1000.0 << " ms" << endl;

    imwrite("8K_duzeltilmis.bmp", duzeltilmis);

    cout << "Orijinal 8K boyutu: "
        << dosyaBoyutu("8K_resim.bmp") << " KB" << endl;

    cout << "Duzeltilmis 8K boyutu: "
        << dosyaBoyutu("8K_duzeltilmis.bmp") << " KB" << endl;

    Mat orijinalOnizleme, duzeltilmisOnizleme;

    resize(acilan, orijinalOnizleme, Size(1000, 563));
    resize(duzeltilmis, duzeltilmisOnizleme, Size(1000, 563));

    imshow("8K Orijinal - Onizleme", orijinalOnizleme);
    imshow("8K Piksel Degerleri Yarim - Onizleme", duzeltilmisOnizleme);

    cout << "3. gorev tamamlandi." << endl;

    waitKey(0);
    destroyAllWindows();
}

// =====================================================
// 4. GOREV
// RGB, HSV, HSI, YUV VE CIE LAB
// =====================================================

void gorev4()
{
    cout << "\n--- 4. GOREV ---" << endl;

    Mat resim = imread("resim.bmp", IMREAD_COLOR);

    if (!goruntuKontrol(resim))
        return;

    Mat hsv, yuv, lab, hsi;

    // HSV
    cvtColor(resim, hsv, COLOR_BGR2HSV);

    // HSI
    hsi = BGRtoHSI(resim);

    // YUV
    cvtColor(resim, yuv, COLOR_BGR2YUV);

    // CIE LAB
    cvtColor(resim, lab, COLOR_BGR2Lab);

    // RGB dosyasini da olustur
    Mat rgb;
    cvtColor(resim, rgb, COLOR_BGR2RGB);

    // BMP formatinda kaydet
    imwrite("RGB.bmp", rgb);
    imwrite("HSV.bmp", hsv);
    imwrite("HSI.bmp", hsi);
    imwrite("YUV.bmp", yuv);
    imwrite("Lab.bmp", lab);

    imshow("Orijinal BGR", resim);
    imshow("RGB", rgb);
    imshow("HSV", hsv);
    imshow("HSI", hsi);
    imshow("YUV", yuv);
    imshow("CIE Lab", lab);

    cout << "RGB donusumu tamamlandi." << endl;
    cout << "HSV donusumu tamamlandi." << endl;
    cout << "HSI donusumu tamamlandi." << endl;
    cout << "YUV donusumu tamamlandi." << endl;
    cout << "CIE Lab donusumu tamamlandi." << endl;

    cout << "4. gorev tamamlandi." << endl;

    waitKey(0);
    destroyAllWindows();
}

// =====================================================
// TEN OLMAYAN BOLGELERI KIRMIZI GOSTERME
// =====================================================

Mat kirmiziGoster(Mat resim, Mat maske)
{
    Mat sonuc = resim.clone();

    Mat tenOlmayan;

    bitwise_not(maske, tenOlmayan);

    // BGR formatinda kirmizi renk
    sonuc.setTo(Scalar(0, 0, 255), tenOlmayan);

    return sonuc;
}

// =====================================================
// 5. GOREV
// RGB, HSV VE YCrCb ILE TEN TESPITI
// =====================================================

void gorev5()
{
    cout << "\n--- 5. GOREV ---" << endl;

    Mat resim = imread("resim.bmp", IMREAD_COLOR);

    if (!goruntuKontrol(resim))
        return;

    Mat rgb, hsv, ycrcb;

    Mat rgbMaske, hsvMaske, ycrcbMaske;

    // ---------------- RGB ----------------

    cvtColor(resim, rgb, COLOR_BGR2RGB);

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
                max(R, max(G, B)) - min(R, min(G, B)) > 15;

            rgbMaske.at<uchar>(y, x);
        }
    }

    // RGB maskesini olustur
    rgbMaske = Mat::zeros(resim.size(), CV_8UC1);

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
                max(R, max(G, B)) - min(R, min(G, B)) > 15;

            if (ten)
                rgbMaske.at<uchar>(y, x) = 255;
        }
    }

    Mat rgbSonuc = kirmiziGoster(resim, rgbMaske);

    // ---------------- HSV ----------------

    cvtColor(resim, hsv, COLOR_BGR2HSV);

    inRange(hsv,
        Scalar(0, 20, 50),
        Scalar(25, 180, 255),
        hsvMaske);

    Mat hsvSonuc = kirmiziGoster(resim, hsvMaske);

    // ---------------- YCrCb ----------------

    cvtColor(resim, ycrcb, COLOR_BGR2YCrCb);

    inRange(ycrcb,
        Scalar(0, 133, 77),
        Scalar(255, 173, 127),
        ycrcbMaske);

    Mat ycrcbSonuc = kirmiziGoster(resim, ycrcbMaske);

    // Sonuclari kaydet
    imwrite("ten_RGB.bmp", rgbSonuc);
    imwrite("ten_HSV.bmp", hsvSonuc);
    imwrite("ten_YCrCb.bmp", ycrcbSonuc);

    // Ekranda goster
    imshow("Orijinal Resim", resim);
    imshow("RGB Ten Tespiti", rgbSonuc);
    imshow("HSV Ten Tespiti", hsvSonuc);
    imshow("YCrCb Ten Tespiti", ycrcbSonuc);

    cout << "RGB ten tespiti tamamlandi." << endl;
    cout << "HSV ten tespiti tamamlandi." << endl;
    cout << "YCrCb ten tespiti tamamlandi." << endl;

    cout << "5. gorev tamamlandi." << endl;

    waitKey(0);
    destroyAllWindows();
}

// =====================================================
// 6. GOREV - WEBCAM, HAREKET TESPITI VE ROI ICINDE TEN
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
        createBackgroundSubtractorMOG2(500, 25, false);

    Mat frame, hareketMaskesi;

    cout << "Kamera acildi. Cikmak icin Q tusuna basin." << endl;

    while (true)
    {
        kamera >> frame;

        if (frame.empty())
            break;

        // Arka plan ve hareketli bolgeleri ayir
        arkaPlan->apply(frame, hareketMaskesi);

        threshold(hareketMaskesi, hareketMaskesi,
            200, 255, THRESH_BINARY);

        // Hareket bolgelerini birlestir
        Mat kernel = getStructuringElement(
            MORPH_ELLIPSE, Size(15, 15));

        morphologyEx(hareketMaskesi, hareketMaskesi,
            MORPH_OPEN, kernel);

        morphologyEx(hareketMaskesi, hareketMaskesi,
            MORPH_CLOSE, kernel);

        dilate(hareketMaskesi, hareketMaskesi,
            kernel, Point(-1, -1), 2);

        // Hareketli bolgeleri bul
        vector<vector<Point>> konturlar;

        findContours(
            hareketMaskesi.clone(),
            konturlar,
            RETR_EXTERNAL,
            CHAIN_APPROX_SIMPLE
        );

        vector<Point> tumNoktalar;

        for (const auto& kontur : konturlar)
        {
            if (contourArea(kontur) < 500)
                continue;

            // Anlamli hareket bolgelerini birlestir
            tumNoktalar.insert(
                tumNoktalar.end(),
                kontur.begin(),
                kontur.end()
            );
        }

        // Tek bir ROI olustur
        if (!tumNoktalar.empty())
        {
            Rect roi = boundingRect(tumNoktalar);

            // ROI'yi biraz genislet
            int pay = 20;

            roi.x = max(0, roi.x - pay);
            roi.y = max(0, roi.y - pay);

            roi.width = min(
                frame.cols - roi.x,
                roi.width + 2 * pay
            );

            roi.height = min(
                frame.rows - roi.y,
                roi.height + 2 * pay
            );

            // ROI icinde ten tespiti
            Mat roiGoruntu = frame(roi);

            Mat hsv, tenMaskesi;

            cvtColor(
                roiGoruntu,
                hsv,
                COLOR_BGR2HSV
            );

            inRange(
                hsv,
                Scalar(0, 20, 50),
                Scalar(25, 180, 255),
                tenMaskesi
            );

            // Ten bolgelerini kirmizi goster
            roiGoruntu.setTo(
                Scalar(0, 0, 255),
                tenMaskesi
            );

            // ROI cercevesi
            rectangle(
                frame,
                roi,
                Scalar(0, 255, 0),
                2
            );
        }

        imshow("Webcam - Hareket ve ROI", frame);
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
// 7. GOREV - KIRMIZI TRAFIK LEVHALARI VE HOUGH CIRCLE
// =====================================================


void gorev7()
{
    cout << "\n--- 7. GOREV ---" << endl;

    vector<String> dosyalar;
    dosyalar.push_back("isik.bmp");

    int sayac = 0;

    for (const auto& dosya : dosyalar)
    {
        Mat resim = imread(dosya, IMREAD_COLOR);

        if (resim.empty())
        {
            cout << "Goruntu acilamadi: " << dosya << endl;
            continue;
        }

        Mat hsv, ycrcb;

        // HSV DONUSUMU
        cvtColor(resim, hsv, COLOR_BGR2HSV);

        Mat kirmizi1, kirmizi2, hsvMaskesi;

        inRange(hsv,
            Scalar(0, 80, 50),
            Scalar(10, 255, 255),
            kirmizi1);

        inRange(hsv,
            Scalar(170, 80, 50),
            Scalar(179, 255, 255),
            kirmizi2);

        bitwise_or(kirmizi1, kirmizi2, hsvMaskesi);

        // YCrCb DONUSUMU
        cvtColor(resim, ycrcb, COLOR_BGR2YCrCb);

        Mat ycrcbMaskesi;

        inRange(ycrcb,
            Scalar(0, 133, 77),
            Scalar(255, 180, 127),
            ycrcbMaskesi);

        // Gurultu temizleme
        Mat kernel = getStructuringElement(
            MORPH_ELLIPSE, Size(5, 5));

        morphologyEx(hsvMaskesi, hsvMaskesi,
            MORPH_OPEN, kernel);

        morphologyEx(hsvMaskesi, hsvMaskesi,
            MORPH_CLOSE, kernel);

        morphologyEx(ycrcbMaskesi, ycrcbMaskesi,
            MORPH_OPEN, kernel);

        // KIRMIZI LEVHA BOLGESINI BUL
        vector<vector<Point>> konturlar;

        findContours(
            hsvMaskesi.clone(),
            konturlar,
            RETR_EXTERNAL,
            CHAIN_APPROX_SIMPLE
        );

        Mat hsvSonuc = resim.clone();
        Mat ycrcbSonuc = resim.clone();

        double enBuyukAlan = 0;
        Rect levhaROI;
        bool levhaBulundu = false;

        for (const auto& kontur : konturlar)
        {
            double alan = contourArea(kontur);
            Rect sinir = boundingRect(kontur);

            double oran = (double)sinir.width / sinir.height;

            if (alan > enBuyukAlan &&
                alan > 1000 &&
                oran > 0.6 && oran < 1.4)
            {
                enBuyukAlan = alan;
                levhaROI = sinir;
                levhaBulundu = true;
            }
        }

        // HOUGH CIRCLE
        if (levhaBulundu)
        {
            int pay = 30;

            levhaROI.x = max(0, levhaROI.x - pay);
            levhaROI.y = max(0, levhaROI.y - pay);

            levhaROI.width = min(
                resim.cols - levhaROI.x,
                levhaROI.width + 2 * pay);

            levhaROI.height = min(
                resim.rows - levhaROI.y,
                levhaROI.height + 2 * pay);

            Mat roi = resim(levhaROI);

            Mat gri, bulanik;

            cvtColor(roi, gri, COLOR_BGR2GRAY);

            GaussianBlur(
                gri, bulanik, Size(9, 9), 2);

            vector<Vec3f> daireler;

            HoughCircles(
                bulanik,
                daireler,
                HOUGH_GRADIENT,
                1.2,
                80,
                120,
                45,
                60,
                220
            );

            if (!daireler.empty())
            {
                // En buyuk daireyi sec
                int enIyi = 0;

                for (int i = 1; i < (int)daireler.size(); i++)
                {
                    if (daireler[i][2] > daireler[enIyi][2])
                        enIyi = i;
                }

                Vec3f daire = daireler[enIyi];

                Point merkez(
                    cvRound(daire[0]) + levhaROI.x,
                    cvRound(daire[1]) + levhaROI.y
                );

                int yaricap = cvRound(daire[2]);

                circle(hsvSonuc, merkez, yaricap,
                    Scalar(0, 255, 0), 4);

                circle(ycrcbSonuc, merkez, yaricap,
                    Scalar(0, 255, 0), 4);

                cout << "Trafik levhasi daire olarak tespit edildi." << endl;
            }
            else
            {
                cout << "Levha bulundu ancak Hough daire tespit edemedi." << endl;
            }
        }
        else
        {
            cout << "Kirmizi levha bolgesi bulunamadi." << endl;
        }

        // SONUCLARI KAYDET
        imwrite("trafik_HSV.bmp", hsvSonuc);
        imwrite("trafik_YCrCb.bmp", ycrcbSonuc);
        imwrite("trafik_HSV_mask.bmp", hsvMaskesi);
        imwrite("trafik_YCrCb_mask.bmp", ycrcbMaskesi);

        // SONUCLARI GOSTER
        imshow("Orijinal Trafik Levhasi", resim);
        imshow("HSV Tespit", hsvSonuc);
        imshow("YCrCb Tespit", ycrcbSonuc);
        imshow("HSV Maske", hsvMaskesi);
        imshow("YCrCb Maske", ycrcbMaskesi);

        sayac++;

        cout << "Islenen goruntu: " << dosya << endl;

        waitKey(0);
        destroyAllWindows();
    }

    cout << "Islenen goruntu sayisi: " << sayac << endl;
    cout << "7. gorev tamamlandi." << endl;
}



// =====================================================
// ANA PROGRAM
// =====================================================


int main()
{
    int secim;

    do
    {
        cout << "\n====================================" << endl;
        cout << "         OPENCV ODEV PROGRAMI" << endl;
        cout << "====================================" << endl;

        cout << "1 - 1000x1000 BMP ve Gri Tonlama" << endl;
        cout << "2 - 8K Goruntu ve Piksel Islemi" << endl;
        cout << "3 - RGB, HSV, HSI, YUV, CIE Lab" << endl;
        cout << "4 - Ten Tespiti (RGB, HSV, YCrCb)" << endl;
        cout << "5 - Ilk 5 Gorevi Calistir" << endl;
        cout << "6 - Webcam Hareket ve ROI Ten Tespiti" << endl;
        cout << "7 - Trafik Levhasi Tespiti (Hough)" << endl;
        cout << "0 - Cikis" << endl;

        cout << "\nSeciminiz: ";
        cin >> secim;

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

        case 0:
            cout << "Program kapatiliyor..." << endl;
            break;

        default:
            cout << "Hatali secim! Tekrar deneyin." << endl;
            break;
        }

    } while (secim != 0);

    return 0;
}

