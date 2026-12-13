#include <iostream>
#include "../header/valorant.h"

// ================= HELPER SLL =================

// init empty helper list
void createHelp(ListBantu &L) {
    L.first = nullptr;
    L.last = nullptr;
}

// allocate node baru buat simpan vertex & step/value
adrBantu allocHelp(adrVertex v, int val) {
    adrBantu p = new elmBantu;
    p->loc = v;
    p->val = val;
    p->next = nullptr;
    return p;
}

// cek apakah helper list kosong
bool emptyHelp(ListBantu L) {
    return L.first == nullptr;
}

// push node ke front (dipakai buat step stack & build path)
void insertFirstHelp(ListBantu &L, adrBantu p) {
    if (p == nullptr) return;
    if (L.first == nullptr) {
        L.first = p;
        L.last = p;
        p->next = nullptr;
    } else {
        p->next = L.first;
        L.first = p;
    }
}

// push node ke back (dipakai buat BFS queue)
void insertLastHelp(ListBantu &L, adrBantu p) {
    if (p == nullptr) return;
    p->next = nullptr;
    if (L.first == nullptr) {
        L.first = p;
        L.last = p;
    } else {
        L.last->next = p;
        L.last = p;
    }
}

// pop & detach node paling depan dari helper list
void deleteFirstHelp(ListBantu &L, adrBantu &p) {
    if (L.first == nullptr) {
        p = nullptr;
    } else if (L.first == L.last) {
        p = L.first;
        L.first = nullptr;
        L.last = nullptr;
        p->next = nullptr;
    } else {
        p = L.first;
        L.first = p->next;
        p->next = nullptr;
    }
}

// clear seluruh node di helper list
void clearHelp(ListBantu &L) {
    adrBantu p;
    while (L.first != nullptr) {
        deleteFirstHelp(L, p);
        p = nullptr;
    }
}

// print urutan location dari awal sampe akhir path
void printPath(ListBantu L) {
    for (adrBantu p = L.first; p != nullptr; p = p->next) {
        cout << p->loc->info.name;
        if (p->next != nullptr) cout << " -> ";
    }cout << endl;
}

// ================= ACCOUNT SLL =================

// init empty account list
void createAccList(ListAkun &L) {
    L.first = nullptr;
}

// allocate account node baru + init team & match history miliknya
adrAkun allocAcc(string user,string pass,int role){
    adrAkun p = new elmAkun;
    p->info.username = user;
    p->info.password = pass;
    p->info.role = role;
    p->info.played = 0;
    p->info.wins = 0;
    p->info.losses = 0;
    p->info.kills = 0;
    p->info.deaths = 0;
    createTeam(p->team);
    createHist(p->history);
    p->nextId = 1;
    p->next = nullptr;
    return p;
}

// append account node ke tail SLL
void insertLastAcc(ListAkun &L,adrAkun p){
    if(p == nullptr) return;
    p->next = nullptr;
    if(L.first == nullptr){
        L.first = p;
    }else{
        adrAkun q = L.first;
        while(q->next != nullptr) q = q->next;
        q->next = p;
    }
}

// detach first account node dari list
void deleteFirstAcc(ListAkun &L, adrAkun &p) {
    if (L.first == nullptr) {
        p = nullptr;
    } else {
        p = L.first;
        L.first = p->next;
        p->next = nullptr;
    }
}

// detach account node tepat setelah pre
void deleteAfterAcc(ListAkun &L, adrAkun pre, adrAkun &p) {
    if (L.first == nullptr || pre == nullptr || pre->next == nullptr) {
        p = nullptr;
    } else {
        p = pre->next;
        pre->next = p->next;
        p->next = nullptr;
    }
}

// search account by username (case-insensitive)
adrAkun findAcc(ListAkun L, string user) {
    for (adrAkun q = L.first; q != nullptr; q = q->next) {
        if (noCap(q->info.username, user)) return q;
    }
    return nullptr;
}

// hitung jumlah account dengan role ADMIN
int countAdmin(ListAkun L) {
    int c = 0;
    for (adrAkun q = L.first; q != nullptr; q = q->next) {
        if (q->info.role == ADMIN) c++;
    }
    return c;
}

// delete account dari list (block self-delete & last admin)
bool removeAcc(ListAkun &L, adrAkun target, adrAkun cur) {
    if (target == nullptr) {
        cout << "[!] Akun tidak ditemukan." << endl;
        return false;
    }
    if (target == cur) {
        cout << "[!] Tidak dapat menghapus akun yang sedang login." << endl;
        return false;
    }
    if (target->info.role == ADMIN && countAdmin(L) <= 1) {
        cout << "[!] Tidak dapat menghapus Admin terakhir." << endl;
        return false;
    }

    clearTeam(target->team);
    clearHist(target->history);

    adrAkun p = nullptr;
    if (target == L.first) {
        deleteFirstAcc(L, p);
    } else {
        adrAkun pre = L.first;
        while (pre != nullptr && pre->next != target) pre = pre->next;
        if (pre != nullptr) deleteAfterAcc(L, pre, p);
    }
    p = nullptr;
    return true;
}

// print tabel seluruh account beserta stats-nya
void printAcc(ListAkun L) {
    if (L.first == nullptr) {
        cout << "(Daftar akun kosong)" << endl;
        return;
    }
    cout << "No | Username        | Role   | Main | Menang | Kalah | K/D" << endl;
    cout << "---+-----------------+--------+------+--------+-------+-----" << endl;
    int no = 1;
    for (adrAkun q = L.first; q != nullptr; q = q->next, no++) {
        cout << no << "  | " << q->info.username;
        for (int pad = lenStr(q->info.username); pad < 15; pad++) cout << " ";
        cout << " | " << (q->info.role == ADMIN ? "Admin " : "Pemain")
             << " | " << q->info.played
             << "    | " << q->info.wins
             << "      | " << q->info.losses
             << "     | " << q->info.kills << "/" << q->info.deaths << endl;
    }
}

// cek kecocokan username & exact password buat login
adrAkun loginAcc(ListAkun L, string user, string pass) {
    adrAkun q = findAcc(L, user);
    if (q != nullptr && q->info.password == pass) return q;
    return nullptr;
}

// validasi length, alphanumeric, & uniqueness buat username baru
    bool validNewUser(ListAkun L,string user){
    int n = lenStr(user);
    if(n < 3 || n > 15){
        cout << "[!] Username harus 3-15 karakter." << endl;
        return false;
    }
    if(!onlyAlnum(user)){
        cout << "[!] Username hanya boleh huruf dan angka (tanpa spasi/simnol)." << endl;
        return false;
    }
    if(findAcc(L,user) != nullptr){
        cout << "[!] Username sudah dipakai." << endl;
        return false;
    }
    return true;
}

// comparator ranking player: winrate (cross-multiply) -> total wins -> username
bool betterRank(adrAkun a, adrAkun b) {
    int sa = a->info.wins * b->info.played;
    int sb = b->info.wins * a->info.played;
    if (sa != sb) return sa > sb;
    if (a->info.wins != b->info.wins) return a->info.wins > b->info.wins;
    return strLess(a->info.username, b->info.username);
}

// sort active players pake selection sort lalu tampilkan leaderboard
void showBoard(ListAkun L, adrAkun cur) {
    adrAkun board[MAX_BOARD];
    int n = 0;
    for (adrAkun q = L.first; q != nullptr && n < MAX_BOARD; q = q->next) {
        if (q->info.role == PLAYER && q->info.played > 0) {
            board[n++] = q;
        }
    }
    if (n == 0) {
        cout << "(Belum ada pemain yang menyelesaikan pertandingan)" << endl;
        return;
    }
    //selection sort method
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            if (betterRank(board[j], board[best])) best = j;
        }
        if (best != i) {
            adrAkun tmp = board[i];
            board[i] = board[best];
            board[best] = tmp;
        }
    }

    cout << "=== LEADERBOARD PEMAIN ===" << endl;
    cout << "Rank | Username        | Main | Menang | WinRate | Kills/Deaths" << endl;
    cout << "-----+-----------------+------+--------+---------+-------------" << endl;
    for (int i = 0; i < n; i++) {
        adrAkun a = board[i];
        int wr = (a->info.wins * 100) / a->info.played;
        cout << "#" << (i + 1) << "   | " << a->info.username;
        for (int pad = lenStr(a->info.username); pad < 15; pad++) cout << " ";
        cout << " | " << a->info.played
             << "    | " << a->info.wins
             << "      | " << wr << "%     | "
             << a->info.kills << "/" << a->info.deaths;
        if (a == cur) cout << "  <-- [ANDA]";
        cout << endl;
    }
}

// clear seluruh account beserta nested team & history-nya
void clearAcc(ListAkun &L) {
    adrAkun p;
    while (L.first != nullptr) {
        deleteFirstAcc(L, p);
        if (p != nullptr) {
            clearTeam(p->team);
            clearHist(p->history);
            p = nullptr;
        }
    }
}

// ================= AGENT POOL DLL =================

// init empty agent pool
void createAgentList(ListAgent &L) {
    L.first = nullptr;
    L.last = nullptr;
}

// allocate agent node baru dengan name & role
adrAgent allocAgent(string name, int role) {
    adrAgent p = new elmAgent;
    p->info.name = name;
    p->info.role = role;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

// insert agent di bagian head DLL
void insertFirstAgent(ListAgent &L, adrAgent p) {
    if (p == nullptr) return;
    if (L.first == nullptr) {
        L.first = p;
        L.last = p;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p->next = L.first;
        p->prev = nullptr;
        L.first->prev = p;
        L.first = p;
    }
}

// insert agent di bagian tail DLL
void insertLastAgent(ListAgent &L, adrAgent p) {
    if (p == nullptr) return;
    if (L.first == nullptr) {
        L.first = p;
        L.last = p;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p->prev = L.last;
        p->next = nullptr;
        L.last->next = p;
        L.last = p;
    }
}

// insert agent tepat setelah node pre
void insertAfterAgent(ListAgent &L, adrAgent pre, adrAgent p) {
    if (pre == nullptr || p == nullptr) return;
    if (pre == L.last) {
        insertLastAgent(L, p);
    } else {
        p->next = pre->next;
        p->prev = pre;
        pre->next->prev = p;
        pre->next = p;
    }
}

// detach head node dari agent pool
void deleteFirstAgent(ListAgent &L, adrAgent &p) {
    if (L.first == nullptr) {
        p = nullptr;
    } else if (L.first == L.last) {
        p = L.first;
        L.first = nullptr;
        L.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p = L.first;
        L.first = p->next;
        L.first->prev = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

// detach tail node dari agent pool
void deleteLastAgent(ListAgent &L, adrAgent &p) {
    if (L.first == nullptr) {
        p = nullptr;
    } else if (L.first == L.last) {
        p = L.last;
        L.first = nullptr;
        L.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p = L.last;
        L.last = p->prev;
        L.last->next = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

// detach agent node tepat setelah pre
void deleteAfterAgent(ListAgent &L, adrAgent pre, adrAgent &p) {
    if (pre == nullptr || pre->next == nullptr) {
        p = nullptr;
    } else if (pre->next == L.last) {
        deleteLastAgent(L, p);
    } else {
        p = pre->next;
        pre->next = p->next;
        p->next->prev = pre;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

// search agent di pool by name (case-insensitive)
adrAgent findAgent(ListAgent L, string name) {
    for (adrAgent q = L.first; q != nullptr; q = q->next) {
        if (noCap(q->info.name, name)) return q;
    }
    return nullptr;
}

// ambil agent pada urutan ke-pos (1-based, dipakai buat random bot pick)
adrAgent agentAt(ListAgent L, int pos) {
    int idx = 1;
    for (adrAgent p = L.first; p != nullptr; p = p->next, idx++) {
        if (idx == pos) return p;
    }
    return nullptr;
}

// hitung total agent di dalam pool
int countAgent(ListAgent L) {
    int c = 0;
    for (adrAgent p = L.first; p != nullptr; p = p->next) c++;
    return c;
}

// hitung berapa account team yang lagi pakai agent ag
int countUsersOf(ListAkun accs,adrAgent ag){
    int c = 0;
    for(adrAkun a = accs.first;a != nullptr;a = a->next){
        for(adrAnggota m = a->team.first;m != nullptr;m = m->next){
            if(m->agent == ag){
                c++;
                break;
            }
        }
    }
    return c;
}
// remove agent dari semua player team dulu biar gak dangling, baru hapus dari pool
//accs = accounts
void dropAgent(ListAgent &pool, ListAkun &accs, adrAgent ag) {
    if (ag == nullptr) return;
    for (adrAkun a = accs.first; a != nullptr; a = a->next) {
        adrAnggota m = a->team.first;
        while (m != nullptr) {
            adrAnggota nxt = m->next;
            if (m->agent == ag) {
                adrAnggota out = nullptr;
                if (m == a->team.first) {
                    deleteFirstMember(a->team, out);
                } else if (m == a->team.last) {
                    deleteLastMember(a->team, out);
                } else {
                    deleteAfterMember(a->team, m->prev, out);
                }
                if (out != nullptr) {
                    clearHelp(out->steps);
                    out->agent = nullptr;
                    out = nullptr;
                }
            }
            m = nxt;
        }
    }

    adrAgent rem = nullptr;
    if (ag == pool.first) {
        deleteFirstAgent(pool, rem);
    } else if (ag == pool.last) {
        deleteLastAgent(pool, rem);
    } else {
        deleteAfterAgent(pool, ag->prev, rem);
    }
    rem = nullptr;
}

// print agent pool forward (first -> last)
void printAgentFwd(ListAgent L){
    if(L.first == nullptr){
        cout << "(Agent pool kosong)" << endl;
        return;
    }
    cout << "[Maju : first -> last]" << endl;
    int no = 1;
    for(adrAgent p = L.first;p != nullptr;p = p->next,++no){
        cout << " " << no << ". " << p->info.name
             << " (" << roleName(p->info.role) << ") " << endl;
    }
}

// print agent pool backward (last -> first via prev)
void printAgentBwd(ListAgent L) {
    if (L.last == nullptr) {
        cout << "(Agent pool kosong)" << endl;
        return;
    }
    cout << "[Mundur: last -> first]" << endl;
    int no = countAgent(L);
    for (adrAgent p = L.last; p != nullptr; p = p->prev, no--) {
        cout << "  " << no << ". " << p->info.name
             << " (" << roleName(p->info.role) << ")" << endl;
    }
}

// relink adjacent node p dan p->next tanpa swap field info
void swapAdjAgent(ListAgent &L, adrAgent p) {
    adrAgent q = p->next;
    if (q == nullptr) return;
    adrAgent l = p->prev;
    adrAgent r = q->next;

    if (l != nullptr) l->next = q;
    else L.first = q;

    if (r != nullptr) r->prev = p;
    else L.last = p;

    q->prev = l;
    q->next = p;
    p->prev = q;
    p->next = r;
}

// bubble sort agent pool by name (ascending / descending)
void sortAgent(ListAgent &L, bool asc) {
    if (L.first == nullptr || L.first->next == nullptr) return;
    bool moved = true;
    while (moved) {
        moved = false;
        adrAgent p = L.first;
        while (p != nullptr && p->next != nullptr) {
            bool flip = false;
            if (!noCap(p->info.name, p->next->info.name)) {
                flip = asc ? strLess(p->next->info.name, p->info.name)
                           : strLess(p->info.name, p->next->info.name);
            }
            if (flip) {
                swapAdjAgent(L, p);
                moved = true;
            } else {
                p = p->next;
            }
        }
    }
}

// clear seluruh node di agent pool
void clearAgent(ListAgent &L) {
    adrAgent p;
    while (L.first != nullptr) {
        deleteFirstAgent(L, p);
        p = nullptr;
    }
}

// ================= TEAM DLL =================

// init empty team list
void createTeam(ListTim &T) {
    T.first = nullptr;
    T.last = nullptr;
    T.size = 0;
}

// allocate team member baru yang point ke node di agent pool
adrAnggota allocMember(adrAgent ag) {
    adrAnggota p = new elmAnggota;
    p->agent = ag;
    p->kills = 0;
    p->deaths = 0;
    p->pos = nullptr;
    p->alive = true;
    p->hasSpike = false;
    p->roundKills = 0;
    createHelp(p->steps);
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

// insert member di head team
void insertFirstMember(ListTim &T, adrAnggota p) {
    if (p == nullptr) return;
    if (T.first == nullptr) {
        T.first = p;
        T.last = p;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p->next = T.first;
        p->prev = nullptr;
        T.first->prev = p;
        T.first = p;
    }
    T.size++;
}

// insert member di tail team
void insertLastMember(ListTim &T, adrAnggota p) {
    if (p == nullptr) return;
    if (T.first == nullptr) {
        T.first = p;
        T.last = p;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p->prev = T.last;
        p->next = nullptr;
        T.last->next = p;
        T.last = p;
    }
    T.size++;
}

// insert member tepat setelah pre
void insertAfterMember(ListTim &T, adrAnggota pre, adrAnggota p) {
    if (pre == nullptr || p == nullptr) return;
    if (pre == T.last) {
        insertLastMember(T, p);
    } else {
        p->next = pre->next;
        p->prev = pre;
        pre->next->prev = p;
        pre->next = p;
        T.size++;
    }
}

// detach head member dari team
void deleteFirstMember(ListTim &T, adrAnggota &p) {
    if (T.first == nullptr) {
        p = nullptr;
    } else if (T.first == T.last) {
        p = T.first;
        T.first = nullptr;
        T.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
        T.size--;
    } else {
        p = T.first;
        T.first = p->next;
        T.first->prev = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
        T.size--;
    }
}

// detach tail member dari team
void deleteLastMember(ListTim &T, adrAnggota &p) {
    if (T.first == nullptr) {
        p = nullptr;
    } else if (T.first == T.last) {
        p = T.last;
        T.first = nullptr;
        T.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
        T.size--;
    } else {
        p = T.last;
        T.last = p->prev;
        T.last->next = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
        T.size--;
    }
}

// detach member tepat setelah pre
void deleteAfterMember(ListTim &T, adrAnggota pre, adrAnggota &p) {
    if (pre == nullptr || pre->next == nullptr) {
        p = nullptr;
    } else if (pre->next == T.last) {
        deleteLastMember(T, p);
    } else {
        p = pre->next;
        pre->next = p->next;
        p->next->prev = pre;
        p->next = nullptr;
        p->prev = nullptr;
        T.size--;
    }
}

// search member di dalam team by agent name
adrAnggota findMember(ListTim T, string name) {
    for (adrAnggota p = T.first; p != nullptr; p = p->next) {
        if (noCap(p->agent->info.name, name)) return p;
    }
    return nullptr;
}

// swap posisi 2 member (adjacent maupun non-adjacent) via pointer relinking
void swapMember(ListTim &T, adrAnggota p, adrAnggota q) {
    if (p == nullptr || q == nullptr || p == q) return;

    bool pLead = false;
    for (adrAnggota cur = T.first; cur != nullptr; cur = cur->next) {
        if (cur == p) { pLead = true; break; }
        if (cur == q) { pLead = false; break; }
    }
    if (!pLead) {
        adrAnggota tmp = p;
        p = q;
        q = tmp;
    }

    if (p->next == q) {
        adrAnggota lp = p->prev;
        adrAnggota rq = q->next;
        if (lp != nullptr) lp->next = q;
        else T.first = q;
        if (rq != nullptr) rq->prev = p;
        else T.last = p;
        q->prev = lp;
        q->next = p;
        p->prev = q;
        p->next = rq;
    } else {
        adrAnggota lp = p->prev;
        adrAnggota rp = p->next;
        adrAnggota lq = q->prev;
        adrAnggota rq = q->next;

        if (lp != nullptr) lp->next = q;
        else T.first = q;
        rp->prev = q;

        lq->next = p;
        if (rq != nullptr) rq->prev = p;
        else T.last = p;

        q->prev = lp;
        q->next = rp;
        p->prev = lq;
        p->next = rq;
    }
}

// comparator urutan member buat insertion sort (by kills atau agent name)
bool memberBefore(adrAnggota p, adrAnggota q, bool byKill, bool asc) {
    if (byKill && p->kills != q->kills) {
        return asc ? (p->kills < q->kills) : (p->kills > q->kills);
    }
    if (noCap(p->agent->info.name, q->agent->info.name)) return false;
    return asc ? strLess(p->agent->info.name, q->agent->info.name)
               : strLess(q->agent->info.name, p->agent->info.name);
}

// insertion sort anggota team lewat pemindahan pointer node
void sortTeam(ListTim &T, bool byKill, bool asc) {
    if (T.first == nullptr || T.first->next == nullptr) return;
    ListTim res;
    createTeam(res);

    while (T.first != nullptr) {
        adrAnggota p = nullptr;
        deleteFirstMember(T, p);

        adrAnggota q = res.first;
        while (q != nullptr && !memberBefore(p, q, byKill, asc)) q = q->next;

        if (q == nullptr) insertLastMember(res, p);
        else if (q == res.first) insertFirstMember(res, p);
        else insertAfterMember(res, q->prev, p);
    }
    T = res;
}

// circular turn picker: cari next alive member setelah last
adrAnggota nextAlive(ListTim T, adrAnggota last) {
    if (T.first == nullptr) return nullptr;
    adrAnggota q = (last == nullptr) ? T.first : last->next;
    for (int i = 0; i < T.size; i++) {
        if (q == nullptr) q = T.first;
        if (q->alive) return q;
        q = q->next;
    }
    return nullptr;
}

// hitung sisa member yang masih alive di round berjalan
int countAlive(ListTim T) {
    int c = 0;
    for (adrAnggota p = T.first; p != nullptr; p = p->next) {
        if (p->alive) c++;
    }
    return c;
}

// print team roster forward beserta cumulative K/D
void printTeamFwd(ListTim T) {
    if (T.first == nullptr) {
        cout << "(Tim masih kosong)" << endl;
        return;
    }
    cout << "[Urutan Giliran Maju: first -> last]" << endl;
    int no = 1;
    for (adrAnggota p = T.first; p != nullptr; p = p->next, no++) {
        cout << "  " << no << ". " << p->agent->info.name
             << " [" << roleName(p->agent->info.role) << "]"
             << " | K/D: " << p->kills << "/" << p->deaths << endl;
    }
}

// print team roster backward (last -> first via prev)
void printTeamBwd(ListTim T) {
    if (T.last == nullptr) return;
    cout << "[Urutan Mundur: last -> first]" << endl << "  ";
    for (adrAnggota p = T.last; p != nullptr; p = p->prev) {
        cout << p->agent->info.name;
        if (p->prev != nullptr) cout << " <- ";
    }
    cout << endl;
}

// clear seluruh member team beserta step stack-nya
void clearTeam(ListTim &T) {
    adrAnggota p;
    while (T.first != nullptr) {
        deleteFirstMember(T, p);
        if (p != nullptr) {
            clearHelp(p->steps);
            p->agent = nullptr;
            p->pos = nullptr;
            p = nullptr;
        }
    }
}

// ================= MATCH HISTORY DLL =================

// init empty match history list
void createHist(ListRiwayat &L) {
    L.first = nullptr;
    L.last = nullptr;
}

// allocate match history node baru
adrRiwayat allocHist(Pertandingan m) {
    adrRiwayat p = new elmRiwayat;
    p->info = m;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

// append match history baru di tail DLL
void insertLastHist(ListRiwayat &L, adrRiwayat p) {
    if (p == nullptr) return;
    if (L.first == nullptr) {
        L.first = p;
        L.last = p;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p->prev = L.last;
        p->next = nullptr;
        L.last->next = p;
        L.last = p;
    }
}

// detach oldest history node (head)
void deleteFirstHist(ListRiwayat &L, adrRiwayat &p) {
    if (L.first == nullptr) {
        p = nullptr;
    } else if (L.first == L.last) {
        p = L.first;
        L.first = nullptr;
        L.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p = L.first;
        L.first = p->next;
        L.first->prev = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

// detach latest history node (tail)
void deleteLastHist(ListRiwayat &L, adrRiwayat &p) {
    if (L.first == nullptr) {
        p = nullptr;
    } else if (L.first == L.last) {
        p = L.last;
        L.first = nullptr;
        L.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p = L.last;
        L.last = p->prev;
        L.last->next = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

// detach history node tepat setelah pre
void deleteAfterHist(ListRiwayat &L, adrRiwayat pre, adrRiwayat &p) {
    if (pre == nullptr || pre->next == nullptr) {
        p = nullptr;
    } else if (pre->next == L.last) {
        deleteLastHist(L, p);
    } else {
        p = pre->next;
        pre->next = p->next;
        p->next->prev = pre;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

// search & delete 1 history record berdasarkan match id
bool removeHistId(ListRiwayat &L, int id) {
    adrRiwayat hit = L.first;
    while (hit != nullptr && hit->info.id != id) hit = hit->next;
    if (hit == nullptr) return false;

    adrRiwayat p = nullptr;
    if (hit == L.first) deleteFirstHist(L, p);
    else if (hit == L.last) deleteLastHist(L, p);
    else deleteAfterHist(L, hit->prev, p);
    p = nullptr;
    return true;
}

// print match history dari terbaru ke terlama lewat traversal prev
void printHist(ListRiwayat L) {
    if (L.last == nullptr) {
        cout << "(Belum ada riwayat pertandingan)" << endl;
        return;
    }
    cout << "=== RIWAYAT PERTANDINGAN (Terbaru -> Terlama via prev) ===" << endl;
    cout << "No  | Sisi     | Hasil  | Alasan Selesai      | Giliran | K/D | MVP" << endl;
    cout << "----+----------+--------+---------------------+---------+-----+----------" << endl;
    for (adrRiwayat p = L.last; p != nullptr; p = p->prev) {
        cout << "#" << p->info.id << "  | "
             << (p->info.side == ATTACKER ? "Attacker" : "Defender") << " | "
             << (p->info.win ? "MENANG" : "KALAH ") << " | "
             << p->info.reason;
        for (int pad = lenStr(p->info.reason); pad < 19; pad++) cout << " ";
        cout << " | " << p->info.turns << "       | "
             << p->info.kills << "/" << p->info.deaths << " | "
             << p->info.mvp << endl;
    }
}

// clear seluruh match history milik player
void clearHist(ListRiwayat &L) {
    adrRiwayat p;
    while (L.first != nullptr) {
        deleteFirstHist(L, p);
        p = nullptr;
    }
}
