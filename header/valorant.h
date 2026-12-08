#ifndef VALORANT_H_INCLUDED
#define VALORANT_H_INCLUDED

#ifdef __INTELLISENSE__
#ifndef __STRICT_ANSI__
#define __STRICT_ANSI__ 1
#endif
#endif

#include <iostream>

using namespace std;

// Constants for map types, roles, and game rules
const int NORMAL = 0, SPAWN_ATK = 1, SPAWN_DEF = 2, SITE = 3;
const int DUELIST = 0, CONTROLLER = 1, INITIATOR = 2, SENTINEL = 3;
const int ADMIN = 0, PLAYER = 1;
const int ATTACKER = 0, DEFENDER = 1;

const int INF = 1000000000;
const int MAX_TEAM = 5;
const int MAX_TURN = 25;
const int SPIKE_TIME = 8;
const int MAX_BOARD = 200;

// ADT node pointer typedefs
typedef struct elmVertex   *adrVertex;    // Graph : location node
typedef struct elmEdge     *adrEdge;      // Graph : directed weighted edge
typedef struct elmArea     *adrArea;      // MLL   : parent (map area)
typedef struct elmLokArea  *adrLokArea;   // MLL   : child (location in area)
typedef struct elmAgent    *adrAgent;     // DLL   : agent pool
typedef struct elmAnggota  *adrAnggota;   // DLL   : player / bot team member
typedef struct elmRiwayat  *adrRiwayat;   // DLL   : match history
typedef struct elmAkun     *adrAkun;      // SLL   : user account
typedef struct elmBantu    *adrBantu;     // SLL   : BFS queue, path, step stack

// 1. Helper SLL
struct elmBantu {
    adrVertex loc;
    int val;
    adrBantu next;
};
struct ListBantu {
    adrBantu first, last;
};

// 2. Directed Weighted Graph (Ascent Map)
struct Lokasi {
    string name;
    int type; // NORMAL / SPAWN_ATK / SPAWN_DEF / SITE
};
struct elmEdge {
    adrVertex dest;
    int time; // travel time in seconds (> 0)
    adrEdge next;
};
struct elmVertex {
    Lokasi info;
    adrEdge firstEdge;
    adrArea area;       // back-pointer to MLL parent (O(1) lookup)
    bool visited;       // BFS & Dijkstra marker
    int dist;           // shortest distance accumulator
    adrVertex parent;   // path tracker
    adrVertex next;
};
struct Graph {
    adrVertex first;
};

// 3. Multi Linked List (1-to-N): Area -> Location
struct elmLokArea {
    adrVertex loc;      // points directly to Graph vertex
    adrLokArea next, prev;
};
struct ListLokArea {
    adrLokArea first, last;
};
struct elmArea {
    string name;
    ListLokArea child;
    adrArea next, prev;
};
struct ListArea {
    adrArea first, last;
};

// 4. Doubly Linked List: Agent Pool, Team, History
struct Agent {
    string name;
    int role;
};
struct elmAgent {
    Agent info;
    adrAgent next, prev;
};
struct ListAgent {
    adrAgent first, last;
};

struct elmAnggota {
    adrAgent agent;     // points to node in Agent Pool
    int kills, deaths;  // cumulative member stats
    adrVertex pos;
    bool alive, hasSpike;
    int roundKills;
    ListBantu steps;    // step history SLL (for Back action)
    adrAnggota next, prev;
};
struct ListTim {
    adrAnggota first, last;
    int size;
};

struct Pertandingan {
    int id, side, turns, kills, deaths;
    bool win;
    string reason, mvp;
};
struct elmRiwayat {
    Pertandingan info;
    adrRiwayat next, prev;
};
struct ListRiwayat {
    adrRiwayat first, last;
};

// 5. Singly Linked List: User Accounts
struct Akun {
    string username, password;
    int role; // ADMIN / PLAYER
    int played, wins, losses, kills, deaths;
};
struct elmAkun {
    Akun info;
    ListTim team;        // account's team DLL
    ListRiwayat history; // account's match history DLL
    int nextId;
    adrAkun next;
};
struct ListAkun {
    adrAkun first;
};

// Round simulation state
struct Ronde {
    ListTim *atk, *def;
    adrAnggota lastAtk, lastDef;
    bool atkTurn;
    int turn;
    bool planted;
    adrVertex spikePos;
    int spikeTimer;
    bool gaveUp;
    int gaveUpSide;
};

// Basic manual helpers (game.cpp)
int panjangString(string s);
bool samaTanpaKapital(string a, string b);
bool lebihKecilAbjad(string a, string b);
bool hanyaAlfanumerik(string s);
int angkaAcak(int minVal, int maxVal);
int bacaInt(string prompt, int minVal, int maxVal);
string bacaBaris(string prompt);
bool konfirmasi(string prompt);
string namaRoleAgent(int role);
string namaTipeLokasi(int type);

// Linear module: SLL & DLL (linier.cpp)
// --- Helper SLL ---
void createBantu(ListBantu &L);
adrBantu allocateBantu(adrVertex v, int val);
bool isEmptyBantu(ListBantu L);
void insertFirstBantu(ListBantu &L, adrBantu p);
void insertLastBantu(ListBantu &L, adrBantu p);
void deleteFirstBantu(ListBantu &L, adrBantu &p);
void clearBantu(ListBantu &L);
void printRuteBantu(ListBantu L);

// --- Account SLL ---
void createListAkun(ListAkun &L);
adrAkun allocateAkun(string u, string p, int role);
void insertLastAkun(ListAkun &L, adrAkun a);
void deleteFirstAkun(ListAkun &L, adrAkun &p);
void deleteAfterAkun(ListAkun &L, adrAkun prec, adrAkun &p);
adrAkun findAkun(ListAkun L, string u);
int countAdmin(ListAkun L);
bool hapusAkun(ListAkun &L, adrAkun target, adrAkun curr);
void printAkun(ListAkun L);
adrAkun autentikasi(ListAkun L, string u, string p);
bool validasiUsernameBaru(ListAkun L, string u);
void tampilLeaderboard(ListAkun L, adrAkun curr);
void clearAkun(ListAkun &L);

// --- Agent Pool DLL ---
void createListAgent(ListAgent &L);
adrAgent allocateAgent(string name, int role);
void insertFirstAgent(ListAgent &L, adrAgent p);
void insertLastAgent(ListAgent &L, adrAgent p);
void insertAfterAgent(ListAgent &L, adrAgent prec, adrAgent p);
void deleteFirstAgent(ListAgent &L, adrAgent &p);
void deleteLastAgent(ListAgent &L, adrAgent &p);
void deleteAfterAgent(ListAgent &L, adrAgent prec, adrAgent &p);
adrAgent findAgent(ListAgent L, string name);
adrAgent findAgentKe(ListAgent L, int pos);
int countAgent(ListAgent L);
int hitungPemakaiAgent(ListAkun LA, adrAgent ag);
void hapusAgentAman(ListAgent &LP, ListAkun &LA, adrAgent ag);
void printAgentMaju(ListAgent L);
void printAgentMundur(ListAgent L);
void bubbleSortAgent(ListAgent &L, bool asc);
void clearAgent(ListAgent &L);

// --- Team DLL ---
void createListTim(ListTim &T);
adrAnggota allocateAnggota(adrAgent ag);
void insertFirstAnggota(ListTim &T, adrAnggota p);
void insertLastAnggota(ListTim &T, adrAnggota p);
void insertAfterAnggota(ListTim &T, adrAnggota prec, adrAnggota p);
void deleteFirstAnggota(ListTim &T, adrAnggota &p);
void deleteLastAnggota(ListTim &T, adrAnggota &p);
void deleteAfterAnggota(ListTim &T, adrAnggota prec, adrAnggota &p);
adrAnggota findAnggota(ListTim T, string agentName);
void tukarAnggota(ListTim &T, adrAnggota p, adrAnggota q);
void insertionSortTim(ListTim &T, bool byKills, bool asc);
adrAnggota anggotaHidupBerikut(ListTim T, adrAnggota last);
int hitungHidup(ListTim T);
void printTimMaju(ListTim T);
void printTimMundur(ListTim T);
void clearTim(ListTim &T);

// --- Match History DLL ---
void createListRiwayat(ListRiwayat &L);
adrRiwayat allocateRiwayat(Pertandingan info);
void insertLastRiwayat(ListRiwayat &L, adrRiwayat p);
void deleteFirstRiwayat(ListRiwayat &L, adrRiwayat &p);
void deleteLastRiwayat(ListRiwayat &L, adrRiwayat &p);
void deleteAfterRiwayat(ListRiwayat &L, adrRiwayat prec, adrRiwayat &p);
bool hapusRiwayatNomor(ListRiwayat &L, int id);
void printRiwayatTerbaru(ListRiwayat L);
void clearRiwayat(ListRiwayat &L);

// Nonlinear module: MLL & Graph (nonlinier.cpp)
// --- Area MLL (1-to-N) ---
void createListArea(ListArea &LA);
adrArea allocateArea(string name);
adrLokArea allocateChild(adrVertex v);
void insertLastArea(ListArea &LA, adrArea A);
void deleteFirstArea(ListArea &LA, adrArea &p);
void deleteLastArea(ListArea &LA, adrArea &p);
void deleteAfterArea(ListArea &LA, adrArea prec, adrArea &p);
void insertLastChild(ListLokArea &LC, adrLokArea c);
void deleteFirstChild(ListLokArea &LC, adrLokArea &p);
void deleteLastChild(ListLokArea &LC, adrLokArea &p);
void deleteAfterChild(ListLokArea &LC, adrLokArea prec, adrLokArea &p);
adrArea findArea(ListArea LA, string name);
void tambahLokasiKeArea(adrArea A, adrVertex v);
adrLokArea findChild(ListLokArea LC, adrVertex v);
bool pindahLokasiArea(adrVertex v, adrArea dst);
bool hapusAreaKosong(ListArea &LA, adrArea A);
adrArea cariAreaDariLokasi(Graph G, string locName);
void printAreaLengkap(ListArea LA);
void clearArea(ListArea &LA);

// --- Map Graph ---
void createGraph(Graph &G);
adrVertex allocateVertex(string name, int type);
adrEdge allocateEdge(adrVertex dst, int time);
void insertLastVertex(Graph &G, adrVertex v);
void deleteFirstVertex(Graph &G, adrVertex &p);
void deleteAfterVertex(Graph &G, adrVertex prec, adrVertex &p);
void insertLastEdge(adrVertex src, adrEdge e);
void deleteFirstEdge(adrVertex src, adrEdge &p);
void deleteAfterEdge(adrVertex src, adrEdge prec, adrEdge &p);
adrVertex findVertex(Graph G, string name);
adrVertex findSpawn(Graph G, int spawnType);
adrEdge findEdge(adrVertex src, adrVertex dst);
bool tambahJalur(Graph &G, string src, string dst, int time, bool twoWay);
bool hapusJalur(Graph &G, string src, string dst, bool twoWay);
void hapusLokasi(Graph &G, adrVertex v);
int inDegree(Graph G, adrVertex v);
int outDegree(adrVertex v);
void resetPenanda(Graph &G);
bool bfsRute(Graph &G, adrVertex src, adrVertex dst, int &steps);
int dijkstra(Graph &G, adrVertex src, adrVertex dst);
ListBantu susunRute(adrVertex dst);
bool validasiMap(Graph &G, bool showMsg);
void printGraph(Graph G);
void clearGraph(Graph &G);

// Seed data, round simulation, and menu (game.cpp)
void muatDataAwal(ListAkun &LA, ListAgent &LP, ListArea &LAr, Graph &G);
void hapusSemuaData(ListAkun &LA, ListAgent &LP, ListArea &LAr, Graph &G);
void mulaiRonde(adrAkun player, ListAgent LP, ListArea LAr, Graph &G);
void jalankanMenuUtama(ListAkun &LA, ListAgent &LP, ListArea &LAr, Graph &G);

#endif // VALORANT_H_INCLUDED
