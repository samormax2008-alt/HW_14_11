#include <windows.h>
#include <string>
#include <sstream>

#define ID_DISPLAY 100

#define ID_0 200
#define ID_1 201
#define ID_2 202
#define ID_3 203
#define ID_4 204
#define ID_5 205
#define ID_6 206
#define ID_7 207
#define ID_8 208
#define ID_9 209

#define ID_PLUS 300
#define ID_MINUS 301
#define ID_MULTIPLY 302
#define ID_DIVIDE 303
#define ID_EQUAL 304
#define ID_CLEAR 305

HWND hDisplay;

double firstNumber = 0;
char operation = '\0';
bool newNumber = true;

void AddNumber(char number)
{
    char buffer[256];
    GetWindowTextA(hDisplay, buffer, 256);

    std::string text = buffer;

    if (newNumber)
    {
        text = "";
        newNumber = false;
    }

    text += number;

    SetWindowTextA(hDisplay, text.c_str());
}

void SetOperation(char op)
{
    char buffer[256];
    GetWindowTextA(hDisplay, buffer, 256);

    firstNumber = atof(buffer);
    operation = op;
    newNumber = true;
}

void Calculate()
{
    char buffer[256];
    GetWindowTextA(hDisplay, buffer, 256);

    double secondNumber = atof(buffer);
    double result = 0;

    switch (operation)
    {
    case '+':
        result = firstNumber + secondNumber;
        break;

    case '-':
        result = firstNumber - secondNumber;
        break;

    case '*':
        result = firstNumber * secondNumber;
        break;

    case '/':
        if (secondNumber == 0)
        {
            SetWindowTextA(hDisplay, "Error: division by zero");
            newNumber = true;
            return;
        }

        result = firstNumber / secondNumber;
        break;
    }

    std::ostringstream stream;
    stream << result;

    SetWindowTextA(hDisplay, stream.str().c_str());

    newNumber = true;
    operation = '\0';
}

LRESULT CALLBACK WindowProcedure(
    HWND hwnd,
    UINT msg,
    WPARAM wp,
    LPARAM lp)
{
    switch (msg)
    {
    case WM_CREATE:
    {
        hDisplay = CreateWindowA(
            "EDIT", "0",
            WS_CHILD | WS_VISIBLE | WS_BORDER |
            ES_RIGHT | ES_AUTOHSCROLL,
            20, 20, 240, 35,
            hwnd, (HMENU)ID_DISPLAY,
            NULL, NULL);

        const char* buttons[] =
        {
            "7", "8", "9", "/",
            "4", "5", "6", "*",
            "1", "2", "3", "-",
            "0", "C", "=", "+"
        };

        int ids[] =
        {
            ID_7, ID_8, ID_9, ID_DIVIDE,
            ID_4, ID_5, ID_6, ID_MULTIPLY,
            ID_1, ID_2, ID_3, ID_MINUS,
            ID_0, ID_CLEAR, ID_EQUAL, ID_PLUS
        };

        for (int i = 0; i < 16; i++)
        {
            int x = 20 + (i % 4) * 60;
            int y = 70 + (i / 4) * 50;

            CreateWindowA(
                "BUTTON",
                buttons[i],
                WS_CHILD | WS_VISIBLE,
                x, y, 55, 40,
                hwnd,
                (HMENU)ids[i],
                NULL, NULL);
        }

        break;
    }

    case WM_COMMAND:
    {
        int id = LOWORD(wp);

        if (id >= ID_0 && id <= ID_9)
        {
            AddNumber('0' + (id - ID_0));
        }
        else
        {
            switch (id)
            {
            case ID_PLUS:
                SetOperation('+');
                break;

            case ID_MINUS:
                SetOperation('-');
                break;

            case ID_MULTIPLY:
                SetOperation('*');
                break;

            case ID_DIVIDE:
                SetOperation('/');
                break;

            case ID_EQUAL:
                Calculate();
                break;

            case ID_CLEAR:
                SetWindowTextA(hDisplay, "0");
                firstNumber = 0;
                operation = '\0';
                newNumber = true;
                break;
            }
        }

        break;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcA(hwnd, msg, wp, lp);
    }

    return 0;
}

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow)
{
    (void)hPrevInstance;
    (void)lpCmdLine;

    WNDCLASSA wc = {};

    wc.lpfnWndProc = WindowProcedure;
    wc.hInstance = hInstance;
    wc.lpszClassName = "CalculatorWindow";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA(
        "CalculatorWindow",
        "C++ Calculator",
        WS_OVERLAPPEDWINDOW,
        500, 200, 300, 330,
        NULL, NULL, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {};

    while (GetMessageA(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    return 0;
}