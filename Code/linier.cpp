#include "../header/valorant.h"

// 1. Helper SLL (BFS queue, path builder, step history)
void createBantu(ListBantu &L) {
    L.first = nullptr;
    L.last = nullptr;
}

adrBantu allocateBantu(adrVertex v, int val) {
    adrBantu p = new elmBantu;
    p->loc = v;
    p->val = val;
    p->next = nullptr;
    return p;
}

bool isEmptyBantu(ListBantu L) {
    return L.first == nullptr;
}

void insertFirstBantu(ListBantu &L, adrBantu p) {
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

void insertLastBantu(ListBantu &L, adrBantu p) {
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

void deleteFirstBantu(ListBantu &L, adrBantu &p) {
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

void clearBantu(ListBantu &L) {
    adrBantu p;
    while (L.first != nullptr) {
        deleteFirstBantu(L, p);
        p = nullptr;
    }
}

void printRuteBantu(ListBantu L) {
    adrBantu p = L.first;
    while (p != nullptr) {
        cout << p->loc->info.name;
        if (p->next != nullptr) {
            cout << " -> ";
        }
        p = p->next;
    }
    cout << endl;
}

// 2. Account SLL
void createListAkun(ListAkun &L) {
    L.first = nullptr;
}

adrAkun allocateAkun(string u, string p, int role) {
    adrAkun a = new elmAkun;
    a->info.username = u;
    a->info.password = p;
    a->info.role = role;
    a->info.played = 0;
    a->info.wins = 0;
    a->info.losses = 0;
    a->info.kills = 0;
    a->info.deaths = 0;
    createListTim(a->team);
    createListRiwayat(a->history);
    a->nextId = 1;
    a->next = nullptr;
    return a;
}

void insertLastAkun(ListAkun &L, adrAkun a) {
    if (a == nullptr) return;
    a->next = nullptr;
    if (L.first == nullptr) {
        L.first = a;
    } else {
        adrAkun q = L.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = a;
    }
}

void deleteFirstAkun(ListAkun &L, adrAkun &p) {
    if (L.first == nullptr) {
        p = nullptr;
    } else {
        p = L.first;
        L.first = p->next;
        p->next = nullptr;
    }
}

void deleteAfterAkun(ListAkun &L, adrAkun prec, adrAkun &p) {
    if (L.first == nullptr || prec == nullptr || prec->next == nullptr) {
        p = nullptr;
    } else {
        p = prec->next;
        prec->next = p->next;
        p->next = nullptr;
    }
}

adrAkun findAkun(ListAkun L, string u) {
    adrAkun q = L.first;
    while (q != nullptr) {
        if (samaTanpaKapital(q->info.username, u)) {
            return q;
        }
        q = q->next;
    }
    return nullptr;
}

int countAdmin(ListAkun L) {
    int cnt = 0;
    adrAkun q = L.first;
    while (q != nullptr) {
        if (q->info.role == ADMIN) {
            cnt = cnt + 1;
        }
        q = q->next;
    }
    return cnt;
}

bool hapusAkun(ListAkun &L, adrAkun target, adrAkun curr) {
    if (target == nullptr) {
        cout << "[!] Akun tidak ditemukan." << endl;
        return false;
    }
    if (target == curr) {
        cout << "[!] Tidak dapat menghapus akun yang sedang login." << endl;
        return false;
    }
    if (target->info.role == ADMIN && countAdmin(L) <= 1) {
        cout << "[!] Tidak dapat menghapus Admin terakhir." << endl;
        return false;
    }

    clearTim(target->team);
    clearRiwayat(target->history);

    adrAkun p = nullptr;
    if (target == L.first) {
        deleteFirstAkun(L, p);
    } else {
        adrAkun prec = L.first;
        while (prec != nullptr && prec->next != target) {
            prec = prec->next;
        }
        if (prec != nullptr) {
            deleteAfterAkun(L, prec, p);
        }
    }
    p = nullptr;
    return true;
}

void printAkun(ListAkun L) {
    if (L.first == nullptr) {
        cout << "(Daftar akun kosong)" << endl;
        return;
    }
    cout << "No | Username        | Role   | Main | Menang | Kalah | K/D" << endl;
    cout << "---+-----------------+--------+------+--------+-------+-----" << endl;
    int idx = 1;
    adrAkun q = L.first;
    while (q != nullptr) {
        cout << idx << "  | " << q->info.username;
        int len = panjangString(q->info.username);
        while (len < 15) {
            cout << " ";
            len = len + 1;
        }
        cout << " | " << (q->info.role == ADMIN ? "Admin " : "Pemain")
             << " | " << q->info.played
             << "    | " << q->info.wins
             << "      | " << q->info.losses
             << "     | " << q->info.kills << "/" << q->info.deaths << endl;
        idx = idx + 1;
        q = q->next;
    }
}

adrAkun autentikasi(ListAkun L, string u, string p) {
    adrAkun q = findAkun(L, u);
    if (q != nullptr && q->info.password == p) {
        return q;
    }
    return nullptr;
}

bool validasiUsernameBaru(ListAkun L, string u) {
    int len = panjangString(u);
    if (len < 3 || len > 15) {
        cout << "[!] Username harus 3-15 karakter." << endl;
        return false;
    }
    if (!hanyaAlfanumerik(u)) {
        cout << "[!] Username hanya boleh huruf dan angka (tanpa spasi/simbol)." << endl;
        return false;
    }
    if (findAkun(L, u) != nullptr) {
        cout << "[!] Username sudah dipakai." << endl;
        return false;
    }
    return true;
}

bool akunLebihUnggul(adrAkun a, adrAkun b) {
    int scoreA = a->info.wins * b->info.played;
    int scoreB = b->info.wins * a->info.played;
    if (scoreA != scoreB) {
        return scoreA > scoreB;
    }
    if (a->info.wins != b->info.wins) {
        return a->info.wins > b->info.wins;
    }
    return lebihKecilAbjad(a->info.username, b->info.username);
}

void tampilLeaderboard(ListAkun L, adrAkun curr) {
    adrAkun board[MAX_BOARD];
    int n = 0;
    adrAkun q = L.first;
    while (q != nullptr && n < MAX_BOARD) {
        if (q->info.role == PLAYER && q->info.played > 0) {
            board[n] = q;
            n = n + 1;
        }
        q = q->next;
    }

    if (n == 0) {
        cout << "(Belum ada pemain yang menyelesaikan pertandingan)" << endl;
        return;
    }

    int i = 0;
    while (i < n - 1) {
        int bestIdx = i;
        int j = i + 1;
        while (j < n) {
            if (akunLebihUnggul(board[j], board[bestIdx])) {
                bestIdx = j;
            }
            j = j + 1;
        }
        if (bestIdx != i) {
            adrAkun tmp = board[i];
            board[i] = board[bestIdx];
            board[bestIdx] = tmp;
        }
        i = i + 1;
    }

    cout << "=== LEADERBOARD PEMAIN ===" << endl;
    cout << "Rank | Username        | Main | Menang | WinRate | Kills/Deaths" << endl;
    cout << "-----+-----------------+------+--------+---------+-------------" << endl;
    i = 0;
    while (i < n) {
        adrAkun a = board[i];
        int winRate = (a->info.wins * 100) / a->info.played;
        cout << "#" << (i + 1) << "   | " << a->info.username;
        int len = panjangString(a->info.username);
        while (len < 15) {
            cout << " ";
            len = len + 1;
        }
        cout << " | " << a->info.played
             << "    | " << a->info.wins
             << "      | " << winRate << "%     | "
             << a->info.kills << "/" << a->info.deaths;
        if (a == curr) {
            cout << "  <-- [ANDA]";
        }
        cout << endl;
        i = i + 1;
    }
}

void clearAkun(ListAkun &L) {
    adrAkun p;
    while (L.first != nullptr) {
        deleteFirstAkun(L, p);
        if (p != nullptr) {
            clearTim(p->team);
            clearRiwayat(p->history);
            p = nullptr;
        }
    }
}

// 3. Agent Pool DLL
void createListAgent(ListAgent &L) {
    L.first = nullptr;
    L.last = nullptr;
}

adrAgent allocateAgent(string name, int role) {
    adrAgent p = new elmAgent;
    p->info.name = name;
    p->info.role = role;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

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

void insertAfterAgent(ListAgent &L, adrAgent prec, adrAgent p) {
    if (prec == nullptr || p == nullptr) return;
    if (prec == L.last) {
        insertLastAgent(L, p);
    } else {
        p->next = prec->next;
        p->prev = prec;
        prec->next->prev = p;
        prec->next = p;
    }
}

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

void deleteAfterAgent(ListAgent &L, adrAgent prec, adrAgent &p) {
    if (prec == nullptr || prec->next == nullptr) {
        p = nullptr;
    } else if (prec->next == L.last) {
        deleteLastAgent(L, p);
    } else {
        p = prec->next;
        prec->next = p->next;
        p->next->prev = prec;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

adrAgent findAgent(ListAgent L, string name) {
    adrAgent p = L.first;
    while (p != nullptr) {
        if (samaTanpaKapital(p->info.name, name)) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

adrAgent findAgentKe(ListAgent L, int pos) {
    int idx = 1;
    adrAgent p = L.first;
    while (p != nullptr) {
        if (idx == pos) {
            return p;
        }
        idx = idx + 1;
        p = p->next;
    }
    return nullptr;
}

int countAgent(ListAgent L) {
    int cnt = 0;
    adrAgent p = L.first;
    while (p != nullptr) {
        cnt = cnt + 1;
        p = p->next;
    }
    return cnt;
}

int hitungPemakaiAgent(ListAkun LA, adrAgent ag) {
    int cnt = 0;
    adrAkun acc = LA.first;
    while (acc != nullptr) {
        adrAnggota m = acc->team.first;
        while (m != nullptr) {
            if (m->agent == ag) {
                cnt = cnt + 1;
                break;
            }
            m = m->next;
        }
        acc = acc->next;
    }
    return cnt;
}

void hapusAgentAman(ListAgent &LP, ListAkun &LA, adrAgent ag) {
    if (ag == nullptr) return;
    // Remove from all player teams first to avoid dangling pointers
    adrAkun acc = LA.first;
    while (acc != nullptr) {
        adrAnggota m = acc->team.first;
        while (m != nullptr) {
            adrAnggota nextNode = m->next;
            if (m->agent == ag) {
                adrAnggota del = nullptr;
                if (m == acc->team.first) {
                    deleteFirstAnggota(acc->team, del);
                } else if (m == acc->team.last) {
                    deleteLastAnggota(acc->team, del);
                } else {
                    deleteAfterAnggota(acc->team, m->prev, del);
                }
                if (del != nullptr) {
                    clearBantu(del->steps);
                    del->agent = nullptr;
                    del = nullptr;
                }
            }
            m = nextNode;
        }
        acc = acc->next;
    }
    adrAgent delAg = nullptr;
    if (ag == LP.first) {
        deleteFirstAgent(LP, delAg);
    } else if (ag == LP.last) {
        deleteLastAgent(LP, delAg);
    } else {
        deleteAfterAgent(LP, ag->prev, delAg);
    }
    delAg = nullptr;
}

void printAgentMaju(ListAgent L) {
    if (L.first == nullptr) {
        cout << "(Agent pool kosong)" << endl;
        return;
    }
    cout << "[Maju: first -> last]" << endl;
    int idx = 1;
    adrAgent p = L.first;
    while (p != nullptr) {
        cout << "  " << idx << ". " << p->info.name
             << " (" << namaRoleAgent(p->info.role) << ")" << endl;
        idx = idx + 1;
        p = p->next;
    }
}

void printAgentMundur(ListAgent L) {
    if (L.last == nullptr) {
        cout << "(Agent pool kosong)" << endl;
        return;
    }
    cout << "[Mundur: last -> first]" << endl;
    int idx = countAgent(L);
    adrAgent p = L.last;
    while (p != nullptr) {
        cout << "  " << idx << ". " << p->info.name
             << " (" << namaRoleAgent(p->info.role) << ")" << endl;
        idx = idx - 1;
        p = p->prev;
    }
}

void tukarAgentBersebelahan(ListAgent &L, adrAgent p) {
    // Re-link adjacent nodes p and p->next without swapping info
    adrAgent q = p->next;
    if (q == nullptr) return;
    adrAgent a = p->prev;
    adrAgent b = q->next;

    if (a != nullptr) {
        a->next = q;
    } else {
        L.first = q;
    }

    if (b != nullptr) {
        b->prev = p;
    } else {
        L.last = p;
    }

    q->prev = a;
    q->next = p;
    p->prev = q;
    p->next = b;
}

void bubbleSortAgent(ListAgent &L, bool asc) {
    if (L.first == nullptr || L.first->next == nullptr) return;
    bool swapped = true;
    while (swapped) {
        swapped = false;
        adrAgent p = L.first;
        while (p != nullptr && p->next != nullptr) {
            bool needSwap = false;
            if (!samaTanpaKapital(p->info.name, p->next->info.name)) {
                if (asc) {
                    needSwap = lebihKecilAbjad(p->next->info.name, p->info.name);
                } else {
                    needSwap = lebihKecilAbjad(p->info.name, p->next->info.name);
                }
            }
            if (needSwap) {
                tukarAgentBersebelahan(L, p);
                swapped = true;
            } else {
                p = p->next;
            }
        }
    }
}

void clearAgent(ListAgent &L) {
    adrAgent p;
    while (L.first != nullptr) {
        deleteFirstAgent(L, p);
        p = nullptr;
    }
}

// 4. Player & Bot Team DLL
void createListTim(ListTim &T) {
    T.first = nullptr;
    T.last = nullptr;
    T.size = 0;
}

adrAnggota allocateAnggota(adrAgent ag) {
    adrAnggota p = new elmAnggota;
    p->agent = ag;
    p->kills = 0;
    p->deaths = 0;
    p->pos = nullptr;
    p->alive = true;
    p->hasSpike = false;
    p->roundKills = 0;
    createBantu(p->steps);
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

void insertFirstAnggota(ListTim &T, adrAnggota p) {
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
    T.size = T.size + 1;
}

void insertLastAnggota(ListTim &T, adrAnggota p) {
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
    T.size = T.size + 1;
}

void insertAfterAnggota(ListTim &T, adrAnggota prec, adrAnggota p) {
    if (prec == nullptr || p == nullptr) return;
    if (prec == T.last) {
        insertLastAnggota(T, p);
    } else {
        p->next = prec->next;
        p->prev = prec;
        prec->next->prev = p;
        prec->next = p;
        T.size = T.size + 1;
    }
}

void deleteFirstAnggota(ListTim &T, adrAnggota &p) {
    if (T.first == nullptr) {
        p = nullptr;
    } else if (T.first == T.last) {
        p = T.first;
        T.first = nullptr;
        T.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
        T.size = T.size - 1;
    } else {
        p = T.first;
        T.first = p->next;
        T.first->prev = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
        T.size = T.size - 1;
    }
}

void deleteLastAnggota(ListTim &T, adrAnggota &p) {
    if (T.first == nullptr) {
        p = nullptr;
    } else if (T.first == T.last) {
        p = T.last;
        T.first = nullptr;
        T.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
        T.size = T.size - 1;
    } else {
        p = T.last;
        T.last = p->prev;
        T.last->next = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
        T.size = T.size - 1;
    }
}

void deleteAfterAnggota(ListTim &T, adrAnggota prec, adrAnggota &p) {
    if (prec == nullptr || prec->next == nullptr) {
        p = nullptr;
    } else if (prec->next == T.last) {
        deleteLastAnggota(T, p);
    } else {
        p = prec->next;
        prec->next = p->next;
        p->next->prev = prec;
        p->next = nullptr;
        p->prev = nullptr;
        T.size = T.size - 1;
    }
}

adrAnggota findAnggota(ListTim T, string agentName) {
    adrAnggota p = T.first;
    while (p != nullptr) {
        if (samaTanpaKapital(p->agent->info.name, agentName)) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void tukarAnggota(ListTim &T, adrAnggota p, adrAnggota q) {
    if (p == nullptr || q == nullptr || p == q) return;

    // Make sure p appears before q in the list
    bool pFirst = false;
    adrAnggota cur = T.first;
    while (cur != nullptr) {
        if (cur == p) {
            pFirst = true;
            break;
        }
        if (cur == q) {
            pFirst = false;
            break;
        }
        cur = cur->next;
    }
    if (!pFirst) {
        adrAnggota tmp = p;
        p = q;
        q = tmp;
    }

    if (p->next == q) {
        // Adjacent nodes
        adrAnggota prevP = p->prev;
        adrAnggota nextQ = q->next;
        if (prevP != nullptr) {
            prevP->next = q;
        } else {
            T.first = q;
        }
        if (nextQ != nullptr) {
            nextQ->prev = p;
        } else {
            T.last = p;
        }
        q->prev = prevP;
        q->next = p;
        p->prev = q;
        p->next = nextQ;
    } else {
        // Non-adjacent nodes
        adrAnggota prevP = p->prev;
        adrAnggota nextP = p->next;
        adrAnggota prevQ = q->prev;
        adrAnggota nextQ = q->next;

        if (prevP != nullptr) {
            prevP->next = q;
        } else {
            T.first = q;
        }
        nextP->prev = q;

        prevQ->next = p;
        if (nextQ != nullptr) {
            nextQ->prev = p;
        } else {
            T.last = p;
        }

        q->prev = prevP;
        q->next = nextP;
        p->prev = prevQ;
        p->next = nextQ;
    }
}

bool anggotaLebihDulu(adrAnggota p, adrAnggota q, bool byKills, bool asc) {
    if (byKills && p->kills != q->kills) {
        return asc ? (p->kills < q->kills) : (p->kills > q->kills);
    }
    if (samaTanpaKapital(p->agent->info.name, q->agent->info.name)) {
        return false;
    }
    if (asc) {
        return lebihKecilAbjad(p->agent->info.name, q->agent->info.name);
    }
    return lebihKecilAbjad(q->agent->info.name, p->agent->info.name);
}

void insertionSortTim(ListTim &T, bool byKills, bool asc) {
    if (T.first == nullptr || T.first->next == nullptr) return;
    ListTim sorted;
    createListTim(sorted);

    while (T.first != nullptr) {
        adrAnggota p = nullptr;
        deleteFirstAnggota(T, p);

        adrAnggota q = sorted.first;
        while (q != nullptr && !anggotaLebihDulu(p, q, byKills, asc)) {
            q = q->next;
        }
        if (q == nullptr) {
            insertLastAnggota(sorted, p);
        } else if (q == sorted.first) {
            insertFirstAnggota(sorted, p);
        } else {
            insertAfterAnggota(sorted, q->prev, p);
        }
    }
    T = sorted;
}

adrAnggota anggotaHidupBerikut(ListTim T, adrAnggota last) {
    if (T.first == nullptr) return nullptr;
    adrAnggota q = (last == nullptr) ? T.first : last->next;
    int i = 0;
    while (i < T.size) {
        if (q == nullptr) {
            q = T.first;
        }
        if (q->alive) {
            return q;
        }
        q = q->next;
        i = i + 1;
    }
    return nullptr;
}

int hitungHidup(ListTim T) {
    int cnt = 0;
    adrAnggota p = T.first;
    while (p != nullptr) {
        if (p->alive) {
            cnt = cnt + 1;
        }
        p = p->next;
    }
    return cnt;
}

void printTimMaju(ListTim T) {
    if (T.first == nullptr) {
        cout << "(Tim masih kosong)" << endl;
        return;
    }
    cout << "[Urutan Giliran Maju: first -> last]" << endl;
    int idx = 1;
    adrAnggota p = T.first;
    while (p != nullptr) {
        cout << "  " << idx << ". " << p->agent->info.name
             << " [" << namaRoleAgent(p->agent->info.role) << "]"
             << " | K/D: " << p->kills << "/" << p->deaths << endl;
        idx = idx + 1;
        p = p->next;
    }
}

void printTimMundur(ListTim T) {
    if (T.last == nullptr) return;
    cout << "[Urutan Mundur: last -> first]" << endl << "  ";
    adrAnggota p = T.last;
    while (p != nullptr) {
        cout << p->agent->info.name;
        if (p->prev != nullptr) {
            cout << " <- ";
        }
        p = p->prev;
    }
    cout << endl;
}

void clearTim(ListTim &T) {
    adrAnggota p;
    while (T.first != nullptr) {
        deleteFirstAnggota(T, p);
        if (p != nullptr) {
            clearBantu(p->steps);
            p->agent = nullptr;
            p->pos = nullptr;
            p = nullptr;
        }
    }
}

// 5. Match History DLL
void createListRiwayat(ListRiwayat &L) {
    L.first = nullptr;
    L.last = nullptr;
}

adrRiwayat allocateRiwayat(Pertandingan info) {
    adrRiwayat p = new elmRiwayat;
    p->info = info;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

void insertLastRiwayat(ListRiwayat &L, adrRiwayat p) {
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

void deleteFirstRiwayat(ListRiwayat &L, adrRiwayat &p) {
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

void deleteLastRiwayat(ListRiwayat &L, adrRiwayat &p) {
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

void deleteAfterRiwayat(ListRiwayat &L, adrRiwayat prec, adrRiwayat &p) {
    if (prec == nullptr || prec->next == nullptr) {
        p = nullptr;
    } else if (prec->next == L.last) {
        deleteLastRiwayat(L, p);
    } else {
        p = prec->next;
        prec->next = p->next;
        p->next->prev = prec;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

bool hapusRiwayatNomor(ListRiwayat &L, int id) {
    adrRiwayat target = L.first;
    while (target != nullptr && target->info.id != id) {
        target = target->next;
    }
    if (target == nullptr) return false;

    adrRiwayat p = nullptr;
    if (target == L.first) {
        deleteFirstRiwayat(L, p);
    } else if (target == L.last) {
        deleteLastRiwayat(L, p);
    } else {
        deleteAfterRiwayat(L, target->prev, p);
    }
    p = nullptr;
    return true;
}

void printRiwayatTerbaru(ListRiwayat L) {
    if (L.last == nullptr) {
        cout << "(Belum ada riwayat pertandingan)" << endl;
        return;
    }
    cout << "=== RIWAYAT PERTANDINGAN (Terbaru -> Terlama via prev) ===" << endl;
    cout << "No  | Sisi     | Hasil  | Alasan Selesai      | Giliran | K/D | MVP" << endl;
    cout << "----+----------+--------+---------------------+---------+-----+----------" << endl;
    adrRiwayat p = L.last;
    while (p != nullptr) {
        cout << "#" << p->info.id << "  | "
             << (p->info.side == ATTACKER ? "Attacker" : "Defender") << " | "
             << (p->info.win ? "MENANG" : "KALAH ") << " | "
             << p->info.reason;
        int len = panjangString(p->info.reason);
        while (len < 19) {
            cout << " ";
            len = len + 1;
        }
        cout << " | " << p->info.turns << "       | "
             << p->info.kills << "/" << p->info.deaths << " | "
             << p->info.mvp << endl;
        p = p->prev;
    }
}

void clearRiwayat(ListRiwayat &L) {
    adrRiwayat p;
    while (L.first != nullptr) {
        deleteFirstRiwayat(L, p);
        p = nullptr;
    }
}
