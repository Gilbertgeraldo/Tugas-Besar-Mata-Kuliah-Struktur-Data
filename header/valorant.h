#ifndef VALORANT_H_INCLUDED
#define VALORANT_H_INCLUDED

#ifdef __INTELLISENSE__
#ifndef __STRICT_ANSI__
#define __STRICT_ANSI__ 1
#endif
#endif

#include <iostream>
using namespace std;

// constants buat location type, agent role, account role, & team side
const int NORMAL = 0, SPAWN_ATK = 1, SPAWN_DEF = 2, SITE = 3;
const int DUELIST = 0, CONTROLLER = 1, INITIATOR = 2, SENTINEL = 3;
const int ADMIN = 0, PLAYER = 1;
const int ATTACKER = 0, DEFENDER = 1;

// simulation limits & max leaderboard array size
const int INF = 1000000000;
const int MAX_TEAM = 5;
const int MAX_TURN = 25;
const int SPIKE_TIME = 8;
const int MAX_BOARD = 200;

// ADT node pointer typedefs
typedef struct elmVertex   *adrVertex;   // Graph : location vertex
typedef struct elmEdge     *adrEdge;     // Graph : directed weighted edge
typedef struct elmArea     *adrArea;     // MLL   : parent node (map area)
typedef struct elmLokArea  *adrLokArea;  // MLL   : child node (location di area)
typedef struct elmAgent    *adrAgent;    // DLL   : agent pool node
typedef struct elmAnggota  *adrAnggota;  // DLL   : team member node (player/bot)
typedef struct elmRiwayat  *adrRiwayat;  // DLL   : match history node
typedef struct elmAkun     *adrAkun;     // SLL   : user account node
typedef struct elmBantu    *adrBantu;    // SLL   : helper node (BFS queue, path, step stack)

// Helper SLL buat BFS queue, path reconstruction, & step history
struct elmBantu {
    adrVertex loc;
    int val;
    adrBantu next;
};
struct ListBantu {
    adrBantu first, last;
};

// Directed Weighted Graph buat map Ascent
struct Lokasi {
    string name;
    int type;
};
struct elmEdge {
    adrVertex dest;
    int time; // travel time (seconds)
    adrEdge next;
};
struct elmVertex {
    Lokasi info;
    adrEdge firstEdge;
    adrArea area;      // back-pointer ke parent MLL area
    bool visited;      // traversal flag buat BFS & Dijkstra
    int dist;          // shortest distance accumulator
    adrVertex parent;  // previous vertex buat trace path
    adrVertex next;
};
struct Graph {
    adrVertex first;
};

// Multi Linked List (1-to-N): 1 Area punya banyak Location
struct elmLokArea {
    adrVertex loc;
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

// Doubly Linked List: Agent Pool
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

// Doubly Linked List: Team Roster (player & bot)
struct elmAnggota {
    adrAgent agent;
    int kills, deaths;
    adrVertex pos;
    bool alive, hasSpike;
    int roundKills;
    ListBantu steps; // step stack buat fitur step back
    adrAnggota next, prev;
};
struct ListTim {
    adrAnggota first, last;
    int size;
};

// Doubly Linked List: Match History per player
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

// Singly Linked List: User Accounts (Admin & Player)
struct Akun {
    string username, password;
    int role;
    int played, wins, losses, kills, deaths;
};
struct elmAkun {
    Akun info;
    ListTim team;
    ListRiwayat history;
    int nextId;
    adrAkun next;
};
struct ListAkun {
    adrAkun first;
};

// state tracker selama 1 round simulation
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

// basic string, RNG, & input helpers (game.cpp)
int lenStr(string s);                        // hitung string length
char lowChar(char c);                        // convert char ke lowercase
bool noCap(string a, string b);              // compare 2 string case-insensitive
bool strLess(string a, string b);            // cek urutan alfabet a < b (case-insensitive)
bool onlyAlnum(string s);                    // cek apakah string alphanumeric only
string trimStr(string s);                    // trim leading & trailing whitespace
int randInt(int lo, int hi);                 // generate random int di range [lo, hi]
int getInt(string msg, int lo, int hi);      // baca validated integer input
string getInput(string msg);                 // baca non-empty line input
bool askYesNo(string msg);                   // prompt konfirmasi y/n
string roleName(int r);                      // convert agent role code ke string
string locType(int t);                       // convert location type code ke string

// Helper SLL primitives (linier.cpp)
void createHelp(ListBantu &L);                       // init empty helper list
adrBantu allocHelp(adrVertex v, int val);            // allocate node helper baru
bool emptyHelp(ListBantu L);                         // cek apakah helper list kosong
void insertFirstHelp(ListBantu &L, adrBantu p);      // push ke front (dipakai stack/path)
void insertLastHelp(ListBantu &L, adrBantu p);       // push ke back (dipakai BFS queue)
void deleteFirstHelp(ListBantu &L, adrBantu &p);     // pop node paling depan
void clearHelp(ListBantu &L);                        // clear semua node di helper list
void printPath(ListBantu L);                         // print urutan vertex di path

// Account SLL operations (linier.cpp)
void createAccList(ListAkun &L);                             // init account list
adrAkun allocAcc(string user, string pass, int role);        // allocate account node baru
void insertLastAcc(ListAkun &L, adrAkun p);                  // append account ke tail
void deleteFirstAcc(ListAkun &L, adrAkun &p);                // detach first account
void deleteAfterAcc(ListAkun &L, adrAkun pre, adrAkun &p);   // detach account setelah pre
adrAkun findAcc(ListAkun L, string user);                    // search account by username
int countAdmin(ListAkun L);                                  // hitung total admin account
bool removeAcc(ListAkun &L, adrAkun target, adrAkun cur);    // delete account (cegah self/last admin)
void printAcc(ListAkun L);                                   // print tabel semua account
adrAkun loginAcc(ListAkun L, string user, string pass);      // verify username & password login
bool validNewUser(ListAkun L, string user);                  // cek syarat & keunikan username baru
void showBoard(ListAkun L, adrAkun cur);                     // sort & tampilkan player leaderboard
void clearAcc(ListAkun &L);                                  // clear seluruh account + team & history

// Agent Pool DLL operations (linier.cpp)
void createAgentList(ListAgent &L);                              // init agent pool
adrAgent allocAgent(string name, int role);                      // allocate agent node baru
void insertFirstAgent(ListAgent &L, adrAgent p);                 // insert agent di head
void insertLastAgent(ListAgent &L, adrAgent p);                  // insert agent di tail
void insertAfterAgent(ListAgent &L, adrAgent pre, adrAgent p);   // insert agent setelah pre
void deleteFirstAgent(ListAgent &L, adrAgent &p);                // detach head agent
void deleteLastAgent(ListAgent &L, adrAgent &p);                 // detach tail agent
void deleteAfterAgent(ListAgent &L, adrAgent pre, adrAgent &p);  // detach agent setelah pre
adrAgent findAgent(ListAgent L, string name);                    // search agent by name
adrAgent agentAt(ListAgent L, int pos);                          // get agent di index ke-pos (1-based)
int countAgent(ListAgent L);                                     // hitung jumlah agent di pool
int countUsersOf(ListAkun accs, adrAgent ag);                    // hitung berapa team yang pake agent ini
void dropAgent(ListAgent &pool, ListAkun &accs, adrAgent ag);    // safe delete agent dari semua team & pool
void printAgentFwd(ListAgent L);                                 // print agent pool forward (first -> last)
void printAgentBwd(ListAgent L);                                 // print agent pool backward (last -> first)
void sortAgent(ListAgent &L, bool asc);                          // bubble sort agent pool via node relinking
void clearAgent(ListAgent &L);                                   // clear semua node di agent pool

// Team DLL operations (linier.cpp)
void createTeam(ListTim &T);                                       // init empty team
adrAnggota allocMember(adrAgent ag);                               // allocate team member dari agent pool
void insertFirstMember(ListTim &T, adrAnggota p);                  // insert member di head
void insertLastMember(ListTim &T, adrAnggota p);                   // insert member di tail
void insertAfterMember(ListTim &T, adrAnggota pre, adrAnggota p);  // insert member setelah pre
void deleteFirstMember(ListTim &T, adrAnggota &p);                 // detach head member
void deleteLastMember(ListTim &T, adrAnggota &p);                  // detach tail member
void deleteAfterMember(ListTim &T, adrAnggota pre, adrAnggota &p); // detach member setelah pre
adrAnggota findMember(ListTim T, string name);                     // search member di team by agent name
void swapMember(ListTim &T, adrAnggota p, adrAnggota q);           // swap posisi 2 member via pointer relinking
void sortTeam(ListTim &T, bool byKill, bool asc);                  // insertion sort team by name atau kills
adrAnggota nextAlive(ListTim T, adrAnggota last);                  // get next alive member buat turn rotation
int countAlive(ListTim T);                                         // hitung member yang masih alive
void printTeamFwd(ListTim T);                                      // print roster forward (first -> last)
void printTeamBwd(ListTim T);                                      // print roster backward (last -> first)
void clearTeam(ListTim &T);                                        // clear seluruh member di team

// Match History DLL operations (linier.cpp)
void createHist(ListRiwayat &L);                                     // init history list
adrRiwayat allocHist(Pertandingan m);                                // allocate match history record
void insertLastHist(ListRiwayat &L, adrRiwayat p);                   // append match baru di tail
void deleteFirstHist(ListRiwayat &L, adrRiwayat &p);                 // detach oldest history
void deleteLastHist(ListRiwayat &L, adrRiwayat &p);                  // detach latest history
void deleteAfterHist(ListRiwayat &L, adrRiwayat pre, adrRiwayat &p); // detach history setelah pre
bool removeHistId(ListRiwayat &L, int id);                           // delete history record by match id
void printHist(ListRiwayat L);                                       // print history dari terbaru (via prev)
void clearHist(ListRiwayat &L);                                      // clear seluruh match history

// Area MLL operations (nonlinier.cpp)
void createAreaList(ListArea &areas);                                  // init parent area list
adrArea allocArea(string name);                                        // allocate parent area baru
adrLokArea allocChild(adrVertex v);                                    // allocate child relation ke vertex
void insertLastArea(ListArea &areas, adrArea a);                       // append area ke tail
void deleteFirstArea(ListArea &areas, adrArea &p);                     // detach first area
void deleteLastArea(ListArea &areas, adrArea &p);                      // detach last area
void deleteAfterArea(ListArea &areas, adrArea pre, adrArea &p);        // detach area setelah pre
void insertLastChild(ListLokArea &ch, adrLokArea c);                   // append child location ke area
void deleteFirstChild(ListLokArea &ch, adrLokArea &p);                 // detach first child dari area
void deleteLastChild(ListLokArea &ch, adrLokArea &p);                  // detach last child dari area
void deleteAfterChild(ListLokArea &ch, adrLokArea pre, adrLokArea &p); // detach child setelah pre
adrArea findArea(ListArea areas, string name);                         // search area by name
void addLocToArea(adrArea a, adrVertex v);                             // link vertex ke area + set back-pointer
adrLokArea findChild(ListLokArea ch, adrVertex v);                     // cari child node berdasarkan vertex
bool moveLocArea(adrVertex v, adrArea dst);                            // pindahin location ke area lain
bool removeEmptyArea(ListArea &areas, adrArea a);                      // delete area kalau child-nya kosong
adrArea getLocArea(Graph g, string name);                              // O(1) area lookup via vertex back-pointer
void printAreas(ListArea areas);                                       // print semua area beserta child locations
void clearArea(ListArea &areas);                                       // clear semua parent & child MLL

// Map Graph & pathfinding operations (nonlinier.cpp)
void createGraph(Graph &g);                                            // init empty graph
adrVertex allocVertex(string name, int type);                          // allocate location vertex baru
adrEdge allocEdge(adrVertex dst, int t);                               // allocate directed weighted edge
void insertLastVertex(Graph &g, adrVertex v);                          // append vertex ke graph
void deleteFirstVertex(Graph &g, adrVertex &p);                        // detach first vertex
void deleteAfterVertex(Graph &g, adrVertex pre, adrVertex &p);         // detach vertex setelah pre
void insertLastEdge(adrVertex src, adrEdge e);                         // append outgoing edge dari src
void deleteFirstEdge(adrVertex src, adrEdge &p);                       // detach first outgoing edge
void deleteAfterEdge(adrVertex src, adrEdge pre, adrEdge &p);          // detach outgoing edge setelah pre
adrVertex findVertex(Graph g, string name);                            // search vertex by location name
adrVertex findSpawn(Graph g, int type);                                // cari spawn vertex (ATK / DEF)
adrEdge findEdge(adrVertex src, adrVertex dst);                        // cek direct edge dari src ke dst
bool addPath(Graph &g, string src, string dst, int t, bool both);      // tambah edge (1-way atau 2-way)
bool removePath(Graph &g, string src, string dst, bool both);          // hapus edge (1-way atau 2-way)
void removeLoc(Graph &g, adrVertex v);                                 // hapus vertex + semua edge & child MLL
int inDeg(Graph g, adrVertex v);                                       // hitung incoming edges ke v
int outDeg(adrVertex v);                                               // hitung outgoing edges dari v
void resetMarks(Graph &g);                                             // reset visited, dist, & parent di graph
bool bfsPath(Graph &g, adrVertex src, adrVertex dst, int &steps);      // BFS shortest path by step count
int dijkstra(Graph &g, adrVertex src, adrVertex dst);                  // Dijkstra fastest route by travel time
ListBantu buildPath(adrVertex dst);                                    // reconstruct path lewat parent pointer
bool checkMap(Graph &g, bool show);                                    // validate spawn count & site reachability
void printGraph(Graph g);                                              // print adjacency list map
void clearGraph(Graph &g);                                             // clear seluruh vertex & edge di graph

// seed data, round simulation, & main menu (game.cpp)
void initData(ListAkun &accs, ListAgent &pool, ListArea &areas, Graph &g); // load initial Ascent map, agents, & accounts
void wipeAll(ListAkun &accs, ListAgent &pool, ListArea &areas, Graph &g);  // clear semua data structure sebelum exit
void playRound(adrAkun user, ListAgent pool, ListArea areas, Graph &g);    // start round simulation vs Dijkstra bot
void mainMenu(ListAkun &accs, ListAgent &pool, ListArea &areas, Graph &g); // entry menu buat login & register

#endif
