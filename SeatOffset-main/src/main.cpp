// SeatOffset: desloca o motorista dentro do carro, por modelo, sem editar o dff. Painel in-game. AML 64 bits.
#include <mod/amlmod.h>
#include <mod/logger.h>
#include "isautils.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <fstream>
#include <map>
#include <set>
#include <vector>
#include <sys/stat.h>

MYMOD(net.seatoffset, SeatOffset, 1.2, Claude)

// offsets 64 bits (libGTASA 2.10, verificados no desmontado de CPed::SetPedPositionInCar)
static const int OFF_PED_VEHICLE   = 0x708; // CPed::m_pMyVehicle
static const int OFF_VEH_MODEL     = 0x32;  // CEntity::m_nModelIndex (int16)
static const int OFF_VEH_DRIVER    = 0x5A0; // CVehicle::m_pDriver
static const int OFF_MI_VEHSTRUCT  = 0x90;  // CVehicleModelInfo::m_pVehicleStruct
static const int OFF_SEAT_FRONT    = 0x30;  // m_positions[4] (DUMMY_SEAT_FRONT)
// estilo de sentar = tHandlingData::AnimGroup (indice em CVehicleAnimGroupData::m_vehicleAnimGroups[30])
// offsets 64 bits conferidos no desmontado: CAutomobile::CAutomobile, CTaskSimpleCarDrive::ProcessPed e DWARF
static const int OFF_MI_HANDLINGID = 0x7A;  // CVehicleModelInfo::m_handlingId (uint8)
static const int OFF_HND_TABLE     = 0x14;  // cHandlingDataMgr::m_aHandlingData
static const int HND_SIZE          = 0xE0;  // sizeof(tHandlingData) alinhado (stride usado pelo jogo)
static const int OFF_HND_ANIMGROUP = 0xDE;  // tHandlingData::AnimGroup (uint8)
static const int NUM_HANDLINGS     = 210;
static const int NUM_ANIMGROUPS    = 30;
static const int ANIMGROUP_SIZE    = 148;   // sizeof(CVehicleAnimGroup)

struct V3 { float x, y, z; };
struct V2 { float x, y; };
struct CRect { float left, bottom, right, top; };
struct CRGBA { unsigned char r, g, b, a; };

static void** g_modelInfoPtrs = nullptr;
static std::map<int, V3> g_off; // modelo -> offset (x direita, y frente, z cima, ponto de vista do motorista)
static std::map<int, int> g_style; // modelo -> AnimGroup (estilo de sentar)
static std::map<int, int> g_group; // AnimGroup original -> AnimGroup novo (vale para todos os carros daquele grupo)
static char* g_handlingMgr = nullptr; // mod_HandlingManager
static char* g_animGroups = nullptr;  // CVehicleAnimGroupData::m_vehicleAnimGroups
static unsigned char g_origAnim[256];
static bool g_hasOrig[256];
static bool g_dirty = true;

// nativos
static int (*ScreenGetWidth)() = nullptr;
static int (*ScreenGetHeight)() = nullptr;
static void (*FontPrint)(float, float, unsigned short*) = nullptr;
static void (*AsciiToGxt)(const char*, unsigned short*) = nullptr;
static void (*FontRender)() = nullptr;
static void (*FontSetOrientation)(unsigned char) = nullptr;
static void (*FontSetScale)(float) = nullptr;
static void (*FontSetStyle)(unsigned char) = nullptr;
static void (*FontSetWrapx)(float) = nullptr;
static void (*FontSetProp)(unsigned char) = nullptr;
static void (*FontSetColor)(CRGBA*) = nullptr; // CRGBA e passado por referencia (ponteiro) no ARM64
static void (*FontSetShadow)(signed char) = nullptr;
static void (*DrawRect)(const CRect&, const CRGBA&) = nullptr;
static bool (*TouchDown)(int) = nullptr;
static V2 (*TouchPos)(int) = nullptr;
static void* (*FindPlayerPed)(int) = nullptr;
static void* (*FindPlayerVehicle)(int, bool) = nullptr;

// config da interface (espaco virtual 1030x448)
static float cfgToggleX = 8, cfgToggleY = 170, cfgPanelX = 90, cfgPanelY = 110;
static float cfgText = 1.0f, cfgTextDY = 0.0f;
static int g_enabled = 1; // botao de edicao (liga/desliga no menu do SAUtils; salvo no ini)

static const char* kNames[212] = {
    "Landstalker",
    "Bravura",
    "Buffalo",
    "Linerunner",
    "Perennial",
    "Sentinel",
    "Dumper",
    "Fire Truck",
    "Trashmaster",
    "Stretch",
    "Manana",
    "Infernus",
    "Voodoo",
    "Pony",
    "Mule",
    "Cheetah",
    "Ambulance",
    "Leviathan",
    "Moonbeam",
    "Esperanto",
    "Taxi",
    "Washington",
    "Bobcat",
    "Mr. Whoopee",
    "BF Injection",
    "Hunter",
    "Premier",
    "Enforcer",
    "Securicar",
    "Banshee",
    "Predator",
    "Bus",
    "Rhino",
    "Barracks",
    "Hotknife",
    "Artic Trailer 1",
    "Previon",
    "Coach",
    "Cabbie",
    "Stallion",
    "Rumpo",
    "RC Bandit",
    "Romero",
    "Packer",
    "Monster",
    "Admiral",
    "Squalo",
    "Seasparrow",
    "Pizzaboy",
    "Tram",
    "Artic Trailer 2",
    "Turismo",
    "Speeder",
    "Reefer",
    "Tropic",
    "Flatbed",
    "Yankee",
    "Caddy",
    "Solair",
    "Berkley's RC Van",
    "Skimmer",
    "PCJ-600",
    "Faggio",
    "Freeway",
    "RC Baron",
    "RC Raider",
    "Glendale",
    "Oceanic",
    "Sanchez",
    "Sparrow",
    "Patriot",
    "Quad",
    "Coastguard",
    "Dinghy",
    "Hermes",
    "Sabre",
    "Rustler",
    "ZR-350",
    "Walton",
    "Regina",
    "Comet",
    "BMX",
    "Burrito",
    "Camper",
    "Marquis",
    "Baggage",
    "Dozer",
    "Maverick",
    "News Chopper",
    "Rancher",
    "FBI Rancher",
    "Virgo",
    "Greenwood",
    "Jetmax",
    "Hotring Racer",
    "Sandking",
    "Blista Compact",
    "Police Maverick",
    "Boxville",
    "Benson",
    "Mesa",
    "RC Goblin",
    "Hotring Racer A",
    "Hotring Racer B",
    "Bloodring Banger",
    "Rancher Lure",
    "Super GT",
    "Elegant",
    "Journey",
    "Bike",
    "Mountain Bike",
    "Beagle",
    "Cropduster",
    "Stuntplane",
    "Tanker",
    "Roadtrain",
    "Nebula",
    "Majestic",
    "Buccaneer",
    "Shamal",
    "Hydra",
    "FCR-900",
    "NRG-500",
    "HPV1000",
    "Cement Truck",
    "Tow Truck",
    "Fortune",
    "Cadrona",
    "FBI Truck",
    "Willard",
    "Forklift",
    "Tractor",
    "Combine Harvester",
    "Feltzer",
    "Remington",
    "Slamvan",
    "Blade",
    "Freight",
    "Streak",
    "Vortex",
    "Vincent",
    "Bullet",
    "Clover",
    "Sadler",
    "Fire Truck Ladder",
    "Hustler",
    "Intruder",
    "Primo",
    "Cargobob",
    "Tampa",
    "Sunrise",
    "Merit",
    "Utility Van",
    "Nevada",
    "Yosemite",
    "Windsor",
    "Monster A",
    "Monster B",
    "Uranus",
    "Jester",
    "Sultan",
    "Stratum",
    "Elegy",
    "Raindance",
    "RC Tiger",
    "Flash",
    "Tahoma",
    "Savanna",
    "Bandito",
    "Freight Flat Trailer",
    "Streak Trailer",
    "Kart",
    "Mower",
    "Dune",
    "Sweeper",
    "Broadway",
    "Tornado",
    "AT-400",
    "DFT-30",
    "Huntley",
    "Stafford",
    "BF-400",
    "Newsvan",
    "Tug",
    "Petrol Trailer",
    "Emperor",
    "Wayfarer",
    "Euros",
    "Hotdog",
    "Club",
    "Freight Box Trailer",
    "Artic Trailer 3",
    "Andromada",
    "Dodo",
    "RC Cam",
    "Launch",
    "Police LS",
    "Police SF",
    "Police LV",
    "Police Ranger",
    "Picador",
    "S.W.A.T.",
    "Alpha",
    "Phoenix",
    "Glendale Damaged",
    "Sadler Damaged",
    "Baggage Trailer A",
    "Baggage Trailer B",
    "Tug Stairs Trailer",
    "Boxville Mission",
    "Farm Trailer",
    "Utility Trailer"
};

static const float kSteps[] = {1.0f, 0.5f, 0.2f, 0.1f, 0.05f, 0.01f};
static const int kNumSteps = 6;
static int g_step = 3; // 0.1
static bool g_open = false;
static ISAUtils* sautils = nullptr;

static std::string IniPath()
{
    std::string dir = std::string(aml->GetConfigPath()) + "/seatOffset";
    mkdir(dir.c_str(), 0777);
    return dir + "/seatOffset.ini";
}

static const char* NameOf(int id) { return (id >= 400 && id <= 611) ? kNames[id - 400] : ""; }

static void SaveCfg()
{
    FILE* f = fopen(IniPath().c_str(), "w");
    if (!f) return;
    fprintf(f,
        "; SeatOffset - posicao do motorista por modelo de veiculo\n"
        "; Ajuste dentro do jogo: entre no carro como motorista e toque no botao SEAT.\n"
        "; Linhas de veiculo: ID=X Y Z  (metros, do ponto de vista do motorista)\n"
        ";   X: + direita, - esquerda | Y: + frente, - tras | Z: + cima, - baixo\n"
        "; Aceita decimais com ponto ou virgula (ex.: 0.15 ou 0,15). Veiculos sem linha ficam originais.\n"
        ";   4o valor opcional = estilo de sentar (AnimGroup 0-29): ID=X Y Z S. Sem ele, o estilo original e mantido.\n"
        ";   Para so mudar o estilo: ID=0 0 0 S\n"
        "; GroupN=M troca o estilo N por M em todos os carros que usam N (ex.: Group0=5)\n"
        "; So aparecem aqui os veiculos que voce ja configurou.\n"
        "; Posicao/tamanho da interface (espaco 1030x448)\n"
        "EditButton=%d\nToggleX=%g\nToggleY=%g\nPanelX=%g\nPanelY=%g\nTextScale=%g\nTextOffsetY=%g\n\n",
        g_enabled, cfgToggleX, cfgToggleY, cfgPanelX, cfgPanelY, cfgText, cfgTextDY);
    for (auto& kv : g_group) fprintf(f, "Group%d=%d\n", kv.first, kv.second);
    std::set<int> ids;
    for (auto& kv : g_off) ids.insert(kv.first);
    for (auto& kv : g_style) ids.insert(kv.first);
    for (int id : ids)
    {
        V3 v = {0, 0, 0};
        auto o = g_off.find(id);
        if (o != g_off.end()) v = o->second;
        auto st = g_style.find(id);
        if (st != g_style.end()) fprintf(f, "%d=%g %g %g %d # %s\n", id, v.x, v.y, v.z, st->second, NameOf(id));
        else fprintf(f, "%d=%g %g %g # %s\n", id, v.x, v.y, v.z, NameOf(id));
    }
    fclose(f);
}

static float ToF(std::string v)
{
    for (char& c : v) if (c == ',') c = '.';
    return (float)atof(v.c_str());
}

static bool ParseVehLine(std::string s, int& id, V3& v, int& style)
{
    size_t c = s.find_first_of("#;");
    if (c != std::string::npos) s.resize(c);
    size_t eq = s.find('=');
    if (eq == std::string::npos) return false;
    id = atoi(s.substr(0, eq).c_str());
    style = -1;
    std::string val = s.substr(eq + 1);
    while (!val.empty() && isspace((unsigned char)val.back())) val.pop_back();
    size_t st = val.find_first_not_of(" \t");
    if (st == std::string::npos) return false;
    val = val.substr(st);
    if (val.find_first_of(" \t") != std::string::npos)
    {
        for (char& ch : val) if (ch == ',') ch = '.';
        int n = sscanf(val.c_str(), "%f %f %f %d", &v.x, &v.y, &v.z, &style);
        if (n < 4) style = -1;
        return n >= 3;
    }
    return sscanf(val.c_str(), "%f,%f,%f", &v.x, &v.y, &v.z) == 3; // formato antigo: X,Y,Z
}

static void LoadCfg()
{
    std::string p = IniPath();
    struct stat st;
    g_off.clear(); g_style.clear(); g_group.clear();
    if (stat(p.c_str(), &st) != 0) { SaveCfg(); return; }
    std::ifstream in(p);
    std::string line;
    while (std::getline(in, line))
    {
        if (line.empty() || line[0] == ';' || line[0] == '#') continue;
        if (isdigit((unsigned char)line[0]))
        {
            int id, style; V3 v;
            if (ParseVehLine(line, id, v, style))
            {
                if (!(v.x == 0 && v.y == 0 && v.z == 0)) g_off[id] = v;
                if (style >= 0 && style < NUM_ANIMGROUPS) g_style[id] = style;
            }
        }
        else
        {
            size_t eq = line.find('=');
            if (eq == std::string::npos) continue;
            std::string k = line.substr(0, eq), val = line.substr(eq + 1);
            size_t c = val.find('#'); if (c != std::string::npos) val.resize(c);
            float f = ToF(val);
            if (k.compare(0, 5, "Group") == 0)
            {
                int a = atoi(k.c_str() + 5), b = (int)f;
                if (a >= 0 && a < NUM_ANIMGROUPS && b >= 0 && b < NUM_ANIMGROUPS && a != b) g_group[a] = b;
            }
            else if (k == "EditButton") g_enabled = f != 0 ? 1 : 0;
            else if (k == "ToggleX") cfgToggleX = f; else if (k == "ToggleY") cfgToggleY = f;
            else if (k == "PanelX") cfgPanelX = f; else if (k == "PanelY") cfgPanelY = f;
            else if (k == "TextScale") cfgText = f; else if (k == "TextOffsetY") cfgTextDY = f;
        }
    }
    SaveCfg(); // normaliza o arquivo (migra formato antigo)
}

static char* HandlingOfModel(int model, int* hidOut)
{
    if (model < 400 || model > 611 || !g_modelInfoPtrs || !g_handlingMgr) return nullptr;
    char* mi = (char*)g_modelInfoPtrs[model];
    if (!mi) return nullptr;
    int hid = *(unsigned char*)(mi + OFF_MI_HANDLINGID);
    if (hid >= NUM_HANDLINGS) return nullptr;
    if (hidOut) *hidOut = hid;
    return g_handlingMgr + OFF_HND_TABLE + hid * HND_SIZE;
}

// grava o AnimGroup no handling de cada modelo (o jogo le esse byte em todas as tasks de carro)
// prioridade: estilo do modelo > troca por grupo (GroupN=M) > original
static void ApplyStyles()
{
    int tgt[NUM_HANDLINGS];
    for (int i = 0; i < NUM_HANDLINGS; i++) tgt[i] = -1;
    for (int model = 400; model <= 611; model++)
    {
        int hid; char* hd = HandlingOfModel(model, &hid);
        if (!hd) continue;
        if (!g_hasOrig[hid]) { g_origAnim[hid] = *(unsigned char*)(hd + OFF_HND_ANIMGROUP); g_hasOrig[hid] = true; }
        auto g = g_group.find(g_origAnim[hid]);
        if (g != g_group.end()) tgt[hid] = g->second;
    }
    for (auto& kv : g_style)
    {
        int hid; char* hd = HandlingOfModel(kv.first, &hid);
        if (hd) tgt[hid] = kv.second;
    }
    for (int hid = 0; hid < NUM_HANDLINGS; hid++)
    {
        if (!g_hasOrig[hid]) continue;
        *(unsigned char*)(g_handlingMgr + OFF_HND_TABLE + hid * HND_SIZE + OFF_HND_ANIMGROUP) =
            (unsigned char)(tgt[hid] >= 0 ? tgt[hid] : g_origAnim[hid]);
    }
}

static int OrigStyleOf(int model)
{
    int hid; char* hd = HandlingOfModel(model, &hid);
    if (!hd) return -1;
    return g_hasOrig[hid] ? g_origAnim[hid] : *(unsigned char*)(hd + OFF_HND_ANIMGROUP);
}

// grupo "vazio" (nao definido no animgrp) quebraria a pose; so aceita grupos com dados
static bool StyleValid(int s)
{
    if (s < 0 || s >= NUM_ANIMGROUPS) return false;
    if (!g_animGroups) return true;
    char* e = g_animGroups + s * ANIMGROUP_SIZE;
    return e[0] != 0 || e[1] != 0 || *(int*)(e + 4) != 0;
}

static void ChangeStyle(int model, int dir)
{
    int cur = g_style.count(model) ? g_style[model] : -1, n = cur;
    for (int k = 0; k <= NUM_ANIMGROUPS + 1; k++)
    {
        n += dir;
        if (n < -1) n = NUM_ANIMGROUPS - 1;
        if (n >= NUM_ANIMGROUPS) n = -1;
        if (n == -1 || StyleValid(n)) break;
    }
    if (n == -1) g_style.erase(model); else g_style[model] = n;
    g_dirty = true;
    SaveCfg();
}

DECL_HOOKv(CPed_SetPedPositionInCar, void* self)
{
    char* veh = *(char**)((char*)self + OFF_PED_VEHICLE);
    if (!veh || !g_modelInfoPtrs || g_off.empty() || *(void**)(veh + OFF_VEH_DRIVER) != self)
    {
        CPed_SetPedPositionInCar(self);
        return;
    }
    int model = *(int16_t*)(veh + OFF_VEH_MODEL);
    auto it = g_off.find(model);
    char* mi = (model >= 0 && model < 20000) ? (char*)g_modelInfoPtrs[model] : nullptr;
    char* vs = mi ? *(char**)(mi + OFF_MI_VEHSTRUCT) : nullptr;
    if (it == g_off.end() || !vs)
    {
        CPed_SetPedPositionInCar(self);
        return;
    }
    V3* seat = (V3*)(vs + OFF_SEAT_FRONT);
    V3 orig = *seat;
    // o jogo nega o X para o motorista, entao subtrai-se aqui
    seat->x -= it->second.x;
    seat->y += it->second.y;
    seat->z += it->second.z;
    CPed_SetPedPositionInCar(self);
    *seat = orig;
}

// ---------------- painel in-game ----------------
static float gSX = 1, gSY = 1;
static unsigned short g_gxt[0x100];

static void Box(float x, float y, float w, float h, CRGBA c)
{
    CRect r = {x * gSX, y * gSY, (x + w) * gSX, (y + h) * gSY};
    DrawRect(r, c);
}

static void Text(const char* s, float x, float y)
{
    AsciiToGxt(s, g_gxt);
    FontSetWrapx(10000.0f);
    FontSetOrientation(1);
    FontSetShadow(0);
    FontSetScale(1.5f * gSY * cfgText);
    FontSetStyle(1);
    FontSetProp(1);
    CRGBA white = {255, 255, 255, 255};
    FontSetColor(&white);
    FontPrint(x * gSX, (y + cfgTextDY) * gSY, g_gxt);
    FontRender();
}

enum { ACT_TOGGLE = 1, ACT_AXIS = 10, ACT_STEP = 20, ACT_STYLE = 30 }; // AXIS: 10+eixo*2+(0 menos,1 mais) | STEP: 20 menor, 21 maior
struct Btn { float x, y, w, h; const char* label; int act; };

static void Layout(std::vector<Btn>& b)
{
    b.push_back({cfgToggleX, cfgToggleY, 64, 28, "SEAT", ACT_TOGGLE});
    if (!g_open) return;
    float px = cfgPanelX, py = cfgPanelY;
    for (int i = 0; i < 3; i++)
    {
        float y = py + 6 + 34 * (i + 1);
        b.push_back({px + 60, y, 44, 28, "-", ACT_AXIS + i * 2});
        b.push_back({px + 190, y, 44, 28, "+", ACT_AXIS + i * 2 + 1});
    }
    float y = py + 6 + 34 * 4;
    b.push_back({px + 60, y, 44, 28, "<", ACT_STEP});
    b.push_back({px + 190, y, 44, 28, ">", ACT_STEP + 1});
    y = py + 6 + 34 * 5;
    b.push_back({px + 60, y, 44, 28, "-", ACT_STYLE});
    b.push_back({px + 190, y, 44, 28, "+", ACT_STYLE + 1});
}

static void ApplyAxis(int model, int axis, int dir)
{
    V3& v = g_off[model];
    float* p = axis == 0 ? &v.x : (axis == 1 ? &v.y : &v.z);
    *p = roundf((*p + dir * kSteps[g_step]) * 1000.0f) / 1000.0f;
    if (v.x == 0 && v.y == 0 && v.z == 0) g_off.erase(model);
    SaveCfg();
}

static void OnTap(const Btn& b, int model)
{
    if (b.act == ACT_TOGGLE) { g_open = !g_open; return; }
    if (b.act >= ACT_STYLE) { ChangeStyle(model, b.act == ACT_STYLE ? -1 : 1); return; }
    if (b.act >= ACT_STEP)
    {
        g_step += (b.act == ACT_STEP) ? -1 : 1;
        if (g_step < 0) g_step = 0;
        if (g_step >= kNumSteps) g_step = kNumSteps - 1;
        return;
    }
    int a = b.act - ACT_AXIS;
    ApplyAxis(model, a / 2, (a % 2) ? 1 : -1);
}

static bool g_prevDown[10];

static void DrawPanel()
{
    if (!DrawRect || !FontPrint || !TouchDown || !TouchPos || !FindPlayerPed || !FindPlayerVehicle) return;
    char* ped = (char*)FindPlayerPed(-1);
    char* veh = (char*)FindPlayerVehicle(-1, false);
    if (ped && g_dirty && g_handlingMgr && g_modelInfoPtrs) { ApplyStyles(); g_dirty = false; }
    bool driver = ped && veh && *(void**)(veh + OFF_VEH_DRIVER) == (void*)ped;
    float sw = (float)ScreenGetWidth(), sh = (float)ScreenGetHeight();
    gSX = sw / 1030.0f; gSY = sh / 448.0f;

    bool cur[10];
    for (int i = 0; i < 10; i++) cur[i] = TouchDown(i);
    if (!driver || !g_enabled) { g_open = false; for (int i = 0; i < 10; i++) g_prevDown[i] = cur[i]; return; }
    int model = *(int16_t*)(veh + OFF_VEH_MODEL);

    std::vector<Btn> btns;
    Layout(btns);

    for (int i = 0; i < 10; i++)
    {
        if (cur[i] && !g_prevDown[i])
        {
            V2 p = TouchPos(i);
            float vx = p.x / gSX, vy = p.y / gSY;
            for (auto& b : btns)
                if (vx >= b.x && vx <= b.x + b.w && vy >= b.y && vy <= b.y + b.h) { OnTap(b, model); break; }
        }
        g_prevDown[i] = cur[i];
    }
    btns.clear();
    Layout(btns);

    // desenho
    if (g_open)
    {
        Box(cfgPanelX, cfgPanelY, 250, 6 + 34 * 6, {0, 0, 0, 170});
        char buf[96];
        snprintf(buf, sizeof(buf), "%d %s", model, NameOf(model));
        Text(buf, cfgPanelX + 10, cfgPanelY + 6);
        V3 v = {0, 0, 0};
        auto it = g_off.find(model);
        if (it != g_off.end()) v = it->second;
        const char* ax[3] = {"X", "Y", "Z"};
        float vals[3] = {v.x, v.y, v.z};
        for (int i = 0; i < 3; i++)
        {
            float y = cfgPanelY + 6 + 34 * (i + 1);
            Text(ax[i], cfgPanelX + 12, y);
            snprintf(buf, sizeof(buf), "%.3f", vals[i]);
            Text(buf, cfgPanelX + 110, y);
        }
        float y = cfgPanelY + 6 + 34 * 4;
        Text("Passo", cfgPanelX + 4, y);
        snprintf(buf, sizeof(buf), "%g", kSteps[g_step]);
        Text(buf, cfgPanelX + 112, y);
        y = cfgPanelY + 6 + 34 * 5;
        Text("Estilo", cfgPanelX + 4, y);
        auto st = g_style.find(model);
        if (st != g_style.end()) snprintf(buf, sizeof(buf), "%d", st->second);
        else snprintf(buf, sizeof(buf), "Orig %d", OrigStyleOf(model));
        Text(buf, cfgPanelX + 108, y);
    }
    for (auto& b : btns)
    {
        Box(b.x, b.y, b.w, b.h, {60, 60, 60, 220});
        Text(b.label, b.x + (strlen(b.label) == 1 ? b.w * 0.38f : 8.0f), b.y + 1);
    }
}

DECL_HOOKv(CHud_Draw, void* self)
{
    CHud_Draw(self);
    DrawPanel();
}

static const char* kSwitch[] = {"OFF", "ON"};
static void OnEditToggled(int oldVal, int newVal, void* data)
{
    g_enabled = newVal ? 1 : 0;
    if (!g_enabled) g_open = false;
    SaveCfg();
}

extern "C" void OnModLoad()
{
    LoadCfg();
    if ((sautils = (ISAUtils*)GetInterface("SAUtils")))
    {
        sautils->AddClickableItem(eTypeOfSettings::SetType_Mods, "Seat Offset - Edit button", g_enabled, 0, 1, kSwitch, OnEditToggled);
    }
    void* h = aml->GetLibHandle("libGTASA.so");
    SET_TO(g_modelInfoPtrs, aml->GetSym(h, "_ZN10CModelInfo16ms_modelInfoPtrsE"));
    SET_TO(g_handlingMgr, aml->GetSym(h, "mod_HandlingManager"));
    SET_TO(g_animGroups, aml->GetSym(h, "_ZN21CVehicleAnimGroupData19m_vehicleAnimGroupsE"));
    SET_TO(ScreenGetWidth, aml->GetSym(h, "_Z17OS_ScreenGetWidthv"));
    SET_TO(ScreenGetHeight, aml->GetSym(h, "_Z18OS_ScreenGetHeightv"));
    SET_TO(FontPrint, aml->GetSym(h, "_ZN5CFont11PrintStringEffPt"));
    SET_TO(AsciiToGxt, aml->GetSym(h, "_Z14AsciiToGxtCharPKcPt"));
    SET_TO(FontRender, aml->GetSym(h, "_ZN5CFont16RenderFontBufferEv"));
    SET_TO(FontSetOrientation, aml->GetSym(h, "_ZN5CFont14SetOrientationEh"));
    SET_TO(FontSetScale, aml->GetSym(h, "_ZN5CFont8SetScaleEf"));
    SET_TO(FontSetStyle, aml->GetSym(h, "_ZN5CFont12SetFontStyleEh"));
    SET_TO(FontSetWrapx, aml->GetSym(h, "_ZN5CFont8SetWrapxEf"));
    SET_TO(FontSetProp, aml->GetSym(h, "_ZN5CFont15SetProportionalEh"));
    SET_TO(FontSetColor, aml->GetSym(h, "_ZN5CFont8SetColorE5CRGBA"));
    SET_TO(FontSetShadow, aml->GetSym(h, "_ZN5CFont21SetDropShadowPositionEa"));
    SET_TO(DrawRect, aml->GetSym(h, "_ZN9CSprite2d8DrawRectERK5CRectRK5CRGBA"));
    SET_TO(TouchDown, aml->GetSym(h, "_ZN15CTouchInterface11IsTouchDownEi"));
    SET_TO(TouchPos, aml->GetSym(h, "_ZN15CTouchInterface16GetTouchPositionEi"));
    SET_TO(FindPlayerPed, aml->GetSym(h, "_Z13FindPlayerPedi"));
    SET_TO(FindPlayerVehicle, aml->GetSym(h, "_Z17FindPlayerVehicleib"));
    HOOK(CHud_Draw, aml->GetSym(h, "_ZN4CHud4DrawEv"));
    if (!g_modelInfoPtrs) return;
    HOOK(CPed_SetPedPositionInCar, aml->GetSym(h, "_ZN4CPed19SetPedPositionInCarEv"));
}
