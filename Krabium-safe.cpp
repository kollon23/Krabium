#include <windows.h>
#include <ctime>
#include <cmath>
#include <mmsystem.h>

#pragma comment(lib, "winmm.lib")

// Улучшенная функция обновления: чистит экран и форсит панель задач
void ForceSystemUpdate() {
    InvalidateRect(NULL, NULL, TRUE);
    // Пинаем проводник, чтобы панель задач пришла в себя
    SendMessage(HWND_BROADCAST, WM_SETTINGCHANGE, 0, 0);
    RedrawWindow(NULL, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
}

int main() {
    // Скрываем консоль
    ShowWindow(GetConsoleWindow(), SW_HIDE);

    int w = GetSystemMetrics(SM_CXSCREEN), h = GetSystemMetrics(SM_CYSCREEN);
    HDC hdc;
    HICON icons[4] = { LoadIcon(NULL, IDI_ERROR), LoadIcon(NULL, IDI_WARNING), LoadIcon(NULL, IDI_QUESTION), LoadIcon(NULL, IDI_INFORMATION) };
    srand((unsigned int)time(0));

    int lineCount = 0;
    int colorIdx = 0;
    COLORREF rainbow[] = {
        RGB(255,0,0), RGB(255,127,0), RGB(255,255,0), RGB(0,255,0),
        RGB(0,255,255), RGB(0,0,255), RGB(139,0,211), RGB(255,20,147)
    };

    // Переменные для шаров
    int ballX = 100, ballY = 100, dx = 15, dy = 15, ballSize = 120;
    int b1x = 200, b1y = 200, b1dx = 20, b1dy = 20;
    int b2x = 600, b2y = 400, b2dx = -25, b2dy = 18;
    int smallBallSize = 60;
    float angle = 0;

    // ПРЕДУПРЕЖДЕНИЯ (ОБЕ С ИКОНКОЙ WARNING)
    if (MessageBoxW(NULL, L"This program is safe! Epilepsy warning!\nRun?", L"Warning", MB_YESNO | MB_ICONWARNING | MB_TOPMOST) == IDNO) return 0;
    if (MessageBoxW(NULL, L"THIS IS A FINAL WARNING! ARE YOU SURE YOU WANT TO RUN THIS?", L"FINAL WARNING", MB_YESNO | MB_ICONWARNING | MB_TOPMOST) == IDNO) return 0;

    for (int stage = 1; stage <= 12; stage++) {
        wchar_t soundName[32];
        wsprintfW(soundName, L"sound%d.wav", stage);
        PlaySoundW(soundName, NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);

        time_t start = time(0);
        while (difftime(time(0), start) < 20) {
            hdc = GetDC(NULL);

            switch (stage) {
            case 1: BitBlt(hdc, rand() % 10 - 5, rand() % 10 - 5, w, h, hdc, 0, 0, SRCCOPY); break;
            case 2:
                SetTextColor(hdc, RGB(255, 0, 0));
                SetBkMode(hdc, TRANSPARENT);
                TextOutW(hdc, rand() % w, rand() % h, L"SYSTEM FAILURE", 14);
                BitBlt(hdc, 0, 5, w, h, hdc, 0, 0, SRCCOPY);
                break;
            case 3: BitBlt(hdc, rand() % 61 - 30, rand() % h, w, 40, hdc, 0, rand() % h, SRCCOPY); break;
            case 4: {
                HPEN hPen = CreatePen(PS_SOLID, 5, rainbow[colorIdx]);
                SelectObject(hdc, hPen);
                POINT p[4] = { {0, 0}, {rand() % w, rand() % h}, {rand() % w, rand() % h}, {rand() % w, rand() % h} };
                PolyBezier(hdc, p, 4);
                if (++lineCount >= 50) { lineCount = 0; colorIdx = (colorIdx + 1) % 8; }
                DeleteObject(hPen);
            } break;
            case 5: BitBlt(hdc, rand() % w, rand() % h, 200, 200, hdc, rand() % w, rand() % h, SRCCOPY); break;
            case 6: {
                angle += 0.2f; POINT p[3];
                p[0].x = w / 2 + cos(angle) * w / 2.2; p[0].y = h / 2 + sin(angle) * h / 2.2;
                p[1].x = w / 2 + cos(angle + 1.5) * w / 2.2; p[1].y = h / 2 + sin(angle + 1.5) * h / 2.2;
                p[2].x = w / 2 + cos(angle + 3.0) * w / 2.2; p[2].y = h / 2 + sin(angle + 3.0) * h / 2.2;
                PlgBlt(hdc, p, hdc, 0, 0, w, h, NULL, 0, 0);
            } break;
            case 7: {
                StretchBlt(hdc, 10, 10, w - 20, h - 20, hdc, 0, 0, w, h, SRCCOPY);
                ballX += dx; ballY += dy;
                if (ballX <= 0 || ballX + ballSize >= w) dx = -dx;
                if (ballY <= 0 || ballY + ballSize >= h) dy = -dy;
                HBRUSH hb = CreateSolidBrush(RGB(255, 0, 0)); SelectObject(hdc, hb);
                Ellipse(hdc, ballX, ballY, ballX + ballSize, ballY + ballSize);
                DeleteObject(hb);
            } break;
            case 8: BitBlt(hdc, rand() % 11 - 5, rand() % 11 - 5, w, h, hdc, 0, 0, NOTSRCCOPY); break;
            case 9: {
                StretchBlt(hdc, -10, -10, w + 20, h + 20, hdc, 0, 0, w, h, SRCCOPY);
                HPEN hPen = CreatePen(PS_SOLID, 5, RGB(rand() % 256, rand() % 256, rand() % 256));
                SelectObject(hdc, hPen);
                POINT p[4] = { {0, 0}, {rand() % w, rand() % h}, {rand() % w, rand() % h}, {rand() % w, rand() % h} };
                PolyBezier(hdc, p, 4);
                DeleteObject(hPen);
            } break;
            case 10: {
                POINT plg[3] = { {rand() % 100, rand() % 100}, {w - rand() % 100, rand() % 100}, {rand() % 100, h - rand() % 100} };
                PlgBlt(hdc, plg, hdc, 0, 0, w, h, NULL, 0, 0);
                HBRUSH hb = CreateSolidBrush(RGB(rand() % 256, rand() % 256, rand() % 256));
                SelectObject(hdc, hb); BitBlt(hdc, 0, 0, w, h, hdc, 0, 0, PATINVERT);
                DeleteObject(hb);
            } break;
            case 11: {
                HBRUSH hb = CreateSolidBrush(RGB(rand() % 256, rand() % 256, rand() % 256));
                SelectObject(hdc, hb); BitBlt(hdc, 0, 0, w, h, hdc, 0, 0, PATINVERT);
                DeleteObject(hb); BitBlt(hdc, 0, 20, w, h, hdc, 0, 0, SRCCOPY);
            } break;
            case 12: {
                HBRUSH hbg = CreateSolidBrush(RGB(rand() % 256, rand() % 256, rand() % 256));
                SelectObject(hdc, hbg); BitBlt(hdc, 0, 0, w, h, hdc, 0, 0, PATINVERT);
                DeleteObject(hbg);

                HPEN hPen12 = CreatePen(PS_SOLID, 5, rainbow[rand() % 8]);
                SelectObject(hdc, hPen12);
                POINT p12[4] = { {0, 0}, {rand() % w, rand() % h}, {rand() % w, rand() % h}, {rand() % w, rand() % h} };
                PolyBezier(hdc, p12, 4);
                DeleteObject(hPen12);

                b1x += b1dx; b1y += b1dy;
                if (b1x <= 0 || b1x + smallBallSize >= w) b1dx = -b1dx;
                if (b1y <= 0 || b1y + smallBallSize >= h) b1dy = -b1dy;
                HBRUSH hb1 = CreateSolidBrush(RGB(255, 0, 255)); SelectObject(hdc, hb1);
                Ellipse(hdc, b1x, b1y, b1x + smallBallSize, b1y + smallBallSize);
                DeleteObject(hb1);

                b2x += b2dx; b2y += b2dy;
                if (b2x <= 0 || b2x + smallBallSize >= w) b2dx = -b2dx;
                if (b2y <= 0 || b2y + smallBallSize >= h) b2dy = -b2dy;
                HBRUSH hb2 = CreateSolidBrush(RGB(0, 255, 255)); SelectObject(hdc, hb2);
                Ellipse(hdc, b2x, b2y, b2x + smallBallSize, b2y + smallBallSize);
                DeleteObject(hb2);
            } break;
            }

            POINT cur; GetCursorPos(&cur);
            DrawIcon(hdc, cur.x + rand() % 60 - 30, cur.y + rand() % 60 - 30, icons[rand() % 4]);

            ReleaseDC(NULL, hdc);
            Sleep(10);
        }
        PlaySoundW(NULL, 0, 0);
        ForceSystemUpdate();
        Sleep(200);
    }
    return 0;
}