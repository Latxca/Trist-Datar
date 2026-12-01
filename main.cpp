#define UNICODE
#define _UNICODE

#include <windows.h>
#include <commctrl.h>
#include <lm.h>
#include <sddl.h>
#include <string>
#include <vector>

#pragma comment(lib, "Comctl32.lib")
#pragma comment(lib, "Netapi32.lib")
#pragma comment(lib, "Advapi32.lib")

namespace {
constexpr int ID_RUN = 1001;
constexpr int ID_ADD = 1002;
constexpr int ID_TIMER = 1003;
constexpr int ID_STATUS = 1004;
constexpr int ID_PROGRESS = 1005;

HWND g_status = nullptr;
HWND g_progress = nullptr;
HWND g_runButton = nullptr;
HWND g_addButton = nullptr;
int g_progressValue = 0;
int g_demoCount = 3;

std::wstring CurrentUser() {
    wchar_t buffer[256]{};
    DWORD length = static_cast<DWORD>(sizeof(buffer) / sizeof(buffer[0]));
    return GetUserNameW(buffer, &length) ? std::wstring(buffer) : L"Unknown user";
}

bool IsAdministrator() {
    BOOL isAdmin = FALSE;
    PSID administrators = nullptr;
    SID_IDENTIFIER_AUTHORITY authority = SECURITY_NT_AUTHORITY;
    if (AllocateAndInitializeSid(&authority, 2, SECURITY_BUILTIN_DOMAIN_RID,
        DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &administrators)) {
        CheckTokenMembership(nullptr, administrators, &isAdmin);
        FreeSid(administrators);
    }
    return isAdmin == TRUE;
}

std::wstring DomainStatus() {
    LPWSTR name = nullptr;
    NETSETUP_JOIN_STATUS status = NetSetupUnknownStatus;
    const NET_API_STATUS result = NetGetJoinInformation(nullptr, &name, &status);
    std::wstring text;
    if (result == NERR_Success) {
        if (status == NetSetupDomainName) {
            text = L"Domain joined: ";
        } else {
            text = L"Workgroup / not domain joined";
        }
        if (name && status == NetSetupDomainName) {
            text += name;
        }
    } else {
        text = L"Unable to read domain membership";
    }
    if (name) NetApiBufferFree(name);
    return text;
}

void SetStatus(const std::wstring& message) {
    SetWindowTextW(g_status, message.c_str());
}

HWND AddLabel(HWND parent, const wchar_t* text, int x, int y, int width, int height, int fontSize = 16) {
    HWND label = CreateWindowW(L"STATIC", text, WS_CHILD | WS_VISIBLE, x, y, width, height, parent, nullptr, nullptr, nullptr);
    HFONT font = CreateFontW(fontSize, 0, 0, 0, fontSize >= 20 ? FW_BOLD : FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    SendMessageW(label, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    return label;
}

HWND AddButton(HWND parent, const wchar_t* text, int id, int x, int y, int width, int height) {
    return CreateWindowW(L"BUTTON", text, WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, x, y, width, height,
        parent, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
}

void UpdateProgress(HWND window) {
    g_progressValue += 10;
    SendMessageW(g_progress, PBM_SETPOS, g_progressValue, 0);
    if (g_progressValue >= 100) {
        KillTimer(window, ID_TIMER);
        EnableWindow(g_runButton, TRUE);
        EnableWindow(g_addButton, TRUE);
        SetStatus(L"Simulation complete — no filesystem access was performed.");
    } else {
        SetStatus(L"Simulating zero-fill verification in memory…");
    }
}

LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE: {
        AddLabel(window, L"TD", 32, 28, 60, 42, 28);
        AddLabel(window, L"Aaron Sumler presents", 105, 27, 300, 20, 13);
        AddLabel(window, L"Trist Datar", 105, 48, 300, 34, 24);
        AddLabel(window, L"OWNER-ONLY SECURITY PREFLIGHT · VERSION 1.2", 32, 105, 560, 22, 14);
        AddLabel(window, L"This native prototype checks the current Windows account, administrator status, and domain membership. It does not delete or overwrite files.", 32, 132, 690, 42, 14);

        const std::wstring user = L"Current Windows user: " + CurrentUser();
        AddLabel(window, user.c_str(), 32, 200, 680, 25, 15);
        const std::wstring admin = std::wstring(L"Administrator privileges: ") + (IsAdministrator() ? L"YES" : L"NO");
        AddLabel(window, admin.c_str(), 32, 230, 680, 25, 15);
        const std::wstring domain = L"Device membership: " + DomainStatus();
        AddLabel(window, domain.c_str(), 32, 260, 680, 25, 15);

        AddLabel(window, L"Demo review queue", 32, 315, 300, 28, 20);
        HWND items = CreateWindowW(L"LISTBOX", nullptr, WS_CHILD | WS_VISIBLE | WS_BORDER | LBS_NOINTEGRALHEIGHT,
            32, 350, 680, 105, window, nullptr, nullptr, nullptr);
        SendMessageW(items, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Quarterly export — demo.csv     2.4 MB     Ready"));
        SendMessageW(items, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Archive sample — demo.zip     18.7 MB     Ready"));
        SendMessageW(items, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Customer record — demo.json     840 KB     Ready"));

        g_addButton = AddButton(window, L"Add demo item", ID_ADD, 32, 480, 150, 36);
        g_runButton = AddButton(window, L"Run safe simulation", ID_RUN, 560, 480, 152, 36);
        g_progress = CreateWindowExW(0, PROGRESS_CLASSW, nullptr, WS_CHILD | WS_VISIBLE, 32, 540, 680, 12,
            window, reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_PROGRESS)), nullptr, nullptr);
        SendMessageW(g_progress, PBM_SETRANGE, 0, MAKELPARAM(0, 100));
        g_status = AddLabel(window, L"Ready — simulation records only", 32, 565, 680, 25, 14);
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == ID_RUN) {
            g_progressValue = 0;
            SendMessageW(g_progress, PBM_SETPOS, 0, 0);
            EnableWindow(g_runButton, FALSE);
            EnableWindow(g_addButton, FALSE);
            SetTimer(window, ID_TIMER, 120, nullptr);
            return 0;
        }
        if (LOWORD(wParam) == ID_ADD) {
            ++g_demoCount;
            SetStatus(L"Added an in-memory demo item. No file was created.");
            return 0;
        }
        break;
    case WM_TIMER:
        if (wParam == ID_TIMER) UpdateProgress(window);
        return 0;
    case WM_DESTROY:
        KillTimer(window, ID_TIMER);
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(window, message, wParam, lParam);
    }
    return 0;
}
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand) {
    INITCOMMONCONTROLSEX controls{ sizeof(INITCOMMONCONTROLSEX), ICC_PROGRESS_CLASS };
    InitCommonControlsEx(&controls);

    const wchar_t className[] = L"TristDatarWindow";
    WNDCLASSW windowClass{};
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    windowClass.lpszClassName = className;
    RegisterClassW(&windowClass);

    HWND window = CreateWindowExW(0, className, L"Trist Datar 1.2 — by Aaron Sumler",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 770, 660, nullptr, nullptr, instance, nullptr);
    if (!window) return 1;

    ShowWindow(window, showCommand);
    UpdateWindow(window);
    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
}
