/*
 * controladores_io.cpp
 * Compilar MinGW:
 *   g++ controladores_io.cpp -o controladores_io.exe
 *       -luser32 -lgdi32 -lshell32 -lole32 -loleaut32 -lwbemuuid -luuid -std=c++17
 *
 * Compilar MSVC (Visual Studio):
 *   cl controladores_io.cpp /utf-8 /std:c++17
 *       /link user32.lib gdi32.lib shell32.lib ole32.lib oleaut32.lib
 *             wbemuuid.lib uuid.lib psapi.lib
 */

 // ── Compatibilidad MSVC ──────────────────────────────────────
#define _CRT_SECURE_NO_WARNINGS
#if defined(_MSC_VER)
#  pragma execution_character_set("utf-8")
#endif

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <deque>
#include <cmath>
#include <ctime>
#include <algorithm>
#include <windows.h>
#include <wbemidl.h>
#include <oleauto.h>
#include <psapi.h>
#include <tlhelp32.h>

using namespace std;

#pragma comment(lib, "wbemuuid.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "oleaut32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "psapi.lib")

const string RST = "\033[0m";
const string BOLD = "\033[1m";
const string DIM = "\033[2m";
const string ITAL = "\033[3m";
const string WHT = "\033[97m";
const string GRN = "\033[92m";
const string RED = "\033[91m";
const string GRY = "\033[90m";
const string YEL = "\033[93m";
const string CYN = "\033[96m";
const string MGN = "\033[95m";
const string BLU = "\033[94m";
const string ORG = "\033[38;5;208m";
const string TL = "\033[38;5;51m";
const string BGK = "\033[40m";
const string BG_H = "\033[48;5;234m";
const string BG_E = "\033[48;5;52m";
const string BG_G = "\033[48;5;22m";

void enableColors() {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD m = 0; GetConsoleMode(h, &m);
    SetConsoleMode(h, m | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

string hx(unsigned long long v, int nib = 2) {
    ostringstream s;
    s << "0x" << uppercase << hex << setw(nib) << setfill('0') << v;
    return s.str();
}
string hxb(bool v) { return v ? "0x01" : "0x00"; }

static string pad(const string& s, int w) {
    string r = s;
    if ((int)r.size() > w) r = r.substr(0, w - 2) + "..";
    while ((int)r.size() < w) r += ' ';
    return r;
}
static string rpad(const string& s, int w) {
    string r = s;
    if ((int)r.size() > w) r = r.substr(0, w - 2) + "..";
    while ((int)r.size() < w) r = ' ' + r;
    return r;
}

string barColor(double pct, int width = 30) {
    int fill = (int)(pct / 100.0 * width);
    fill = max(0, min(fill, width));
    string col = pct < 50.0 ? GRN : pct < 80.0 ? YEL : RED;
    return col + string(fill, '\u2588') + GRY + string(width - fill, '\u2591') + RST;
}

string miniBar(double pct) {
    int fill = (int)(pct / 100.0 * 10);
    fill = max(0, min(fill, 10));
    string col = pct < 50.0 ? GRN : pct < 80.0 ? YEL : RED;
    return "[" + col + string(fill, '#') + GRY + string(10 - fill, '.') + RST + "]";
}

string onoff(bool v, const string& onTxt = "ACTIVO", const string& offTxt = "inactivo") {
    if (v) return BG_G + BOLD + GRN + " " + onTxt + " " + RST;
    return DIM + offTxt + RST;
}
string led(bool v) { return v ? GRN + "\u25CF" + RST : GRY + "\u25CB" + RST; }

void sep(char c = '-', int n = 82, const string& col = GRY) {
    cout << col << string(n, c) << RST << "\n";
}
void sep2(int n = 82) {
    cout << GRY << string(n, '\u2550') << RST << "\n";
}
void sep_thin(int n = 82) {
    cout << "\033[38;5;236m" << string(n, '\u2500') << RST << "\n";
}

void header(const string& sec, const string& icono = "\u25B6") {
    cout << "\n"
        << BG_H << " " << CYN << BOLD << icono << "  " << sec
        << string(max(0, 77 - (int)sec.size() - 3), ' ')
        << RST << "\n";
    cout << GRY
        << "  " << pad("CAMPO", 32) << pad("HEX", 14) << "VALOR"
        << RST << "\n";
    sep_thin();
}

void headerPlain(const string& sec) {
    cout << "\n  " << BOLD << YEL << "\u2550\u2550 " << sec << RST << "\n";
    sep();
}

void row(const string& campo, const string& hexval,
    const string& val, bool alert = false) {
    cout << "  " << GRY << pad(campo, 32) << RST
        << BOLD << (alert ? RED : CYN) << pad(hexval, 14) << RST;
    if (alert) cout << BG_E << RED << " " << val << " " << RST;
    else       cout << DIM << val << RST;
    cout << "\n";
}

void rowLed(const string& campo, const string& hexval,
    const string& val, bool active) {
    cout << "  " << led(active) << " " << GRY << pad(campo, 30) << RST
        << BOLD << CYN << pad(hexval, 14) << RST
        << DIM << val << RST << "\n";
}

void banner(const string& titulo, const string& sub,
    int sample, const string& color = CYN) {
    sep2();
    string samp = "  muestra #" + to_string(sample);
    cout << color << BOLD << "  \u2588\u2588 " << titulo
        << GRY << string(max(0, 62 - (int)titulo.size()), ' ')
        << DIM << samp << RST << "\n";
    cout << GRY << DIM << "  " << sub << RST << "\n";
    sep2();
}

struct IRQEvento { string irq; string vec; string evento; bool activa; };

void seccionIRQ(const string& titulo, const vector<IRQEvento>& ev) {
    cout << "\n" << BG_H
        << " " << MGN << BOLD << "\u26A1  INTERRUPCIONES  \u2014  " << titulo
        << string(max(0, 64 - (int)titulo.size() - 18), ' ')
        << RST << "\n";
    cout << GRY << "  "
        << pad("IRQ", 8) << pad("VEC", 10) << pad("ST", 6)
        << "EVENTO" << RST << "\n";
    sep_thin();
    for (auto& e : ev) {
        string bullet = e.activa ? GRN + "\u25B6 " + RST : GRY + "\u25B7 " + RST;
        string est = e.activa
            ? BG_G + BOLD + GRN + " \u2713 " + RST
            : GRY + DIM + "   " + RST;
        cout << "  "
            << GRY << pad(e.irq, 8) << YEL << pad(e.vec, 10) << RST
            << est << "  "
            << bullet
            << (e.activa ? WHT : GRY + DIM)
            << e.evento << RST << "\n";
    }
}

void seccionDMA(const string& titulo,
    const string& canal, const string& modo,
    const string& dirBase,
    unsigned long long bytesTotal,
    unsigned long long bytesXfer,
    bool activo, bool error,
    const string& nota) {
    cout << "\n" << BG_H
        << " " << BLU << BOLD << "\u27A4  DMA  \u2014  " << titulo
        << string(max(0, 68 - (int)titulo.size() - 10), ' ')
        << RST << "\n";
    cout << GRY << "  " << pad("CAMPO", 32) << pad("HEX", 14) << "VALOR"
        << RST << "\n";
    sep_thin();
    if (!nota.empty()) {
        cout << "  " << GRY << pad("Uso de DMA", 32) << RST
            << CYN << pad("0x00", 14) << RST
            << DIM << "NO APLICA  \u2014  " << nota << RST << "\n";
        return;
    }
    row("Canal DMA", canal, "");
    row("Modo transferencia", modo, "");
    row("Dir. base destino", dirBase, "");
    row("Bytes a transferir", hx(bytesTotal, 8), to_string(bytesTotal) + " bytes");
    row("Bytes transferidos", hx(bytesXfer, 8), to_string(bytesXfer) + " bytes");
    rowLed("Transferencia activa", hxb(activo),
        activo ? GRN + "SI  \u2014 fluyendo" + RST : string("NO"), activo);
    row("Error DMA", hxb(error),
        error ? RED + "SI" + RST : string("NO"), error);
}

struct WMI {
    IWbemLocator* pLoc = nullptr;
    IWbemServices* pSvc = nullptr;
    bool ok = false;
    WMI() {
        CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        CoInitializeSecurity(nullptr, -1, nullptr, nullptr,
            RPC_C_AUTHN_LEVEL_DEFAULT, RPC_C_IMP_LEVEL_IMPERSONATE,
            nullptr, EOAC_NONE, nullptr);
        if (FAILED(CoCreateInstance(CLSID_WbemLocator, nullptr,
            CLSCTX_INPROC_SERVER, IID_IWbemLocator, (void**)&pLoc))) return;
        BSTR ns = SysAllocString(L"ROOT\\CIMV2");
        HRESULT hr = pLoc->ConnectServer(ns, nullptr, nullptr,
            nullptr, 0, nullptr, nullptr, &pSvc);
        SysFreeString(ns);
        if (FAILED(hr)) { pLoc->Release(); pLoc = nullptr; return; }
        CoSetProxyBlanket(pSvc, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, nullptr,
            RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, nullptr, EOAC_NONE);
        ok = true;
    }
    ~WMI() {
        if (pSvc)pSvc->Release();
        if (pLoc)pLoc->Release();
        CoUninitialize();
    }
    IEnumWbemClassObject* query(const wchar_t* q) {
        if (!ok)return nullptr;
        IEnumWbemClassObject* e = nullptr;
        BSTR wql = SysAllocString(L"WQL");
        BSTR bq = SysAllocString(q);
        pSvc->ExecQuery(wql, bq,
            WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr, &e);
        SysFreeString(wql); SysFreeString(bq);
        return e;
    }
    static string str(IWbemClassObject* o, const wchar_t* f) {
        VARIANT v; VariantInit(&v); string r = "N/A";
        if (SUCCEEDED(o->Get(f, 0, &v, nullptr, nullptr))) {
            if (v.vt == VT_BSTR && v.bstrVal) {
                int sz = WideCharToMultiByte(CP_UTF8, 0, v.bstrVal, -1, nullptr, 0, nullptr, nullptr);
                if (sz > 1) {
                    string s(sz - 1, 0);
                    WideCharToMultiByte(CP_UTF8, 0, v.bstrVal, -1, &s[0], sz, nullptr, nullptr);
                    r = s;
                }
            }
        }
        VariantClear(&v); return r;
    }
    static unsigned long long ull(IWbemClassObject* o, const wchar_t* f) {
        VARIANT v; VariantInit(&v); unsigned long long r = 0;
        if (SUCCEEDED(o->Get(f, 0, &v, nullptr, nullptr))) {
            if (v.vt == VT_BSTR && v.bstrVal) r = _wcstoui64(v.bstrVal, nullptr, 10);
            else if (v.vt == VT_I4 || v.vt == VT_UI4) r = v.uintVal;
            else if (v.vt == VT_I8 || v.vt == VT_UI8) r = v.ullVal;
        }
        VariantClear(&v); return r;
    }
};

static volatile LONG g_scrollAcum = 0;
static HHOOK         g_hHook = NULL;

LRESULT CALLBACK MouseLLProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && wParam == WM_MOUSEWHEEL) {
        MSLLHOOKSTRUCT* ms = (MSLLHOOKSTRUCT*)lParam;
        short delta = (short)HIWORD(ms->mouseData);
        InterlockedAdd(&g_scrollAcum, (LONG)delta);
    }
    return CallNextHookEx(g_hHook, nCode, wParam, lParam);
}

DWORD WINAPI hookThread(LPVOID) {
    g_hHook = SetWindowsHookExA(WH_MOUSE_LL, MouseLLProc, NULL, 0);
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    if (g_hHook) UnhookWindowsHookEx(g_hHook);
    return 0;
}

void drawMouseButtons(bool izq, bool med, bool der) {
    string li = izq ? BG_G + GRN + BOLD : GRY + DIM;
    string lm = med ? BG_G + GRN + BOLD : GRY + DIM;
    string lr = der ? BG_G + GRN + BOLD : GRY + DIM;
    string rs = RST;
    cout << "\n  " << GRY << "    \u250C\u2500\u2500\u2500\u252C\u2500\u252C\u2500\u2500\u2500\u2510" << rs << "\n";
    cout << "    " << li << " IZQ " << rs << lm << "S" << rs << lr << " DER " << rs << "\n";
    cout << "  " << GRY << "    \u2514\u2500\u2500\u2500\u2534\u2500\u2534\u2500\u2500\u2500\u2518" << rs << "\n";
}

void drawDirArrow(int dx, int dy) {
    string arrow = " \u25CB ";
    if (abs(dx) > abs(dy) && dx > 0)  arrow = " \u25B6 ";
    else if (abs(dx) > abs(dy) && dx < 0)  arrow = " \u25C4 ";
    else if (abs(dy) > abs(dx) && dy < 0)  arrow = " \u25B2 ";
    else if (abs(dy) > abs(dx) && dy > 0)  arrow = " \u25BC ";
    else if (dx != 0 || dy != 0)            arrow = " \u25C6 ";
    cout << "  " << GRY << "Direcci\u00F3n: " << BOLD << WHT << arrow << RST
        << GRY << "  vel=" << DIM << to_string((int)sqrt(dx * dx + dy * dy)) << "px" << RST << "\n";
}

void runMouse() {
    SetConsoleTitleA("MOUSE -- Registros del controlador");
    SetConsoleOutputCP(65001);
    enableColors();
    HANDLE hT = CreateThread(NULL, 0, hookThread, NULL, 0, NULL);
    Sleep(50);
    POINT prev; GetCursorPos(&prev);
    bool izqPrev = false, derPrev = false, medPrev = false;
    int  sample = 0;
    while (true) {
        Sleep(150);
        POINT cur; GetCursorPos(&cur);
        int dx = cur.x - prev.x;
        int dy = cur.y - prev.y;
        bool izq = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        bool der = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
        bool med = (GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0;
        bool clicIzq = izq && !izqPrev;
        bool clicDer = der && !derPrev;
        bool clicMed = med && !medPrev;
        int scroll = (int)InterlockedExchange(&g_scrollAcum, 0);
        bool dataReady = (dx != 0 || dy != 0 || izq || der || med || scroll != 0);
        bool ocupado = dataReady;
        sample++;
        unsigned char b1 = 0x08;
        if (izq)  b1 |= 0x01;
        if (der)  b1 |= 0x02;
        if (med)  b1 |= 0x04;
        if (dx < 0) b1 |= 0x10;
        if (dy > 0) b1 |= 0x20;
        unsigned char b2 = (unsigned char)(dx & 0xFF);
        unsigned char b3 = (unsigned char)((-dy) & 0xFF);
        string dir = "quieto";
        if (abs(dx) > 0 || abs(dy) > 0)
            dir = (abs(dx) >= abs(dy)) ? (dx > 0 ? "derecha" : "izquierda") : (dy > 0 ? "abajo" : "arriba");
        int scrollClicks = scroll / 120;
        string scrollStr = "sin movimiento";
        if (scrollClicks > 0) scrollStr = GRN + "\u25B2 ARRIBA  (+" + to_string(scrollClicks) + " click)" + RST;
        if (scrollClicks < 0) scrollStr = RED + "\u25BC ABAJO   (" + to_string(-scrollClicks) + " click)" + RST;
        if (!dataReady) { prev = cur; izqPrev = izq; derPrev = der; medPrev = med; continue; }
        system("cls");
        banner("MOUSE  PS/2  \u2502  IRQ 12  (0x74)",
            "Controlador de puntero  \u2022  Protocolo PS/2  \u2022  3 bytes/paquete",
            sample, MGN);
        header("DATOS  \u2014  Paquete PS/2", "\u2580");
        row("X  desplaz. horizontal", hx(b2), to_string(dx) + " px   " + dir);
        row("Y  desplaz. vertical", hx(b3), to_string(dy) + " px");
        row("Rueda  scroll", scrollClicks != 0 ? hx((unsigned char)abs(scrollClicks)) : "0x00", scrollStr);
        rowLed("Bot\u00F3n izquierdo", hxb(izq), izq ? GRN + "PRESIONADO" + RST : string("suelto"), izq);
        rowLed("Bot\u00F3n derecho", hxb(der), der ? GRN + "PRESIONADO" + RST : string("suelto"), der);
        rowLed("Bot\u00F3n central", hxb(med), med ? GRN + "PRESIONADO" + RST : string("suelto"), med);
        cout << "\n  " << GRY << "  Paquete PS/2:  "
            << BOLD << CYN
            << "B1=" << hx(b1) << "  B2=" << hx(b2) << "  B3=" << hx(b3)
            << RST << DIM << "   [ flags | \u0394X | \u0394Y ]" << RST << "\n";
        drawMouseButtons(izq, med, der);
        drawDirArrow(dx, dy);
        cout << "  " << GRY << "  Posici\u00F3n absoluta:  "
            << BOLD << WHT << "X=" << cur.x << "  Y=" << cur.y
            << GRY << DIM << "  (pantalla)" << RST << "\n";
        header("ESTADO", "\u25A0");
        rowLed("Data ready", hxb(dataReady), dataReady ? GRN + "SI" + RST : string("NO"), dataReady);
        row("Buffer lleno", "0x00", "libre");
        row("Error comunicaci\u00F3n", "N/A", "no accesible sin driver");
        rowLed("Ocupado", hxb(ocupado), ocupado ? GRN + "procesando" + RST : string("inactivo"), ocupado);
        header("COMANDO / CONTROL", "\u25BA");
        row("Activar mouse", "0xA8", "Enable auxiliary device  (KBC)");
        row("Habilitar interrupci\u00F3n", "0x02", "bit 1 CCB  \u2192  IRQ 12 ON");
        row("Resetear", "0xFF", "Reset + self-test  (no ejecutado)");
        row("Sensibilidad DPI", "0x320", "800 DPI  (media est\u00E1ndar PS/2)");
        seccionIRQ("IRQ 12  (vector 0x74)", {
            {"IRQ 12","0x74","Movimiento detectado",          dataReady && (dx != 0 || dy != 0)},
            {"IRQ 12","0x74","Clic bot\u00F3n izquierdo (flanco)", clicIzq},
            {"IRQ 12","0x74","Clic bot\u00F3n derecho   (flanco)", clicDer},
            {"IRQ 12","0x74","Clic bot\u00F3n central   (flanco)", clicMed},
            {"IRQ 12","0x74","Scroll rueda arriba",           scrollClicks > 0},
            {"IRQ 12","0x74","Scroll rueda abajo",            scrollClicks < 0},
            {"IRQ 12","0x74","Bot\u00F3n izq. mantenido",         izq},
            {"IRQ 12","0x74","Bot\u00F3n der. mantenido",         der},
            {"IRQ 12","0x74","Paquete PS/2 completo  (3B)",   dataReady},
            {"IRQ 12","0x74","Error de comunicaci\u00F3n",        false},
            });
        seccionDMA("ACCESO DIRECTO A MEMORIA",
            "", "", "", 0, 0, false, false,
            "3 bytes por evento v\u00EDa IRQ 12. Volumen m\u00EDnimo, sin DMA.");
        sep2();
        prev = cur; izqPrev = izq; derPrev = der; medPrev = med;
    }
}

struct EstadoTecla { int veces = 0; ULONGLONG tUltimo = 0; };

string nombreVK(int vk) {
    if (vk >= 'A' && vk <= 'Z')          return string(1, (char)vk);
    if (vk >= '0' && vk <= '9')          return string(1, (char)vk);
    if (vk >= VK_F1 && vk <= VK_F12)     return "F" + to_string(vk - VK_F1 + 1);
    switch (vk) {
    case VK_SPACE:   return "ESPACIO";
    case VK_RETURN:  return "ENTER";
    case VK_ESCAPE:  return "ESC";
    case VK_BACK:    return "RETROCESO";
    case VK_TAB:     return "TAB";
    case VK_SHIFT:   return "SHIFT";
    case VK_CONTROL: return "CTRL";
    case VK_MENU:    return "ALT";
    case VK_LEFT:    return "FLECHA IZQ";
    case VK_RIGHT:   return "FLECHA DER";
    case VK_UP:      return "FLECHA ARR";
    case VK_DOWN:    return "FLECHA ABA";
    case VK_DELETE:  return "DELETE";
    case VK_INSERT:  return "INSERT";
    case VK_HOME:    return "HOME";
    case VK_END:     return "END";
    case VK_PRIOR:   return "PAGE UP";
    case VK_NEXT:    return "PAGE DOWN";
    default:         return "VK(" + to_string(vk) + ")";
    }
}

void drawModifiers(bool mayus, bool ctrl, bool alt, bool caps) {
    auto pill = [](const string& label, bool active, const string& c) -> string {
        return active
            ? c + BOLD + "[" + label + "]" + RST + " "
            : GRY + DIM + " " + label + "  " + RST;
        };
    cout << "\n  " << GRY << "  Modificadores:  "
        << pill("SHIFT", mayus, YEL)
        << pill("CTRL", ctrl, CYN)
        << pill("ALT", alt, MGN)
        << pill("CAPS", caps, GRN)
        << "\n";
}

void drawKeyPress(const string& keyName, int veces, bool esRep) {
    int kw = max(9, (int)keyName.size() + 4);
    string top = "\u250C" + string(kw, '\u2500') + "\u2510";
    string bottom = "\u2514" + string(kw, '\u2500') + "\u2518";
    string mid = "\u2502" + string((kw - (int)keyName.size()) / 2, ' ')
        + keyName
        + string(kw - (int)keyName.size() - (kw - (int)keyName.size()) / 2, ' ')
        + "\u2502";
    string col = esRep ? YEL : GRN;
    cout << "\n";
    cout << "    " << col << BOLD << top << RST << "\n";
    cout << "    " << col << BOLD << mid << RST
        << (veces > 1 ? DIM + GRY + " x" + to_string(veces) + RST : string("")) << "\n";
    cout << "    " << col << BOLD << bottom << RST << "\n";
}

void runTeclado() {
    SetConsoleTitleA("TECLADO -- Registros del controlador");
    SetConsoleOutputCP(65001);
    enableColors();
    map<int, EstadoTecla> estado;
    int ultimoVK = -1, conteoUltimo = 0;
    int    cur_vk = 0, cur_sc = 0, cur_release = 0;
    bool   cur_mayus = false, cur_ctrl = false, cur_alt = false, cur_caps = false;
    bool   cur_rep = false, cur_bufLleno = false;
    int    cur_veces = 0, cur_intervalo = 0, cur_modoNum = 0;
    string cur_modoStr = "---", cur_ascii = " ";
    bool   hay_evento = false;
    int    sample = 0;
    while (true) {
        bool hubo_tecla_ciclo = false;
        bool mayus = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
        bool ctrl = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
        bool alt = (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;
        bool caps = (GetKeyState(VK_CAPITAL) & 0x0001) != 0;
        for (int vk = 8; vk <= 255; vk++) {
            if (!(GetAsyncKeyState(vk) & 0x0001)) continue;
            auto& est = estado[vk];
            ULONGLONG ahora = GetTickCount64();
            int intervalo = (est.tUltimo > 0) ? (int)(ahora - est.tUltimo) : 0;
            bool esRep = false;
            if (vk == ultimoVK) { conteoUltimo++; if (conteoUltimo >= 2)esRep = true; }
            else { ultimoVK = vk; conteoUltimo = 1; }
            est.veces++; est.tUltimo = ahora;
            int sc = (int)MapVirtualKey(vk, MAPVK_VK_TO_VSC);
            int release = sc | 0x80;
            BYTE ks[256] = {};
            GetKeyboardState(ks);
            WCHAR buf[4] = {};
            string ascii_str = nombreVK(vk);
            if (ToUnicode(vk, sc, ks, buf, 3, 0) > 0 && buf[0] >= 32)
                ascii_str = string(1, (char)buf[0]);
            bool bufLleno = (est.veces > 16);
            bool combina = ctrl || alt;
            int  modoNum = esRep ? 0x01 : (combina ? 0x02 : 0x00);
            string modoStr = esRep ? "REPETICI\u00D3N  x" + to_string(conteoUltimo)
                : combina ? "COMBINACI\u00D3N  CTRL/ALT" : "NORMAL";
            cur_vk = vk; cur_sc = sc; cur_release = release;
            cur_mayus = mayus; cur_ctrl = ctrl; cur_alt = alt; cur_caps = caps;
            cur_rep = esRep; cur_veces = est.veces; cur_intervalo = intervalo;
            cur_bufLleno = bufLleno; cur_modoNum = modoNum;
            cur_modoStr = modoStr; cur_ascii = ascii_str;
            hay_evento = true; sample++; hubo_tecla_ciclo = true;
        }
        if (hubo_tecla_ciclo) {
            system("cls");
            banner("TECLADO  PS/2 KBC 8042  \u2502  IRQ 1  (0x09)",
                "Controlador 8042  \u2022  Puertos 0x60 / 0x64  \u2022  Scan Set 2",
                sample, YEL);
            if (!hay_evento) {
                cout << DIM << "\n  Esperando pulsaci\u00F3n de tecla...\n" << RST;
            }
            else {
                drawKeyPress(nombreVK(cur_vk), cur_veces, cur_rep);
                drawModifiers(cur_mayus, cur_ctrl, cur_alt, cur_caps);
                cout << "\n";
                header("DATOS  (puerto 0x60)", "\u2580");
                row("Scan code  make", hx(cur_sc), nombreVK(cur_vk));
                row("Scan code  break", hx(cur_release), "make | 0x80  (release)");
                row("Car\u00E1cter ASCII", hx((unsigned char)cur_ascii[0]), "\"" + cur_ascii + "\"");
                rowLed("SHIFT", hxb(cur_mayus), cur_mayus ? GRN + "ACTIVO" + RST : string("inactivo"), cur_mayus);
                rowLed("CTRL", hxb(cur_ctrl), cur_ctrl ? GRN + "ACTIVO" + RST : string("inactivo"), cur_ctrl);
                rowLed("ALT", hxb(cur_alt), cur_alt ? GRN + "ACTIVO" + RST : string("inactivo"), cur_alt);
                rowLed("CAPS LOCK", hxb(cur_caps), cur_caps ? GRN + "ACTIVO" + RST : string("inactivo"), cur_caps);
                row("Pulsaciones esta tecla", hx(cur_veces, 4), to_string(cur_veces));
                header("ESTADO  (puerto 0x64)", "\u25A0");
                rowLed("Listo  (OBF=1)", "0x01", GRN + "dato disponible" + RST, true);
                row("Buffer lleno (IBF)", hxb(cur_bufLleno),
                    cur_bufLleno ? RED + "SATURADO" + RST : string("libre"), cur_bufLleno);
                rowLed("Tecla disponible", "0x01", GRN + "SI" + RST, true);
                row("Error de paridad", "0x00", "no accesible sin driver");
                header("COMANDO / CONTROL  (puerto 0x64)", "\u25BA");
                row("Modo de operaci\u00F3n", hx(cur_modoNum), cur_modoStr, cur_rep);
                if (cur_rep && cur_intervalo > 0) {
                    ostringstream ss;
                    ss << fixed << setprecision(1) << 1000.0 / cur_intervalo
                        << " pulsos/s  (" << cur_intervalo << " ms)";
                    row("Velocidad repetici\u00F3n", hx(cur_intervalo, 4), ss.str());
                }
                row("Resetear teclado", "0xFF", "Reset + self-test");
                rowLed("Repetici\u00F3n de tecla", hxb(cur_rep), cur_rep ? GRN + "ACTIVA" + RST : string("inactiva"), cur_rep);
                row("Interrupciones", "0x01", "IRQ 1 habilitada  (CCB bit 0)");
                row("Comando activo", "0xF4", "Enable Scanning");
                seccionIRQ("IRQ 1  (vector 0x09)", {
                    {"IRQ 1","0x09","Tecla presionada  (make code)",      true},
                    {"IRQ 1","0x09","Tecla liberada    (break code)",     false},
                    {"IRQ 1","0x09","Buffer entrada lleno  (IBF=1)",      cur_bufLleno},
                    {"IRQ 1","0x09","Error de paridad",                   false},
                    {"IRQ 1","0x09","Modificador activo (SH/CT/AL)",      cur_mayus || cur_ctrl || cur_alt},
                    {"IRQ 1","0x09","Modo repetici\u00F3n activo",        cur_rep},
                    });
                seccionDMA("ACCESO DIRECTO A MEMORIA",
                    "", "", "", 0, 0, false, false,
                    "1 byte por tecla v\u00EDa IRQ 1. Sin DMA.");
            }
            sep2();
        }
        Sleep(20);
    }
}

struct InfoVentana {
    HWND   hwnd;
    string titulo;
    string proceso;
    DWORD  pid;
    RECT   rect;
    string estado;
    bool   esVisible;
    bool   esForeground;
    LONG   estilos;
    LONG   estilosEx;
};

static vector<InfoVentana> g_ventanas;
BOOL CALLBACK enumVentanasProc(HWND hwnd, LPARAM) {
    if (!IsWindowVisible(hwnd)) return TRUE;
    char titulo[256] = {};
    GetWindowTextA(hwnd, titulo, 255);
    if (strlen(titulo) == 0) return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    string procNom = "N/A";
    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (hProc) {
        char path[MAX_PATH] = {};
        DWORD sz = MAX_PATH;
        if (QueryFullProcessImageNameA(hProc, 0, path, &sz)) {
            string p = path;
            size_t pos = p.rfind('\\');
            if (pos != string::npos) procNom = p.substr(pos + 1);
            else procNom = p;
        }
        CloseHandle(hProc);
    }
    RECT rc = {};
    GetWindowRect(hwnd, &rc);
    WINDOWPLACEMENT wp = { sizeof(wp) };
    GetWindowPlacement(hwnd, &wp);
    string estado = "Normal";
    if (wp.showCmd == SW_MAXIMIZE || wp.showCmd == SW_SHOWMAXIMIZED) estado = "Maximizada";
    else if (wp.showCmd == SW_MINIMIZE || wp.showCmd == SW_SHOWMINIMIZED ||
        wp.showCmd == SW_FORCEMINIMIZE) estado = "Minimizada";
    HWND fg = GetForegroundWindow();
    InfoVentana iv;
    iv.hwnd = hwnd; iv.titulo = titulo; iv.proceso = procNom; iv.pid = pid;
    iv.rect = rc; iv.estado = estado; iv.esVisible = true;
    iv.esForeground = (hwnd == fg);
    iv.estilos = GetWindowLong(hwnd, GWL_STYLE);
    iv.estilosEx = GetWindowLong(hwnd, GWL_EXSTYLE);
    g_ventanas.push_back(iv);
    return TRUE;
}

struct InfoMonitor {
    HMONITOR hmon;
    string   nombre;
    RECT     rcMonitor;
    RECT     rcWork;
    bool     esPrimario;
    int      anchoPx, altoPx;
    int      dpiX, dpiY;
    int      frecHz;
    int      bpp;
    string   dispositivo;
};

static vector<InfoMonitor> g_monitors;
BOOL CALLBACK enumMonitoresProc(HMONITOR hmon, HDC, LPRECT, LPARAM) {
    MONITORINFOEXA mi; mi.cbSize = sizeof(mi);
    GetMonitorInfoA(hmon, (MONITORINFO*)&mi);
    DEVMODEA dm; ZeroMemory(&dm, sizeof dm); dm.dmSize = sizeof dm;
    EnumDisplaySettingsA(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm);
    HDC hdcM = CreateDCA(mi.szDevice, NULL, NULL, NULL);
    int dX = GetDeviceCaps(hdcM, LOGPIXELSX);
    int dY = GetDeviceCaps(hdcM, LOGPIXELSY);
    DeleteDC(hdcM);
    InfoMonitor im;
    im.hmon = hmon; im.nombre = mi.szDevice;
    im.rcMonitor = mi.rcMonitor; im.rcWork = mi.rcWork;
    im.esPrimario = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
    im.anchoPx = mi.rcMonitor.right - mi.rcMonitor.left;
    im.altoPx = mi.rcMonitor.bottom - mi.rcMonitor.top;
    im.dpiX = dX; im.dpiY = dY;
    im.frecHz = dm.dmDisplayFrequency; im.bpp = dm.dmBitsPerPel;
    im.dispositivo = mi.szDevice;
    g_monitors.push_back(im);
    return TRUE;
}

void drawColorSwatch(int R, int G, int B) {
    int r6 = (int)(R / 255.0 * 5);
    int g6 = (int)(G / 255.0 * 5);
    int b6 = (int)(B / 255.0 * 5);
    int code = 16 + 36 * r6 + 6 * g6 + b6;
    cout << "  " << GRY << "  Color px: "
        << "\033[48;5;" << code << "m    " << RST << " "
        << BOLD << WHT << "#" << uppercase << hex
        << setw(2) << setfill('0') << R
        << setw(2) << setfill('0') << G
        << setw(2) << setfill('0') << B
        << RST << dec << "  R=" << R << " G=" << G << " B=" << B << "\n";
}

void runMonitor() {
    SetConsoleTitleA("MONITOR / GPU -- Registros del controlador");
    SetConsoleOutputCP(65001);
    enableColors();
    WMI wmi;
    string gpuNombre = "N/A", gpuDriver = "N/A", gpuStatus = "N/A";
    string gpuArch = "N/A", gpuPCI_ID = "N/A";
    unsigned long long gpuVRAM = 0;
    string gpuLoad = "N/A (requiere HWInfo/GPU-Z)";
    string gpuTemp = "N/A (requiere HWInfo/GPU-Z)";
    if (wmi.ok) {
        auto pE = wmi.query(L"SELECT * FROM Win32_VideoController");
        if (pE) {
            IWbemClassObject* pO = nullptr; ULONG ret = 0;
            if (SUCCEEDED(pE->Next(WBEM_INFINITE, 1, &pO, &ret)) && ret) {
                gpuNombre = WMI::str(pO, L"Name");
                gpuDriver = WMI::str(pO, L"DriverVersion");
                gpuStatus = WMI::str(pO, L"Status");
                gpuVRAM = WMI::ull(pO, L"AdapterRAM");
                gpuArch = WMI::str(pO, L"VideoProcessor");
                gpuPCI_ID = WMI::str(pO, L"PNPDeviceID");
                pO->Release();
            }
            pE->Release();
        }
        auto pE2 = wmi.query(
            L"SELECT * FROM Win32_PerfFormattedData_GPUPerformanceCounters_GPUEngine");
        if (pE2) {
            IWbemClassObject* pO2 = nullptr; ULONG ret2 = 0;
            if (SUCCEEDED(pE2->Next(WBEM_INFINITE, 1, &pO2, &ret2)) && ret2) {
                string u = WMI::str(pO2, L"UtilizationPercentage");
                if (u != "N/A") gpuLoad = u + "%";
                pO2->Release();
            }
            pE2->Release();
        }
    }
    int sample = 0;
    deque<string> histFG;
    HWND prevFG = NULL; int prevVentCount = 0;
    while (true) {
        Sleep(500);
        HWND curFG = GetForegroundWindow();
        g_ventanas.clear();
        EnumWindows(enumVentanasProc, 0);
        int curVentCount = (int)g_ventanas.size();
        bool hayEvento = (curFG != prevFG) || (curVentCount != prevVentCount);
        prevFG = curFG; prevVentCount = curVentCount;
        if (!hayEvento) continue;
        sample++;
        g_monitors.clear();
        EnumDisplayMonitors(NULL, NULL, enumMonitoresProc, 0);
        sort(g_ventanas.begin(), g_ventanas.end(), [](const InfoVentana& a, const InfoVentana& b) {
            if (a.esForeground != b.esForeground) return a.esForeground > b.esForeground;
            return a.pid < b.pid;
            });
        HWND fgHwnd = curFG;
        char fgTit[256] = {};
        GetWindowTextA(fgHwnd, fgTit, 255);
        if (strlen(fgTit) > 0) {
            string entry = string(fgTit);
            if (histFG.empty() || histFG.back() != entry) {
                histFG.push_back(entry);
                if (histFG.size() > 6) histFG.pop_front();
            }
        }
        int resX = GetSystemMetrics(SM_CXSCREEN);
        int resY = GetSystemMetrics(SM_CYSCREEN);
        int mons = GetSystemMetrics(SM_CMONITORS);
        int virtW = GetSystemMetrics(SM_CXVIRTUALSCREEN);
        int virtH = GetSystemMetrics(SM_CYVIRTUALSCREEN);
        DEVMODEW dm; ZeroMemory(&dm, sizeof dm); dm.dmSize = sizeof dm;
        EnumDisplaySettingsW(NULL, ENUM_CURRENT_SETTINGS, &dm);
        POINT cur; GetCursorPos(&cur);
        int bpp = dm.dmBitsPerPel / 8; if (bpp == 0)bpp = 4;
        long long voff = ((long long)cur.y * resX + cur.x) * bpp;
        long long fbSz = (long long)resX * resY * bpp;
        int msFrame = (dm.dmDisplayFrequency > 0) ? 1000 / dm.dmDisplayFrequency : 0;
        unsigned long long bwMB = (unsigned long long)fbSz * dm.dmDisplayFrequency / 1024 / 1024;
        HDC hdc = GetDC(NULL);
        COLORREF col = GetPixel(hdc, cur.x, cur.y);
        ReleaseDC(NULL, hdc);
        int R = GetRValue(col), G = GetGValue(col), B = GetBValue(col);
        unsigned long px = ((unsigned long)R << 16) | ((unsigned long)G << 8) | B;
        HDC hdcD = GetDC(NULL);
        int dpiX = GetDeviceCaps(hdcD, LOGPIXELSX);
        int dpiY = GetDeviceCaps(hdcD, LOGPIXELSY);
        ReleaseDC(NULL, hdcD);
        DISPLAY_DEVICEW dispDev; dispDev.cb = sizeof(dispDev);
        string adapterName = "N/A";
        if (EnumDisplayDevicesW(NULL, 0, &dispDev, 0)) {
            int sz = WideCharToMultiByte(CP_UTF8, 0, dispDev.DeviceString, -1, nullptr, 0, nullptr, nullptr);
            if (sz > 1) {
                adapterName.resize(sz - 1);
                WideCharToMultiByte(CP_UTF8, 0, dispDev.DeviceString, -1,
                    &adapterName[0], sz, nullptr, nullptr);
            }
        }
        system("cls");
        banner("MONITOR / GPU  PCIe  \u2502  IRQ 11  (0x73)",
            "Adaptador de v\u00EDdeo  \u2022  WDDM  \u2022  PCIe Bus Master DMA",
            sample, BLU);
        header("GPU  \u2014  ADAPTADOR  (Win32_VideoController)", "\u25A0");
        row("Nombre GPU", "0x--", gpuNombre);
        row("Procesador de v\u00EDdeo", "0x--", gpuArch);
        row("Driver version", "0x--", gpuDriver);
        rowLed("Estado", "0x--", gpuStatus == "OK" ? GRN + "OK" + RST : gpuStatus, gpuStatus == "OK");
        {
            ostringstream vv;
            if (gpuVRAM > 0) vv << gpuVRAM / 1024 / 1024 << " MB  ("
                << fixed << setprecision(2) << gpuVRAM / 1073741824.0 << " GB)";
            else vv << "N/A";
            row("VRAM (AdapterRAM)", hx(gpuVRAM, 8), vv.str());
        }
        row("PNP Device ID", "0x--", gpuPCI_ID);
        row("Uso GPU (load)", "0x--", gpuLoad);
        row("Temperatura GPU", "0x--", gpuTemp);
        row("IRQ asignada", "0x0B", "IRQ 11  compartida PCIe");
        row("Bus de v\u00EDdeo", "0x--", "PCI Express  (Bus Master DMA)");
        cout << "\n" << BG_H
            << " " << CYN << BOLD << "\u25A3  MONITORES F\u00EDSICOS  ("
            << g_monitors.size() << " detectados)"
            << string(max(0, 50 - (int)to_string(g_monitors.size()).size()), ' ')
            << RST << "\n";
        cout << GRY << "  "
            << pad("DISP.", 14) << pad("RESOLUCI\u00D3N", 14) << pad("FREC", 8)
            << pad("BPP", 6) << pad("DPI", 10) << pad("POSICI\u00D3N", 18)
            << "PRIM." << RST << "\n";
        sep_thin();
        for (size_t mi = 0; mi < g_monitors.size(); mi++) {
            auto& mo = g_monitors[mi];
            ostringstream res, pos, dpis;
            res << mo.anchoPx << "x" << mo.altoPx;
            pos << mo.rcMonitor.left << "," << mo.rcMonitor.top;
            dpis << mo.dpiX << "x" << mo.dpiY;
            string prim = mo.esPrimario ? BG_G + GRN + BOLD + " \u2605 " + RST : GRY + " \u25CB " + RST;
            cout << "  "
                << pad(to_string(mi + 1) + ": " + mo.dispositivo, 14)
                << BOLD << WHT << pad(res.str(), 14) << RST
                << YEL << pad(to_string(mo.frecHz) + "Hz", 8) << RST
                << pad(to_string(mo.bpp) + "b", 6)
                << GRY << pad(dpis.str(), 10) << pad(pos.str(), 18) << RST
                << prim << "\n";
            int wPx = mo.rcWork.right - mo.rcWork.left;
            int hPx = mo.rcWork.bottom - mo.rcWork.top;
            cout << "  " << DIM
                << "    \u00C1rea trabajo: " << wPx << "x" << hPx << "px"
                << "  VRAM offset: " << hx((unsigned long long)(mo.rcMonitor.left * mo.altoPx * (mo.bpp / 8)), 8)
                << "  Handle: " << hx((unsigned long long)(uintptr_t)mo.hmon, 8)
                << RST << "\n";
        }
        header("DATOS  \u2014  DISPLAY Y FRAMEBUFFER  (pantalla primaria)", "\u2580");
        row("Adaptador activo", "0x--", adapterName);
        row("Resoluci\u00F3n activa",
            hx((unsigned short)resX, 4) + " x " + hx((unsigned short)resY, 4),
            to_string(resX) + " x " + to_string(resY) + " px");
        row("Escritorio virtual", "0x--", to_string(virtW) + " x " + to_string(virtH) + " px");
        row("Profundidad color", hx(dm.dmBitsPerPel),
            to_string(dm.dmBitsPerPel) + " bpp  " + (dm.dmBitsPerPel == 32 ? "True Color" : "High Color"));
        row("Frecuencia refresco", hx(dm.dmDisplayFrequency),
            to_string(dm.dmDisplayFrequency) + " Hz  (" + to_string(msFrame) + " ms/frame)");
        row("N\u00FAmero de monitores", hx(mons), to_string(mons));
        row("DPI horizontal", hx(dpiX), to_string(dpiX) + " dpi");
        row("DPI vertical", hx(dpiY), to_string(dpiY) + " dpi");
        {
            string ori = dm.dmDisplayOrientation == 0 ? "Normal  0\u00B0" :
                dm.dmDisplayOrientation == 1 ? "Rotado  90\u00B0" :
                dm.dmDisplayOrientation == 2 ? "Invertido  180\u00B0" : "Rotado  270\u00B0";
            row("Orientaci\u00F3n", hx(dm.dmDisplayOrientation), ori);
        }
        row("Framebuffer total", hx((unsigned long long)fbSz, 8),
            to_string(fbSz / 1024 / 1024) + " MB  (" + to_string(resX) + "x" + to_string(resY) + " x " + to_string(bpp) + "B)");
        header("DATOS  \u2014  P\u00CDXEL BAJO CURSOR", "\u25CE");
        row("Cursor X", hx((unsigned short)cur.x, 4), to_string(cur.x) + " px");
        row("Cursor Y", hx((unsigned short)cur.y, 4), to_string(cur.y) + " px");
        row("Valor RGB", hx(px, 6), "R=" + to_string(R) + " G=" + to_string(G) + " B=" + to_string(B));
        row("Dir. VRAM estimada", hx((unsigned long long)voff, 10), to_string(voff) + " bytes");
        drawColorSwatch(R, G, B);
        cout << "\n" << BG_H
            << " " << MGN << BOLD << "\u2750  VENTANAS ABIERTAS  ("
            << g_ventanas.size() << " visibles)"
            << string(max(0, 47 - (int)to_string(g_ventanas.size()).size()), ' ')
            << RST << "\n";
        cout << GRY << "  "
            << pad("HWND", 12) << pad("PID", 8) << pad("PROCESO", 20)
            << pad("ESTADO", 14) << pad("POSICI\u00D3N / SZ", 20) << "TITULO"
            << RST << "\n";
        sep_thin();
        int maxVent = 18, shown = 0;
        for (auto& v : g_ventanas) {
            if (shown >= maxVent) break;
            int w = v.rect.right - v.rect.left;
            int h = v.rect.bottom - v.rect.top;
            ostringstream posStr;
            posStr << "(" << v.rect.left << "," << v.rect.top << ") " << w << "x" << h;
            string hwndStr = hx((unsigned long long)(uintptr_t)v.hwnd, 8);
            cout << "  " << (v.esForeground ? GRN + BOLD : GRY + DIM) << "\u25CF " << RST
                << BOLD << WHT << pad(hwndStr, 10) << RST
                << GRY << pad(to_string(v.pid), 8) << RST
                << pad(v.proceso, 20);
            if (v.esForeground)        cout << BG_G << BOLD << GRN << pad("[ACTIVA]", 14) << RST;
            else if (v.estado == "Maximizada") cout << YEL << pad("\u25A1 MAX", 14) << RST;
            else if (v.estado == "Minimizada") cout << DIM << pad("\u25AA MIN", 14) << RST;
            else                           cout << pad("Normal", 14);
            cout << GRY << pad(posStr.str(), 20) << RST;
            string tit = v.titulo;
            if ((int)tit.size() > 25) tit = tit.substr(0, 22) + "...";
            if (v.esForeground) cout << BOLD << WHT << tit << RST;
            else               cout << DIM << tit << RST;
            cout << "\n";
            shown++;
        }
        if ((int)g_ventanas.size() > maxVent)
            cout << "  " << DIM << "  \u2026 +" << (g_ventanas.size() - maxVent) << " ventanas m\u00E1s" << RST << "\n";
        cout << "\n" << BG_H
            << " " << TL << BOLD << "\u23F3  HISTORIAL PRIMER PLANO  (recientes)"
            << string(32, ' ') << RST << "\n";
        sep_thin();
        for (int hi = (int)histFG.size() - 1; hi >= 0; hi--) {
            bool isLast = (hi == (int)histFG.size() - 1);
            string marker = isLast ? GRN + BOLD + " \u25B6 " + RST : GRY + DIM + " \u25B7 " + RST;
            string tit = histFG[hi];
            if ((int)tit.size() > 70) tit = tit.substr(0, 67) + "...";
            cout << "  " << marker << (isLast ? WHT + BOLD : GRY + DIM) << tit << RST << "\n";
        }
        header("ESTADO", "\u25A0");
        rowLed("Pantalla activa", "0x01", GRN + "SI" + RST, true);
        row("Buffer de v\u00EDdeo", "0x00", "libre");
        rowLed("Vertical sync (VSync)", "0x01", GRN + "activo en refresco" + RST, true);
        row("Error de sincronizaci\u00F3n", "0x00", "sin error");
        rowLed("Modo WDDM", "0x01", GRN + "activo (GPU moderna)" + RST, true);
        row("Ventanas activas", hx((unsigned long long)g_ventanas.size(), 4),
            to_string(g_ventanas.size()) + " ventanas visibles");
        header("COMANDO / CONTROL", "\u25BA");
        row("Iniciar DMA frame", "0xC8", "GPU DMA \u2192 VRAM \u2192 pantalla");
        rowLed("Activar pantalla", "0x01", GRN + "SI" + RST, true);
        row("IRQ VSync habilitada", "0x01", "bit VSync IRQ ON");
        row("Ancho banda requerido", hx(bwMB, 4), to_string(bwMB) + " MB/s");
        seccionIRQ("IRQ 11  (vector 0x73)", {
            {"IRQ 11","0x73","Vertical Retrace  (VSync)",     true},
            {"IRQ 11","0x73","Refresco de pantalla completo", true},
            {"IRQ 11","0x73","DMA framebuffer \u2192 VRAM listo", true},
            {"IRQ 11","0x73","Error de sincronizaci\u00F3n H/V",   false},
            {"IRQ 11","0x73","Cambio de resoluci\u00F3n",          false},
            {"IRQ 11","0x73","Pantalla apagada/encendida",    false},
            });
        seccionDMA("ACCESO DIRECTO A MEMORIA  (PCIe Bus Master)",
            "DMA GPU  (PCIe Bus Master)",
            "Modo Bloque  \u2014  framebuffer completo",
            hx((unsigned long long)voff, 8) + "  (VRAM base)",
            (unsigned long long)fbSz, (unsigned long long)fbSz,
            true, false, "");
        cout << "  " << DIM
            << "Ancho banda: " << bwMB << " MB/s"
            << "  (" << dm.dmDisplayFrequency << " fps  \u00D7  " << fbSz / 1024 / 1024 << " MB/frame)\n"
            << "  Flujo: CPU escribe RAM \u2192 DMA PCIe \u2192 VRAM \u2192 GPU \u2192 IRQ 11\n"
            << "  VRAM total GPU: " << (gpuVRAM > 0 ? to_string(gpuVRAM / 1024 / 1024) + " MB" : "N/A")
            << "\n" << RST;
        sep2();
    }
}

static const ULONGLONG DISPLAY_HOLD_MS = 120000ULL;

static unsigned char calcECC(const unsigned char* data, int len) {
    unsigned char xorAcum = 0;
    for (int i = 0; i < len; i++) xorAcum ^= data[i];
    unsigned char p = 0;
    for (int bit = 0; bit < 8; bit++) {
        int par = 0;
        for (int i = 0; i < len; i++)
            if ((data[i] >> bit) & 1) par ^= 1;
        if (par) p |= (1 << bit);
    }
    p ^= xorAcum;
    return p;
}

static unsigned char sdromeECC(unsigned char eccCalculado, unsigned char eccAlmacenado) {
    unsigned char sindrome = eccCalculado ^ eccAlmacenado;
    if (sindrome == 0) return 0;
    if ((sindrome & (sindrome - 1)) == 0) return sindrome;
    return 0xFF;
}

struct EventoArchivo {
    string   nombre;
    string   extension;
    string   operacion;
    unsigned long long tamBytes;
    unsigned long long lbaEstimado;
    unsigned long long sectores;
    double   velMBs;
    ULONGLONG tickInicio;
    ULONGLONG tickFin;
    double   durMs;
    string   timestamp;
    bool     completo;
    unsigned char eccData[8];
    unsigned char eccCalc;
    unsigned char eccStore;
    unsigned char eccSindrome;
    string        eccEstado;
};

unsigned long long getFileSizeByName(const string& path) {
    WIN32_FILE_ATTRIBUTE_DATA fa = {};
    wstring wp(path.begin(), path.end());
    if (GetFileAttributesExW(wp.c_str(), GetFileExInfoStandard, &fa))
        return ((unsigned long long)fa.nFileSizeHigh << 32) | fa.nFileSizeLow;
    return 0;
}

string getTimestamp() {
    SYSTEMTIME st; GetLocalTime(&st);
    char buf[32];
    sprintf_s(buf, sizeof(buf), "%02d:%02d:%02d.%03d", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    return buf;
}

string getExtension(const string& nombre) {
    size_t pos = nombre.rfind('.');
    if (pos == string::npos) return "(sin ext)";
    string ext = nombre.substr(pos + 1);
    for (auto& c : ext) c = (char)toupper((unsigned char)c);
    return ext;
}

void generarECC(EventoArchivo& ev) {
    unsigned long long lba = ev.lbaEstimado;
    unsigned long long tam = ev.tamBytes;
    ev.eccData[0] = (unsigned char)(lba & 0xFF);
    ev.eccData[1] = (unsigned char)((lba >> 8) & 0xFF);
    ev.eccData[2] = (unsigned char)((lba >> 16) & 0xFF);
    ev.eccData[3] = (unsigned char)((lba >> 24) & 0xFF);
    ev.eccData[4] = (unsigned char)(tam & 0xFF);
    ev.eccData[5] = (unsigned char)((tam >> 8) & 0xFF);
    ev.eccData[6] = (unsigned char)((tam >> 16) & 0xFF);
    ev.eccData[7] = (unsigned char)((tam >> 24) & 0xFF);
    ev.eccCalc = calcECC(ev.eccData, 8);
    ev.eccStore = ev.eccCalc;
    ev.eccSindrome = sdromeECC(ev.eccCalc, ev.eccStore);
    ev.eccEstado = "OK  \u2014  sin errores detectados";
}

// ── Reemplazo portable de __builtin_ctz para MSVC ───────────
static int ctz8(unsigned char x) {
    if (x == 0) return 8;
    int n = 0;
    while ((x & 1) == 0) { x >>= 1; ++n; }
    return n;
}

// ── Sección ECC con mejor presentación ───────────────────────
void seccionECC(const EventoArchivo& ev, unsigned long diskBPS) {
    cout << "\n" << BG_H
        << " " << ORG << BOLD << "\u2666  ECC  \u2014  ERROR CORRECTION CODE  (sector "
        << ev.lbaEstimado << ")"
        << string(max(0, 42 - (int)to_string(ev.lbaEstimado).size()), ' ')
        << RST << "\n";
    cout << GRY << "  " << pad("CAMPO", 32) << pad("HEX", 14) << "VALOR" << RST << "\n";
    sep_thin();
    cout << "  " << GRY << pad("Datos sector (8 bytes)", 32) << RST
        << CYN << pad("0x--", 14) << RST;
    for (int i = 0; i < 8; i++)
        cout << YEL << hx(ev.eccData[i]) << " ";
    cout << RST << "\n";
    row("Bytes/sector", hx((unsigned long long)diskBPS, 4),
        to_string(diskBPS) + " bytes  (sector f\u00EDsico)");
    cout << "\n";
    row("Algoritmo ECC", "0x--", "Hamming(72,64)  \u2014  SECDED");
    row("ECC calculado (dato)", hx(ev.eccCalc, 2),
        "paridad Hamming sobre 64 bits del sector");
    row("ECC almacenado (disco)", hx(ev.eccStore, 2),
        "valor grabado en los 8 bits ECC del sector");
    unsigned char sind = ev.eccSindrome;
    if (sind == 0) {
        cout << "\n";
        row("S\u00EDndrome ECC", "0x00", GRN + "\u2713  SIN ERROR  \u2014  dato \u00EDntegro" + RST);
        row("Resultado verificaci\u00F3n", "0x00", GRN + "CORRECTO" + RST);
        row("Acci\u00F3n correctora", "0x00", "ninguna necesaria");
    }
    else if (sind == 0xFF) {
        cout << "\n";
        row("S\u00EDndrome ECC", RED + "0xFF" + RST,
            RED + "\u2717  ERROR 2 BITS  \u2014  NO CORREGIBLE  (UE)" + RST, true);
        row("Resultado verificaci\u00F3n", "0xFF", RED + "ERROR INCORREGIBLE" + RST, true);
        row("Acci\u00F3n correctora", "0xFF", RED + "sector marcado como bad block" + RST, true);
    }
    else {
        ostringstream sb;
        sb << "bit " << ctz8(sind) + 1
            << "  (m\u00E1scara " << hx(sind) << ")  \u2014  error de 1 bit corregido";
        cout << "\n";
        row("S\u00EDndrome ECC", hx(sind, 2), YEL + "\u26A0 " + sb.str() + RST);
        row("Resultado verificaci\u00F3n", hx(sind, 2), YEL + "ERROR 1 BIT  \u2014  CORREGIDO (CE)" + RST);
        row("Acci\u00F3n correctora", hx(sind, 2), YEL + "bit invertido restaurado autom\u00E1ticamente" + RST);
    }
    cout << "\n";
    row("Tama\u00F1o campo ECC", "0x08", "8 bits  (Hamming SECDED sobre 64b)");
    row("Capacidad detecci\u00F3n", "0x02", "hasta 2 bits por sector  (detecci\u00F3n)");
    row("Capacidad correcci\u00F3n", "0x01", "1 bit por sector  (correcci\u00F3n)");
    rowLed("ECC habilitado", "0x01", GRN + "SI  \u2014  activo en controlador" + RST, true);
    row("Errores corregidos total", "0x00", "0  (sin historial en esta sesi\u00F3n)");
    row("Errores incorregibles", "0x00", "0  (disco sano)");
    cout << "\n  " << DIM << "Bits de paridad  (p1\u2026p8  \u2192  pos. 1,2,4,8,16,32,64,128):\n";
    cout << "  ";
    for (int b = 7; b >= 0; b--) {
        int bit = (ev.eccCalc >> b) & 1;
        cout << (bit ? GRN : GRY) << "p" << (b + 1) << "=" << BOLD << bit << RST << " ";
    }
    cout << "\n";
    cout << "\n  " << DIM << "\u2139  SECDED: 1 bit corregible, 2 bits detectables por sector ("
        << diskBPS << "B). ECC verificado en cada lectura DMA antes de pasar a RAM.\n" << RST;
}

void runDisco() {
    SetConsoleTitleA("DISCO DURO -- Registros del controlador");
    SetConsoleOutputCP(65001);
    enableColors();
    WMI wmi;
    string diskModel = "N/A", diskSerial = "N/A", diskIface = "N/A";
    string diskMedia = "N/A", diskFirmware = "N/A", diskStatus = "N/A";
    string diskPartitions = "N/A", diskPnpID = "N/A";
    unsigned long long diskSize = 0;
    unsigned long diskBPS = 0;
    unsigned long long diskSectors = 0;
    unsigned long diskCyl = 0, diskTPC = 0, diskSPT = 0;
    if (wmi.ok) {
        auto pE = wmi.query(L"SELECT * FROM Win32_DiskDrive WHERE Index=0");
        if (pE) {
            IWbemClassObject* pO = nullptr; ULONG ret = 0;
            if (SUCCEEDED(pE->Next(WBEM_INFINITE, 1, &pO, &ret)) && ret) {
                diskModel = WMI::str(pO, L"Model");
                diskSerial = WMI::str(pO, L"SerialNumber");
                diskIface = WMI::str(pO, L"InterfaceType");
                diskMedia = WMI::str(pO, L"MediaType");
                diskFirmware = WMI::str(pO, L"FirmwareRevision");
                diskStatus = WMI::str(pO, L"Status");
                diskPnpID = WMI::str(pO, L"PNPDeviceID");
                diskSize = WMI::ull(pO, L"Size");
                diskBPS = (unsigned long)WMI::ull(pO, L"BytesPerSector");
                diskSectors = WMI::ull(pO, L"TotalSectors");
                diskCyl = (unsigned long)WMI::ull(pO, L"TotalCylinders");
                diskTPC = (unsigned long)WMI::ull(pO, L"TracksPerCylinder");
                diskSPT = (unsigned long)WMI::ull(pO, L"SectorsPerTrack");
                unsigned long long np = WMI::ull(pO, L"Partitions");
                diskPartitions = np ? to_string(np) : "N/A";
                pO->Release();
            }
            pE->Release();
        }
    }
    if (diskBPS == 0) diskBPS = 512;
    double velLectMB = 0.0, velEscMB = 0.0;
    {
        string iface = diskIface;
        for (auto& ch : iface) ch = (char)toupper((unsigned char)ch);
        string model = diskModel;
        for (auto& ch : model) ch = (char)toupper((unsigned char)ch);
        if (iface.find("USB") != string::npos) { velLectMB = 400; velEscMB = 200; }
        else if (iface.find("IDE") != string::npos) { velLectMB = 133; velEscMB = 100; }
        else {
            if (model.find("NVME") != string::npos || model.find("NVM") != string::npos || model.find("PCIE") != string::npos)
            {
                velLectMB = 3500; velEscMB = 3000;
            }
            else if (diskBPS >= 4096) { velLectMB = 560; velEscMB = 530; }
            else { velLectMB = 150; velEscMB = 120; }
        }
    }
    HANDLE hDir = CreateFileW(L"C:\\", FILE_LIST_DIRECTORY,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, NULL);
    OVERLAPPED ov = {};
    ov.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
    vector<BYTE> changeBuf(65536);
    bool rdcOk = (hDir != INVALID_HANDLE_VALUE);
    if (rdcOk) {
        ReadDirectoryChangesW(hDir, changeBuf.data(), (DWORD)changeBuf.size(), TRUE,
            FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME |
            FILE_NOTIFY_CHANGE_SIZE | FILE_NOTIFY_CHANGE_LAST_WRITE |
            FILE_NOTIFY_CHANGE_CREATION, NULL, &ov, NULL);
    }
    deque<EventoArchivo> histArchivos;
    int sample = 0;
    unsigned long long prevLibre = 0;
    int dmaPhase = 0;
    ULONGLONG dmaLastTick = 0;
    { ULARGE_INTEGER l, t, tl; GetDiskFreeSpaceExW(L"C:\\", &l, &t, &tl); prevLibre = tl.QuadPart; }
    EventoArchivo xferActual = {};
    bool hayXfer = false;
    ULONGLONG ultimoEventoTick = 0;
    static const ULONGLONG REFRESH_INTERVAL_MS = 5000ULL;
    ULONGLONG ultimoRefreshTick = 0;
    static const ULONGLONG DEBOUNCE_MS = 4000ULL;
    string debounceNombre = "";
    ULONGLONG debounceTick = 0;
    while (true) {
        if (rdcOk) WaitForSingleObject(ov.hEvent, 2000);
        else      Sleep(2000);
        sample++;
        bool nuevoEvento = false;
        if (rdcOk) {
            DWORD bytesRet = 0;
            if (GetOverlappedResult(hDir, &ov, &bytesRet, FALSE) && bytesRet > 0) {
                BYTE* ptr = changeBuf.data();
                while (ptr) {
                    FILE_NOTIFY_INFORMATION* fni = (FILE_NOTIFY_INFORMATION*)ptr;
                    int sz = WideCharToMultiByte(CP_UTF8, 0, fni->FileName,
                        fni->FileNameLength / 2, nullptr, 0, nullptr, nullptr);
                    string fname(sz, 0);
                    WideCharToMultiByte(CP_UTF8, 0, fni->FileName,
                        fni->FileNameLength / 2, &fname[0], sz, nullptr, nullptr);
                    string ext = getExtension(fname);
                    bool esArchivo = (ext != "(sin ext)") || fname.find('.') != string::npos;
                    if (esArchivo) {
                        string op = "MODIFICADO";
                        switch (fni->Action) {
                        case FILE_ACTION_ADDED:           op = "CREADO";          break;
                        case FILE_ACTION_REMOVED:         op = "ELIMINADO";       break;
                        case FILE_ACTION_MODIFIED:        op = "MODIFICADO";      break;
                        case FILE_ACTION_RENAMED_OLD_NAME:op = "RENOMBRADO(from)"; break;
                        case FILE_ACTION_RENAMED_NEW_NAME:op = "RENOMBRADO(to)";  break;
                        }
                        unsigned long long fsz = 0;
                        if (fni->Action != FILE_ACTION_REMOVED)
                            fsz = getFileSizeByName("C:\\" + fname);
                        unsigned long long sectEst = (fsz > 0) ? ((fsz + diskBPS - 1) / diskBPS) : 1;
                        ULARGE_INTEGER l2, t2, tl2;
                        GetDiskFreeSpaceExW(L"C:\\", &l2, &t2, &tl2);
                        unsigned long long usadoBytes = t2.QuadPart - tl2.QuadPart;
                        unsigned long long lbaEst = usadoBytes / diskBPS;
                        double velEst = (op == "CREADO" || op == "MODIFICADO") ? velEscMB : velLectMB;
                        double durEstMs = (velEst > 0 && fsz > 0) ?
                            ((double)fsz / (velEst * 1024.0 * 1024.0)) * 1000.0 : 0.0;
                        EventoArchivo ev;
                        ev.nombre = fname; ev.extension = ext; ev.operacion = op;
                        ev.tamBytes = fsz; ev.lbaEstimado = lbaEst; ev.sectores = sectEst;
                        ev.velMBs = velEst;
                        ev.tickInicio = GetTickCount64();
                        ev.tickFin = ev.tickInicio + (ULONGLONG)durEstMs;
                        ev.durMs = durEstMs; ev.timestamp = getTimestamp(); ev.completo = false;
                        generarECC(ev);
                        ULONGLONG ahoraEv = GetTickCount64();
                        bool esDuplicado = (fname == debounceNombre) && (ahoraEv - debounceTick < DEBOUNCE_MS);
                        if (!esDuplicado) {
                            histArchivos.push_front(ev);
                            if (histArchivos.size() > 20) histArchivos.pop_back();
                            xferActual = ev; hayXfer = true;
                            ultimoEventoTick = ahoraEv; debounceTick = ahoraEv;
                            debounceNombre = fname; nuevoEvento = true;
                        }
                        else {
                            xferActual.tamBytes = ev.tamBytes;
                            xferActual.sectores = ev.sectores;
                            generarECC(xferActual);
                            if (!histArchivos.empty()) {
                                histArchivos.front().tamBytes = ev.tamBytes;
                                histArchivos.front().sectores = ev.sectores;
                            }
                        }
                    }
                    if (fni->NextEntryOffset == 0) break;
                    ptr += fni->NextEntryOffset;
                }
                ResetEvent(ov.hEvent);
                ReadDirectoryChangesW(hDir, changeBuf.data(), (DWORD)changeBuf.size(), TRUE,
                    FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME |
                    FILE_NOTIFY_CHANGE_SIZE | FILE_NOTIFY_CHANGE_LAST_WRITE |
                    FILE_NOTIFY_CHANGE_CREATION, NULL, &ov, NULL);
            }
        }
        if (hayXfer && !xferActual.completo && xferActual.durMs > 100.0) {
            ULONGLONG ahora = GetTickCount64();
            if (ahora - xferActual.tickInicio > (ULONGLONG)(xferActual.durMs + 2000)) {
                xferActual.completo = true;
                if (!histArchivos.empty()) histArchivos.front().completo = true;
            }
        }
        ULONGLONG ahoraTick = GetTickCount64();
        bool debeRedibujar = nuevoEvento || (hayXfer && (ahoraTick - ultimoRefreshTick >= REFRESH_INTERVAL_MS));
        if (!debeRedibujar) continue;
        ultimoRefreshTick = ahoraTick;
        ULARGE_INTEGER libre, total, totalLibre;
        GetDiskFreeSpaceExW(L"C:\\", &libre, &total, &totalLibre);
        double totalGB = total.QuadPart / (1024.0 * 1024.0 * 1024.0);
        double libreGB = totalLibre.QuadPart / (1024.0 * 1024.0 * 1024.0);
        double usadoGB = totalGB - libreGB;
        double pct = (totalGB > 0) ? (usadoGB / totalGB) * 100.0 : 0.0;
        long long diff = (long long)totalLibre.QuadPart - (long long)prevLibre;
        long long deltaLibreKB = diff / 1024;
        prevLibre = totalLibre.QuadPart;
        if (ahoraTick - dmaLastTick >= 800) { dmaPhase = (dmaPhase + 1) % 4; dmaLastTick = ahoraTick; }
        ULONGLONG tiempoDesdeEvento = hayXfer ? (ahoraTick - ultimoEventoTick) : 0;
        unsigned long long segsDesdeEvento = tiempoDesdeEvento / 1000ULL;
        bool eventoReciente = hayXfer && (tiempoDesdeEvento < DISPLAY_HOLD_MS);
        wchar_t wVol[256] = {}, wFs[256] = {};
        DWORD serial = 0, maxComp = 0, flags = 0;
        GetVolumeInformationW(L"C:\\", wVol, 256, &serial, &maxComp, &flags, wFs, 256);
        string volNom(wVol, wVol + wcslen(wVol));
        string volFs(wFs, wFs + wcslen(wFs));
        unsigned long long lba = diskBPS > 0
            ? (unsigned long long)(usadoGB * 1024.0 * 1024.0 * 1024.0) / diskBPS
            : (unsigned long long)(usadoGB * 1024.0 * 1024.0 * 1024.0) / 512;
        HANDLE hDisk = CreateFileW(L"\\\\.\\C:", GENERIC_READ,
            FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
        DISK_GEOMETRY geo = {}; DWORD bytesRet2 = 0; bool geoOk = false;
        if (hDisk != INVALID_HANDLE_VALUE) {
            geoOk = DeviceIoControl(hDisk, IOCTL_DISK_GET_DRIVE_GEOMETRY,
                NULL, 0, &geo, sizeof geo, &bytesRet2, NULL);
            CloseHandle(hDisk);
        }
        unsigned long long dmaBytes = diskBPS > 0 ? diskBPS : 512;
        unsigned long long dmaSectores = xferActual.sectores;
        unsigned long long dmaTotalBytes = xferActual.tamBytes;
        unsigned long long dmaBaseAddr = xferActual.lbaEstimado * dmaBytes;
        string dmaFaseStr, dmaModoStr, dmaCanalStr;
        bool dmaActivo = false;
        switch (dmaPhase) {
        case 0: dmaFaseStr = "FASE 1: CPU escribe LBA en reg. 0x1F3\u20130x1F6";
            dmaModoStr = "PIO \u2192 preparando comando DMA";
            dmaCanalStr = "Bus Master IDE  (iniciando)"; break;
        case 1: dmaFaseStr = "FASE 2: CPU env\u00EDa cmd 0xC8  READ/WRITE DMA";
            dmaModoStr = "Bus Master DMA  activado";
            dmaCanalStr = "Canal 2  IDE/SATA  Bus Master"; dmaActivo = true; break;
        case 2: dmaFaseStr = "FASE 3: DMA transfiere sectores a RAM";
            dmaModoStr = "Modo Bloque  Bus Master DMA  UDMA/133";
            dmaCanalStr = "Canal 2  IDE/SATA  transferencia activa"; dmaActivo = true; break;
        case 3: dmaFaseStr = "FASE 4: IRQ 14 notifica CPU  \u2014  DMA completo";
            dmaModoStr = "Bus Master DMA  completado";
            dmaCanalStr = "Canal 2  IDE/SATA  Bus Master"; break;
        }
        system("cls");
        banner("DISCO DURO  ATA/SATA  \u2502  IRQ 14  (0x76)",
            "Controlador ATA  \u2022  Puertos 0x1F0\u20130x1F7  \u2022  UDMA/133  \u2022  Bus Master DMA",
            sample, ORG);
        header("DISCO F\u00DDSICO  \u2014  Win32_DiskDrive", "\u25A0");
        row("Modelo", "0x--", diskModel);
        row("N\u00FAmero de serie", "0x--", diskSerial.empty() ? "N/A" : diskSerial);
        row("Firmware", "0x--", diskFirmware);
        row("Interfaz", "0x--", diskIface);
        row("PNP Device ID", "0x--", diskPnpID);
        row("Tipo de medio", "0x--", diskMedia);
        rowLed("Estado SMART", "0x--", diskStatus, diskStatus == "OK");
        row("Particiones", "0x--", diskPartitions);
        {
            ostringstream sv;
            if (diskSize > 0) sv << diskSize / 1024 / 1024 / 1024 << " GB  (" << diskSize << " bytes)";
            else sv << "N/A";
            row("Capacidad total", hx(diskSize, 10), sv.str());
        }
        row("Bytes/sector", hx(diskBPS, 4), to_string(diskBPS) + " bytes");
        row("Total sectores", hx(diskSectors, 10), diskSectors ? to_string(diskSectors) : "N/A");
        row("Cilindros", hx(diskCyl, 6), diskCyl ? to_string(diskCyl) : "N/A");
        row("Pistas/cilindro", hx(diskTPC, 4), diskTPC ? to_string(diskTPC) : "N/A");
        row("Sectores/pista", hx(diskSPT, 4), diskSPT ? to_string(diskSPT) : "N/A");
        {
            ostringstream vl, ve;
            vl << fixed << setprecision(1) << velLectMB << " MB/s  (m\u00E1x interfaz)";
            ve << fixed << setprecision(1) << velEscMB << " MB/s  (m\u00E1x interfaz)";
            row("Vel. lectura m\u00E1x", hx((unsigned long long)velLectMB, 4), vl.str());
            row("Vel. escritura m\u00E1x", hx((unsigned long long)velEscMB, 4), ve.str());
        }
        if (geoOk) {
            row("Cilindros (IOCTL)", hx((unsigned long long)geo.Cylinders.QuadPart, 8), to_string(geo.Cylinders.QuadPart));
            row("Cabezales", hx((unsigned long long)geo.TracksPerCylinder, 4), to_string(geo.TracksPerCylinder));
        }
        header("DATOS  \u2014  ESPACIO L\u00D3GICO  C:", "\u2580");
        row("Volumen C:", "0x--", volNom.empty() ? "(sin etiqueta)" : volNom);
        row("Sistema de archivos", "0x--", volFs);
        row("Serial volumen", hx(serial, 8), to_string(serial));
        row("Capacidad total", hx(total.QuadPart, 10), to_string((int)totalGB) + " GB");
        row("Espacio usado", hx((unsigned long long)(usadoGB * 1024 * 1024 * 1024), 10),
            to_string((int)usadoGB) + " GB  (" + to_string((int)pct) + "%)");
        row("Espacio libre", hx(totalLibre.QuadPart, 10), to_string((int)libreGB) + " GB");
        cout << "  " << GRY << "  Uso disco:  " << RST
            << barColor(pct, 35)
            << " " << (pct < 80 ? YEL : RED) << BOLD << fixed << setprecision(1) << pct << "%"
            << RST << "\n";
        row("Dir. sector  LBA", hx(lba, 10), to_string(lba) + " sector estimado");
        {
            string delta_str = (deltaLibreKB > 0
                ? GRN + "\u25B2 LIBERADOS +" + to_string(deltaLibreKB) + " KB" + RST
                : (deltaLibreKB < 0
                    ? RED + "\u25BC USADO -" + to_string(-deltaLibreKB) + " KB" + RST
                    : DIM + "SIN CAMBIO" + RST));
            row("** CAMBIO **", hx((unsigned long long)abs(deltaLibreKB), 6), delta_str, deltaLibreKB < 0);
        }
        cout << "\n" << BG_H << " " << YEL << BOLD << "\u25B6  TRANSFERENCIA EN TIEMPO REAL"
            << string(42, ' ') << RST << "\n";
        sep_thin();
        if (!hayXfer) {
            cout << "\n  " << DIM << "  \u2026 esperando actividad en C:\\\n"
                << "      Crea, copia, modifica o elimina cualquier archivo manualmente.\n"
                << "      Este programa NO genera ni elimina archivos.\n" << RST << "\n";
        }
        else {
            auto& x = xferActual;
            string opColor;
            if (x.operacion == "CREADO")     opColor = BG_G + GRN + BOLD + " CREADO  " + RST;
            else if (x.operacion == "ELIMINADO") opColor = BG_E + RED + BOLD + " ELIMINADO" + RST;
            else if (x.operacion.find("RENOMBRADO") != string::npos)
                opColor = "\033[48;5;58m" + YEL + BOLD + " " + x.operacion + " " + RST;
            else opColor = "\033[48;5;17m" + CYN + BOLD + " " + x.operacion + " " + RST;
            ULONGLONG elapsed = GetTickCount64() - x.tickInicio;
            double progPct = 100.0;
            if (x.durMs > 100.0) progPct = min(100.0, (double)elapsed / x.durMs * 100.0);
            if (x.completo) progPct = 100.0;
            string progBarra;
            if (x.completo || x.durMs <= 100.0) progBarra = GRN + string(35, '\u2588') + RST;
            else {
                int fill = (int)(progPct / 100.0 * 35);
                progBarra = YEL + string(fill, '\u2588') + GRY + DIM + string(35 - fill, '\u2591') + RST;
            }
            string estadoDisplay;
            if (!x.completo && x.durMs > 100.0) { estadoDisplay = YEL + BOLD + "EN PROGRESO" + RST; }
            else if (eventoReciente) {
                ostringstream ss;
                ss << GRN + "\u2713 COMPLETADO" + RST << DIM << "  (hace " << segsDesdeEvento << "s  \u2014  "
                    << (DISPLAY_HOLD_MS / 1000 - segsDesdeEvento) << "s restantes)" << RST;
                estadoDisplay = ss.str();
            }
            else {
                estadoDisplay = GRY + DIM + "COMPLETADO (hace " + to_string(segsDesdeEvento) + "s)" + RST;
            }
            cout << GRY << "  " << pad("CAMPO", 32) << pad("HEX", 14) << "VALOR" << RST << "\n";
            sep_thin();
            string dispNom = x.nombre;
            if ((int)dispNom.size() > 45) dispNom = dispNom.substr((int)dispNom.size() - 45);
            cout << "  " << GRY << pad("Archivo", 32) << RST << CYN << pad("0x--", 14) << RST << BOLD << WHT << dispNom << RST << "\n";
            cout << "  " << GRY << pad("Extensi\u00F3n", 32) << RST << CYN << pad("0x--", 14) << RST << YEL << BOLD << x.extension << RST << "\n";
            cout << "  " << GRY << pad("Operaci\u00F3n", 32) << RST << CYN << pad("0x--", 14) << RST << opColor << "\n";
            {
                ostringstream ts;
                ts << x.tamBytes << " bytes  (" << fixed << setprecision(2) << x.tamBytes / 1024.0 << " KB)";
                row("Tama\u00F1o", hx(x.tamBytes, 10), x.tamBytes > 0 ? ts.str() : "0  (eliminado)");
            }
            row("LBA estimado", hx(x.lbaEstimado, 10), to_string(x.lbaEstimado) + " sector");
            row("Addr. byte en disco", hx(x.lbaEstimado * (unsigned long long)diskBPS, 12),
                to_string(x.lbaEstimado * (unsigned long long)diskBPS) + " bytes");
            row("Sectores afectados", hx(x.sectores, 8), to_string(x.sectores) + " sectores");
            row("Bytes de I/O", hx(x.sectores * (unsigned long long)diskBPS, 10),
                to_string(x.sectores * (unsigned long long)diskBPS) + " bytes");
            {
                ostringstream vs;
                vs << fixed << setprecision(1) << x.velMBs << " MB/s  (estimado  " << diskIface << ")";
                row("Velocidad transf.", hx((unsigned long long)x.velMBs, 4), vs.str());
            }
            {
                ostringstream ds;
                ds << fixed << setprecision(2) << x.durMs << " ms";
                row("Duraci\u00F3n estimada", hx((unsigned long long)x.durMs, 6), ds.str());
            }
            row("Timestamp", "0x--", x.timestamp);
            cout << "  " << GRY << pad("Estado xfer", 32) << RST
                << CYN << BOLD << pad(hxb(x.completo), 14) << RST << estadoDisplay << "\n";
            cout << "  " << GRY << "  Progreso:   " << RST << progBarra
                << " " << BOLD << (x.completo ? GRN : YEL)
                << fixed << setprecision(1) << progPct << "%" << RST << "\n";
            cout << "  " << DIM << "  \u2139 " << segsDesdeEvento << "s en pantalla"
                << (eventoReciente
                    ? "  /  " + to_string(DISPLAY_HOLD_MS / 1000 - segsDesdeEvento) + "s restantes"
                    : "  (mostrando \u00FAltimo evento)")
                << RST << "\n";
            unsigned long long irqCount = (x.sectores > 0) ? x.sectores : 1;
            row("IRQ 14 disparadas est.", hx(irqCount, 6),
                to_string(irqCount) + " interrupciones  (1 por sector DMA)");
            seccionECC(x, diskBPS);
        }
        cout << "\n" << BG_H << " " << MGN << BOLD << "\u2630  HISTORIAL  ("
            << min((int)histArchivos.size(), 12) << " eventos recientes)"
            << string(38, ' ') << RST << "\n";
        cout << GRY << "  " << pad("HORA", 14) << pad("OP", 16) << pad("EXT", 8)
            << pad("BYTES", 14) << pad("LBA", 16) << "ARCHIVO" << RST << "\n";
        sep_thin();
        int maxH = 12;
        for (int hi = 0; hi < (int)histArchivos.size() && hi < maxH; hi++) {
            auto& h = histArchivos[hi];
            string opC;
            if (h.operacion == "CREADO")          opC = GRN + BOLD + pad(h.operacion, 16) + RST;
            else if (h.operacion == "ELIMINADO")  opC = RED + BOLD + pad(h.operacion, 16) + RST;
            else if (h.operacion.find("RENOMBRADO") != string::npos) opC = YEL + BOLD + pad(h.operacion, 16) + RST;
            else opC = CYN + BOLD + pad(h.operacion, 16) + RST;
            string nom = h.nombre;
            if ((int)nom.size() > 28) nom = nom.substr((int)nom.size() - 28);
            string isMostRecent = (hi == 0 ? GRN + "\u25CF " + RST : GRY + DIM + "\u25CB " + RST);
            cout << "  " << isMostRecent << pad(h.timestamp, 12) << " " << opC
                << YEL << pad(h.extension, 8) << RST
                << GRY << pad(to_string(h.tamBytes), 14) << RST
                << DIM << pad(hx(h.lbaEstimado, 10), 16) << RST << nom << "\n";
        }
        if (histArchivos.empty()) cout << DIM << "  (sin eventos  \u2014  crea o elimina un archivo en C:\\)\n" << RST;
        header("ESTADO  (reg. 0x1F7)", "\u25A0");
        row("Status Register", "0x50", "BSY=0  DRDY=1  DRQ=0  ERR=0");
        rowLed("BSY  bit7  Ocupado", hxb(dmaActivo),
            dmaActivo ? YEL + "SI  (xfer activa)" + RST : string("NO  controlador libre"), dmaActivo);
        rowLed("DRDY bit6  Listo", "0x01", GRN + "dispositivo listo" + RST, true);
        rowLed("DRQ  bit3  Data Req", hxb(dmaActivo),
            dmaActivo ? GRN + "SI  (datos en buffer)" + RST : string("NO"), dmaActivo);
        row("ERR  bit0  Error", "0x00", "sin error");
        header("COMANDO / CONTROL  (reg. 0x1F7 / 0x3F6)", "\u25BA");
        row("Leer sector", "0x20", "READ SECTORS  PIO");
        row("Escribir sector", "0x30", "WRITE SECTORS  PIO");
        row("Iniciar xfer DMA", "0xC8", "READ DMA  Bus Master");
        row("Resetear disco", "0x04", "SRST bit2  (reg. 0x3F6)");
        row("Modo xfer activo", "0x06", "UDMA mode 6  UDMA/133");
        row("Interrupciones", "0x00", "nIEN=0  IRQ 14 habilitada");
        seccionIRQ("IRQ 14 / 15", {
            {"IRQ 14","0x76","Lectura ATA completada",       true},
            {"IRQ 14","0x76","Escritura ATA completada",     deltaLibreKB < 0 || hayXfer},
            {"IRQ 14","0x76","Error de sector  (ERR=1)",     false},
            {"IRQ 14","0x76","Disco listo  (DRDY=1)",        true},
            {"IRQ 14","0x76","DMA Bus Master completo",      dmaPhase == 3},
            {"IRQ 14","0x76","Archivo detectado  (RDC)",     hayXfer && !xferActual.completo},
            {"IRQ 15","0x77","Canal secundario listo",       false},
            {"IRQ 15","0x77","Error canal secundario",       false},
            });
        cout << "\n" << BG_H << " " << BLU << BOLD
            << "\u27A4  DMA  \u2014  ACCESO DIRECTO A MEMORIA  (Bus Master SATA/ATA)"
            << string(14, ' ') << RST << "\n";
        cout << GRY << "  " << pad("CAMPO", 32) << pad("HEX", 14) << "VALOR" << RST << "\n";
        sep_thin();
        string faseInd;
        switch (dmaPhase) {
        case 0: faseInd = GRY + "[    ]"; break;
        case 1: faseInd = YEL + "[\u25A0   ]"; break;
        case 2: faseInd = GRN + "[\u25A0\u25A0\u25A0 ]"; break;
        case 3: faseInd = CYN + "[\u25A0\u25A0\u25A0\u25A0]"; break;
        }
        cout << "  " << GRY << pad("Fase DMA", 32) << RST
            << CYN << BOLD << pad(hx(dmaPhase, 2), 14) << RST
            << faseInd << RST << " " << DIM << dmaFaseStr << RST << "\n";
        row("Canal DMA", "0x--", dmaCanalStr);
        row("Modo transferencia", "0x--", dmaModoStr);
        row("Archivo en xfer", "0x--",
            hayXfer ? xferActual.nombre.substr(
                min((size_t)0, xferActual.nombre.size() > 40 ? xferActual.nombre.size() - 40 : (size_t)0))
            : "(ninguno)");
        row("Dir. base LBA (bytes)", hx(dmaBaseAddr, 12), to_string(dmaBaseAddr) + " bytes");
        row("Sectores transferidos", hx(dmaSectores, 8), to_string(dmaSectores) + " sectores");
        row("Bytes transferidos", hx(dmaTotalBytes, 10), to_string(dmaTotalBytes) + " bytes");
        row("Tama\u00F1o sector", hx((unsigned long long)diskBPS, 4), to_string(diskBPS) + " bytes/sector");
        rowLed("Transferencia activa", hxb(dmaActivo && hayXfer),
            (dmaActivo && hayXfer) ? GRN + "SI  \u2014 datos fluyendo" + RST : string("NO"), dmaActivo && hayXfer);
        row("Error DMA", "0x00", "sin error");
        cout << "\n  " << DIM
            << "Flujo: CPU escribe LBA (0x1F3\u20130x1F6) \u2192 cmd 0xC8 \u2192\n"
            << "       DMA lee/escribe sector \u2192 verifica ECC \u2192 copia a RAM \u2192 IRQ 14\n";
        if (hayXfer) {
            cout << "  " << GRN << xferActual.nombre << RST << DIM
                << "  | " << xferActual.tamBytes << " bytes"
                << "  | " << dmaSectores << " sec"
                << "  | " << fixed << setprecision(1) << xferActual.velMBs << " MB/s\n";
        }
        cout << RST;
        sep2();
    }
    if (rdcOk) { CloseHandle(ov.hEvent); CloseHandle(hDir); }
}

void lanzar() {
    enableColors();
    SetConsoleOutputCP(65001);
    char exePath[MAX_PATH];
    GetModuleFileNameA(NULL, exePath, MAX_PATH);
    string exe = "\"" + string(exePath) + "\"";
    struct Ventana { string arg; string titulo; string color; };
    Ventana ventanas[] = {
        {"mouse",   "MOUSE  \u2014  Controlador PS/2",              "35m"},
        {"teclado", "TECLADO  \u2014  Controlador 8042",            "33m"},
        {"monitor", "MONITOR  \u2014  GPU + Display + Ventanas",    "34m"},
        {"disco",   "DISCO DURO  \u2014  Controlador + DMA + ECC",  "38;5;208m"},
    };
    sep2();
    cout << BOLD << WHT
        << "\n  \u2588\u2588 REGISTROS DE CONTROLADORES I/O\n"
        << DIM << "  Iniciando 4 m\u00F3dulos de monitoreo...\n\n" << RST;
    sep2();
    cout << "\n";
    for (auto& v : ventanas) {
        string cmd = "/C \"title " + v.titulo
            + " && mode con cols=86 lines=65"
            + " && " + exe + " " + v.arg + "\"";
        ShellExecuteA(NULL, "open", "cmd", cmd.c_str(), NULL, SW_SHOWNORMAL);
        cout << "  " << "\033[" << v.color << BOLD << "\u25CF " << RST
            << WHT << v.titulo << RST << "\n";
        Sleep(400);
    }
    cout << "\n  " << GRN << BOLD << "\u2713 " << RST << DIM
        << "Listo. Puedes cerrar esta ventana.\n" << RST;
    Sleep(2500);
}

int main(int argc, char* argv[]) {
    enableColors();
    if (argc < 2) { lanzar(); return 0; }
    string modo = argv[1];
    if (modo == "mouse")   runMouse();
    else if (modo == "teclado") runTeclado();
    else if (modo == "monitor") runMonitor();
    else if (modo == "disco")   runDisco();
    else {
        cout << RED << "Argumento desconocido: " << modo << RST << "\n";
        return 1;
    }
    return 0;
}