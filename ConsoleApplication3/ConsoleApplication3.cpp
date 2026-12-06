#include <Windows.h>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

int main()
{
    std::vector<std::vector<cv::Point>> contours;
    int yep = 0;
    int r = 0;
    int g = 43;
    int b = 29;

    int R = 0;
    int G = 205;
    int B = 140;
   
    float scale = 100;
    float d;
    float normalizedDx;
    float normalizedDy;
    int newDx;
    int newDy;
    POINT poss;
    INPUT input = {};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = MOUSEEVENTF_MOVE;
    float dx;
    float dy;
    float CenterX = 350;
    float CenterY = 310;
    bool run = true;
    int width = 400;
    int height = 400;

    HDC screenDC = GetDC(NULL);
    HDC memoryDC = CreateCompatibleDC(screenDC);

    HBITMAP bitmap = CreateCompatibleBitmap(
        screenDC, width, height
    );

    HBITMAP oldBitmap = (HBITMAP)SelectObject(
        memoryDC, bitmap
    );

    cv::Mat frame(height, width, CV_8UC3);
    cv::Mat mask;

    BITMAPINFO bi = {};

    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = width;
    bi.bmiHeader.biHeight = -height;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 24;
    bi.bmiHeader.biCompression = BI_RGB;
    //---------
    std::cout << "Defult On Ralsei??" << std::endl;
    std::cin >> yep;
    if (yep == 0) {
        std::cout << "Please Enter the minimum and maximum color: <B,G,R>" << std::endl;
        std::cin >> b >> g >> r;
        std::cout << "Maximum:" << std::endl;
        std::cin >> B >> G>> R;
    }
    std::cout << "Welcome buddy:D" << std::endl;
    //Looop!
    while (true)
    {
        if (GetAsyncKeyState('N') & 0x8000) {
            run = true;
            std::cout << "ProgramStarter";
            Sleep(100);
        }
        while (run) {

            if (GetAsyncKeyState('M') & 0x8000) {
                run = false;
                std::cout << "ProgramStopP!!!!!";
                Sleep(100);
            }
            BitBlt(
                memoryDC, 0, 0, width, height,
                screenDC, 0, 0, SRCCOPY
            );

            GetDIBits(
                memoryDC, bitmap, 0, height,
                frame.data, &bi, DIB_RGB_COLORS
            );

            // تشخیص رنگ قرمز با BGR
            cv::inRange(
                frame,
                cv::Scalar(b, g, r),
                cv::Scalar(B, G, R),
                mask
            );

            // پیدا کردن نواحی قرمز
          

            cv::findContours(
                mask,
                contours,
                cv::RETR_EXTERNAL,
                cv::CHAIN_APPROX_SIMPLE
            );

            bool redDetected = false;

            for (const auto& contour : contours)
            {
                cv::Rect box = cv::boundingRect(contour);

                if (box.area() < 100)
                    continue;

                redDetected = true;

                cv::rectangle(
                    frame,
                    box,
                    cv::Scalar(0, 255, 0),
                    2
                );
                // SetCursorPos(box.x, box.y);

                GetCursorPos(&poss);
                dx = (poss.x - (box.x + (box.width/2)));
                dy = (poss.y - (box.y + (box.height/2)));
                d = sqrt((dx * dx) + (dy * dy));
                normalizedDx = dx / d;
                normalizedDy = dy / d;
                newDx = int(normalizedDx * scale);
                newDy = int(normalizedDy * scale);
                input.mi.dx = -newDx;
                input.mi.dy = -newDy;
                if (GetAsyncKeyState(VK_LSHIFT) & 0x8000) {
                    SendInput(1, &input, sizeof(INPUT));
                }
                


                /*  GetCursorPos(&poss);
                  std::cout << "X:" << poss.x << std::endl;
                  std::cout << "Y:" << poss.y << std::endl;*/


                  /*  std::cout
                        << "Red detected! X: " << box.x
                        << " Y: " << box.y
                        << std::endl;*/
            }
            /*  if (redDetected) {
                  std::cout << "RED FOUND!\n";

              }*/

            Sleep(16);
        }
        Sleep(1000);
    }

    SelectObject(memoryDC, oldBitmap);

    DeleteObject(bitmap);
    DeleteDC(memoryDC);
    ReleaseDC(NULL, screenDC);

    return 0;
}