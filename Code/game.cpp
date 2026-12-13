#include <iostream>
#include "../header/valorant.h"

// ================= BASIC STRING, RNG, & INPUT HELPERS =================

static unsigned int seed = 202611;

// generate random int di range [lo, hi] buat duel roll & bot pick
int randInt(int lo, int hi) {
    seed = seed * 1103515245u + 12345u;
    int span = hi - lo + 1;
    if (span <= 1) return lo;
    return lo + (int)((seed >> 1) % (unsigned int)span);
}

// hitung string length secara manual
int lenStr(string s) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

// convert uppercase char ke lowercasev
char lowChar(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A' + 'a';
    return c;
}

// compare 2 string secara case-insensitive
bool noCap(string a, string b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (lowChar(a[i]) != lowChar(b[i])) return false;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

// cek urutan alfabet a < b (case-insensitive)
bool strLess(string a, string b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        char ca = lowChar(a[i]);
        char cb = lowChar(b[i]);
        if (ca != cb) return ca < cb;
        i++;
    }
    return a[i] == '\0' && b[i] != '\0';
}

// cek apakah string alphanumeric only (tanpa space/symbol)
bool onlyAlnum(string s) {
    if (s[0] == '\0') return false;
    for (int i = 0; s[i] != '\0'; i++) {
        char c = s[i];
        bool alpha = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        bool digit = (c >= '0' && c <= '9');
        if (!alpha && !digit) return false;
    }
    return true;
}

// trim leading & trailing whitespace dari input string
string trimStr(string s) {
    int n = lenStr(s);
    int l = 0;
    while (l < n && (s[l] == ' ' || s[l] == '\t' || s[l] == '\r')) l++;
    if (l >= n) return "";
    int r = n - 1;
    while (r > l && (s[r] == ' ' || s[r] == '\t' || s[r] == '\r')) r--;
    string out = "";
    for (int i = l; i <= r; i++) out += s[i];
    return out;
}

// baca validated integer input di range [lo, hi]
int getInt(string msg, int lo, int hi) {
    while (true) {
        cout << msg;
        string raw;
        if (!getline(cin, raw)) return lo;
        raw = trimStr(raw);
        int n = lenStr(raw);
        if (n == 0) {
            cout << "[!] Input tidak boleh kosong." << endl;
            continue;
        }

        bool neg = false;
        int i = 0;
        if (raw[0] == '-') {
            neg = true;
            i = 1;
        }
        if (i >= n) {
            cout << "[!] Masukkan angka yang valid." << endl;
            continue;
        }

        bool ok = true;
        int val = 0;
        for (; i < n; i++) {
            if (raw[i] < '0' || raw[i] > '9') {
                ok = false;
                break;
            }
            val = val * 10 + (raw[i] - '0');
        }
        if (neg) val = -val;

        if (!ok || val < lo || val > hi) {
            cout << "[!] Pilihan harus berupa angka dari " << lo << " sampai " << hi << "." << endl;
            continue;
        }
        seed += (unsigned int)(val + n);
        return val;
    }
}

// baca single line non-empty string dari console
string getInput(string msg) {
    while (true) {
        cout << msg;
        string raw;
        if (!getline(cin, raw)) return "";
        raw = trimStr(raw);
        if (lenStr(raw) > 0) {
            seed += (unsigned char)raw[0];
            return raw;
        }
        cout << "[!] Input tidak boleh kosong." << endl;
    }
}

// prompt konfirmasi yes/no (y/n) ke user
bool askYesNo(string msg) {
    while (true) {
        string ans = getInput(msg + " (y/n): ");
        if (ans == "") return false;
        if (noCap(ans, "y") || noCap(ans, "ya")) return true;
        if (noCap(ans, "n") || noCap(ans, "tidak")) return false;
        cout << "[!] Ketik 'y' atau 'n'." << endl;
    }
}

// convert agent role code ke display string
string roleName(int r) {
    if (r == DUELIST) return "Duelist";
    if (r == CONTROLLER) return "Controller";
    if (r == INITIATOR) return "Initiator";
    return "Sentinel";
}

// convert location type code ke display string
string locType(int t) {
    if (t == SPAWN_ATK) return "Spawn Attacker";
    if (t == SPAWN_DEF) return "Spawn Defender";
    if (t == SITE) return "Site";
    return "Umum";
}

// ================= SEED DATA & CLEANUP =================

// helper buat insert seed vertex ke graph sekaligus bind ke MLL area
void addSeedLoc(Graph &g, adrArea a, string name, int type) {
    adrVertex v = allocVertex(name, type);
    insertLastVertex(g, v);
    addLocToArea(a, v);
}

// load initial data: 12 agents, 5 areas, 13 Ascent locations, 32 edges, & default accounts
void initData(ListAkun &accs, ListAgent &pool, ListArea &areas, Graph &g) {
    createAccList(accs);
    createAgentList(pool);
    createAreaList(areas);
    createGraph(g);

    insertLastAgent(pool, allocAgent("Jett", DUELIST));
    insertLastAgent(pool, allocAgent("Reyna", DUELIST));
    insertLastAgent(pool, allocAgent("Phoenix", DUELIST));
    insertLastAgent(pool, allocAgent("Omen", CONTROLLER));
    insertLastAgent(pool, allocAgent("Brimstone", CONTROLLER));
    insertLastAgent(pool, allocAgent("Viper", CONTROLLER));
    insertLastAgent(pool, allocAgent("Sova", INITIATOR));
    insertLastAgent(pool, allocAgent("Skye", INITIATOR));
    insertLastAgent(pool, allocAgent("Breach", INITIATOR));
    insertLastAgent(pool, allocAgent("Sage", SENTINEL));
    insertLastAgent(pool, allocAgent("Cypher", SENTINEL));
    insertLastAgent(pool, allocAgent("Killjoy", SENTINEL));

    adrArea zAtk = allocArea("Attacker Side"); insertLastArea(areas, zAtk);
    adrArea zMid = allocArea("Mid");           insertLastArea(areas, zMid);
    adrArea zA   = allocArea("Site A");        insertLastArea(areas, zA);
    adrArea zB   = allocArea("Site B");        insertLastArea(areas, zB);
    adrArea zDef = allocArea("Defender Side"); insertLastArea(areas, zDef);

    addSeedLoc(g, zAtk, "Attacker Spawn", SPAWN_ATK);
    addSeedLoc(g, zAtk, "A Lobby",        NORMAL);
    addSeedLoc(g, zAtk, "B Lobby",        NORMAL);

    addSeedLoc(g, zMid, "Mid Bottom",     NORMAL);
    addSeedLoc(g, zMid, "Mid Catwalk",    NORMAL);
    addSeedLoc(g, zMid, "Mid Courtyard",  NORMAL);
    addSeedLoc(g, zMid, "Market",         NORMAL);

    addSeedLoc(g, zA,   "A Main",         NORMAL);
    addSeedLoc(g, zA,   "A Site",         SITE);
    addSeedLoc(g, zA,   "A Heaven",       NORMAL);

    addSeedLoc(g, zB,   "B Main",         NORMAL);
    addSeedLoc(g, zB,   "B Site",         SITE);

    addSeedLoc(g, zDef, "Defender Spawn", SPAWN_DEF);

    addPath(g, "Attacker Spawn", "A Lobby",        6, true);
    addPath(g, "Attacker Spawn", "Mid Bottom",     7, true);
    addPath(g, "Attacker Spawn", "B Lobby",        6, true);
    addPath(g, "A Lobby",        "A Main",         5, true);
    addPath(g, "A Main",         "A Site",         4, true);
    addPath(g, "A Site",         "A Heaven",       4, false); // climb up
    addPath(g, "A Heaven",       "A Site",         1, false); // drop down (one-way cepat)
    addPath(g, "A Heaven",       "Defender Spawn", 5, true);
    addPath(g, "Mid Bottom",     "Mid Courtyard",  5, true);
    addPath(g, "Mid Bottom",     "Mid Catwalk",    4, true);
    addPath(g, "Mid Catwalk",    "A Main",         4, true);
    addPath(g, "Mid Courtyard",  "Market",         4, true);
    addPath(g, "Market",         "B Site",         3, true);
    addPath(g, "Market",         "Defender Spawn", 5, true);
    addPath(g, "B Lobby",        "B Main",         5, true);
    addPath(g, "B Main",         "B Site",         4, true);
    addPath(g, "B Site",         "Defender Spawn", 7, true);

    insertLastAcc(accs, allocAcc("admin", "admin123", ADMIN));
    adrAkun p1 = allocAcc("pemain1", "pemain123", PLAYER);
    insertLastMember(p1->team, allocMember(findAgent(pool, "Jett")));
    insertLastMember(p1->team, allocMember(findAgent(pool, "Omen")));
    insertLastMember(p1->team, allocMember(findAgent(pool, "Sage")));
    insertLastAcc(accs, p1);
    insertLastAcc(accs, allocAcc("pemain2", "pemain123", PLAYER));
}

// clear semua data structure sebelum aplikasi close
void wipeAll(ListAkun &accs, ListAgent &pool, ListArea &areas, Graph &g) {
    clearAcc(accs);
    clearAgent(pool);
    clearArea(areas);
    clearGraph(g);
}

// ================= ROUND SIMULATION =================

// set posisi semua member ke spawn vertex & reset round state
void prepTeam(ListTim &T, adrVertex sp) {
    for (adrAnggota p = T.first; p != nullptr; p = p->next) {
        p->pos = sp;
        p->alive = true;
        p->hasSpike = false;
        p->roundKills = 0;
        clearHelp(p->steps);
    }
}

// generate temporary DLL bot team berisi n random agents dari pool
void makeBotTeam(ListTim &bots, ListAgent pool, int n) {
    createTeam(bots);
    int total = countAgent(pool);
    if (total == 0) return;
    for (int i = 0; i < n; i++) {
        adrAgent ag = agentAt(pool, randInt(1, total));
        insertLastMember(bots, allocMember(ag));
    }
}

// cari Site dengan travel time terdekat dari posisi pos pake Dijkstra
adrVertex nearestSite(Graph &g, adrVertex pos) {
    dijkstra(g, pos, nullptr);
    adrVertex best = nullptr;
    for (adrVertex v = g.first; v != nullptr; v = v->next) {
        if (v->info.type == SITE && v->dist < INF) {
            if (best == nullptr || v->dist < best->dist) best = v;
        }
    }
    return best;
}

// ambil next vertex pertama di shortest path Dijkstra dari src menuju dst
adrVertex stepToward(Graph &g, adrVertex src, adrVertex dst) {
    if (src == nullptr || dst == nullptr || src == dst) return nullptr;
    if (dijkstra(g, src, dst) >= INF) return nullptr;
    ListBantu path = buildPath(dst);
    adrVertex step = nullptr;
    if (path.first != nullptr && path.first->next != nullptr) {
        step = path.first->next->loc;
    }
    clearHelp(path);
    return step;
}

// resolve auto duel (dengan role modifier) kalau ketemu alive enemy di node yang sama
void runDuel(Ronde &rd, adrAnggota act, bool atk) {
    ListTim *foes = atk ? rd.def : rd.atk;
    adrAnggota foe = nullptr;
    for (adrAnggota m = foes->first; m != nullptr; m = m->next) {
        if (m->alive && m->pos == act->pos) {
            foe = m;
            break;
        }
    }
    if (foe == nullptr) return;

    int odds = 50;
    if (act->agent->info.role == DUELIST) odds += 15;
    if (foe->agent->info.role == SENTINEL) odds -= 15;
    if (act->agent->info.role == INITIATOR || act->agent->info.role == CONTROLLER) odds += 5;

    cout << "  [DUEL!] " << act->agent->info.name << " bertemu "
         << foe->agent->info.name << " di " << act->pos->info.name << "! ";

    adrAnggota win  = (randInt(1, 100) <= odds) ? act : foe;
    adrAnggota lose = (win == act) ? foe : act;

    lose->alive = false;
    win->roundKills++;
    cout << win->agent->info.name << " memenangkan duel!" << endl;

    if (lose->hasSpike && !rd.planted) {
        lose->hasSpike = false;
        rd.spikePos = lose->pos;
        cout << "  [SPIKE] Spike terjatuh di " << rd.spikePos->info.name << "!" << endl;
    }
}

// auto pickup dropped Spike kalau dilewati alive attacker
void tryGrabSpike(Ronde &rd, adrAnggota m, bool atk) {
    if (atk && m->alive && !rd.planted && rd.spikePos != nullptr && m->pos == rd.spikePos) {
        m->hasSpike = true;
        rd.spikePos = nullptr;
        cout << "  [SPIKE] " << m->agent->info.name << " mengambil kembali Spike!" << endl;
    }
}

// AI bot turn logic: plant/defuse Spike atau move step-by-step pake Dijkstra
bool botTurn(Ronde &rd, Graph &g, adrAnggota bot, bool atk) {
    if (atk) {
        if (bot->hasSpike && bot->pos->info.type == SITE && !rd.planted) {
            rd.planted = true;
            bot->hasSpike = false;
            rd.spikePos = bot->pos;
            rd.spikeTimer = SPIKE_TIME;
            cout << "[BOT ATK] " << bot->agent->info.name << " menanam SPIKE di "
                 << bot->pos->info.name << "! (Timer: " << rd.spikeTimer << " giliran)" << endl;
            return false;
        }
        adrVertex goal = (!rd.planted && rd.spikePos != nullptr)
                         ? rd.spikePos
                         : nearestSite(g, bot->pos);
        adrVertex nxt = stepToward(g, bot->pos, goal);
        if (nxt != nullptr) {
            insertFirstHelp(bot->steps, allocHelp(bot->pos, 0));
            bot->pos = nxt;
            cout << "[BOT ATK] " << bot->agent->info.name << " bergerak ke " << nxt->info.name << "." << endl;
        } else {
            cout << "[BOT ATK] " << bot->agent->info.name << " berjaga di " << bot->pos->info.name << "." << endl;
        }
    } else {
        if (rd.planted && bot->pos == rd.spikePos) {
            cout << "[BOT DEF] " << bot->agent->info.name << " menjinakkan (DEFUSE) Spike di "
                 << bot->pos->info.name << "!" << endl;
            return true;
        }
        adrVertex goal = rd.planted ? rd.spikePos : nearestSite(g, bot->pos);
        if (!rd.planted && bot->pos->info.type == SITE) {
            cout << "[BOT DEF] " << bot->agent->info.name << " menjaga " << bot->pos->info.name << "." << endl;
        } else {
            adrVertex nxt = stepToward(g, bot->pos, goal);
            if (nxt != nullptr) {
                insertFirstHelp(bot->steps, allocHelp(bot->pos, 0));
                bot->pos = nxt;
                cout << "[BOT DEF] " << bot->agent->info.name << " rotasi ke " << nxt->info.name << "." << endl;
            } else {
                cout << "[BOT DEF] " << bot->agent->info.name << " bertahan di " << bot->pos->info.name << "." << endl;
            }
        }
    }
    return false;
}

// free tactical HUD: posisi team per MLL area, Dijkstra recommendation, & step stack
void showTacInfo(Graph &g, ListArea areas, Ronde &rd, adrAnggota m, ListTim *team) {
    cout << endl << "--- INFO TAKTIS (GRATIS) ---" << endl;
    cout << "[Status Tim per Area (MLL)]:" << endl;
    for (adrArea a = areas.first; a != nullptr; a = a->next) {
        cout << "  * " << a->name << ": ";
        bool any = false;
        for (adrAnggota cur = team->first; cur != nullptr; cur = cur->next) {
            if (cur->alive && cur->pos->area == a) {
                cout << cur->agent->info.name << "(" << cur->pos->info.name << ") ";
                any = true;
            }
        }
        if (rd.spikePos != nullptr && rd.spikePos->area == a) {
            cout << "[SPIKE di " << rd.spikePos->info.name << "]";
            any = true;
        }
        if (!any) cout << "-";
        cout << endl;
    }

    adrVertex goal = (rd.planted && rd.spikePos != nullptr)
                     ? rd.spikePos
                     : nearestSite(g, m->pos);
    if (goal != nullptr) {
        int sec = dijkstra(g, m->pos, goal);
        cout << "[Rekomendasi Dijkstra ke " << goal->info.name << " (" << sec << "d)]: ";
        ListBantu path = buildPath(goal);
        printPath(path);
        clearHelp(path);
    }

    cout << "[Riwayat Langkah Mundur (SLL)]: ";
    if (emptyHelp(m->steps)) cout << "(belum melangkah)" << endl;
    else printPath(m->steps);
}

// handle interactive turn buat active member milik player (move, step back, plant/defuse, hold)
bool playerTurn(Ronde &rd, Graph &g, ListArea areas, adrAnggota m, bool atk) {
    while (true) {
        cout << endl << "----------------------------------------------------" << endl;
        cout << "GILIRAN #" << (rd.turn + 1) << " | Spike: ";
        if (rd.planted) {
            cout << "TERTANAM di " << rd.spikePos->info.name << " (" << rd.spikeTimer << " giliran lagi)";
        } else if (rd.spikePos != nullptr) {
            cout << "JATUH di " << rd.spikePos->info.name;
        } else {
            cout << "Belum ditanam";
        }
        cout << endl << "[" << (atk ? "ATTACKER" : "DEFENDER") << "] "
             << m->agent->info.name << " (" << roleName(m->agent->info.role) << ")"
             << (m->hasSpike ? " [MEMBAWA SPIKE]" : "")
             << " di " << m->pos->info.name
             << " (Area: " << (m->pos->area != nullptr ? m->pos->area->name : "-") << ")" << endl;

        cout << "Jalur keluar: ";
        int no = 1;
        for (adrEdge e = m->pos->firstEdge; e != nullptr; e = e->next, no++) {
            cout << "[" << no << "] " << e->dest->info.name << " (" << e->time << "d)  ";
        }
        cout << endl << "----------------------------------------------------" << endl;
        cout << "1. Bergerak ke tetangga     4. Info Taktis & Rute (Gratis)" << endl;
        cout << "2. Mundur 1 langkah (SLL)   5. Diam" << endl;
        cout << "3. Plant / Defuse Spike     0. Menyerah" << endl;

        int act = getInt("Pilih aksi (0-5): ", 0, 5);
        if (act == 4) {
            showTacInfo(g, areas, rd, m, atk ? rd.atk : rd.def);
            continue;
        }
        if (act == 0) {
            if (askYesNo("Yakin ingin menyerah?")) {
                rd.gaveUp = true;
                rd.gaveUpSide = atk ? ATTACKER : DEFENDER;
                return false;
            }
            continue;
        }
        if (act == 5) {
            cout << "  -> " << m->agent->info.name << " memilih berdiam." << endl;
            return false;
        }
        if (act == 1) {
            int deg = outDeg(m->pos);
            if (deg == 0) {
                cout << "[!] Lokasi buntu, tidak ada jalur keluar." << endl;
                continue;
            }
            cout << "Nomor jalur tujuan (1-" << deg << ")";
            int pick = getInt(": ", 1, deg);
            adrEdge e = m->pos->firstEdge;
            for (int k = 1; k < pick; k++) e = e->next;
            insertFirstHelp(m->steps, allocHelp(m->pos, 0));
            m->pos = e->dest;
            cout << "  -> " << m->agent->info.name << " bergerak ke " << m->pos->info.name << "." << endl;
            return false;
        }
        if (act == 2) {
            if (emptyHelp(m->steps)) {
                cout << "[!] Riwayat langkah kosong, belum bisa mundur." << endl;
                continue;
            }
            adrVertex back = m->steps.first->loc;
            if (findEdge(m->pos, back) == nullptr) {
                cout << "[!] Tidak ada jalur balik ke " << back->info.name << " (jalur satu arah!)." << endl;
                continue;
            }
            adrBantu old = nullptr;
            deleteFirstHelp(m->steps, old);
            old = nullptr;
            m->pos = back;
            cout << "  -> " << m->agent->info.name << " mundur kembali ke " << m->pos->info.name << "." << endl;
            return false;
        }
        if (act == 3) {
            if (atk) {
                if (!m->hasSpike) {
                    cout << "[!] Agent ini tidak membawa Spike." << endl;
                    continue;
                }
                if (m->pos->info.type != SITE) {
                    cout << "[!] Plant Spike hanya bisa dilakukan di lokasi bertipe Site." << endl;
                    continue;
                }
                rd.planted = true;
                m->hasSpike = false;
                rd.spikePos = m->pos;
                rd.spikeTimer = SPIKE_TIME;
                cout << "  -> [SPIKE PLANTED!] " << m->agent->info.name << " menanam Spike di "
                     << m->pos->info.name << "! Timer: " << rd.spikeTimer << " giliran." << endl;
                return false;
            } else {
                if (!rd.planted || m->pos != rd.spikePos) {
                    cout << "[!] Defuse hanya bisa dilakukan di lokasi tempat Spike ditanam." << endl;
                    continue;
                }
                cout << "  -> [SPIKE DEFUSED!] " << m->agent->info.name << " berhasil menjinakkan Spike!" << endl;
                return true;
            }
        }
    }
}

// main loop buat 1 full round vs Bot + update account stats & match history
void playRound(adrAkun user, ListAgent pool, ListArea areas, Graph &g) {
    if (user->team.size == 0) {
        cout << "[!] Tim Saya masih kosong! Silakan susun tim dulu di menu Tim Saya." << endl;
        return;
    }
    if (!checkMap(g, false)) {
        cout << "[!] Map belum siap/valid, hubungi Admin." << endl;
        return;
    }

    cout << endl << "=== PERSIAPAN RONDE VALORANT ===" << endl;
    cout << "1. Bermain sebagai Attacker (Tanam & kawal Spike)" << endl;
    cout << "2. Bermain sebagai Defender (Jaga Site & Defuse Spike)" << endl;
    int mySide = (getInt("Pilih sisi (1-2): ", 1, 2) == 1) ? ATTACKER : DEFENDER;

    ListTim bots;
    makeBotTeam(bots, pool, user->team.size);

    Ronde rd;
    rd.atk = (mySide == ATTACKER) ? &user->team : &bots;
    rd.def = (mySide == DEFENDER) ? &user->team : &bots;
    rd.lastAtk = nullptr;
    rd.lastDef = nullptr;
    rd.atkTurn = true;
    rd.turn = 0;
    rd.planted = false;
    rd.spikePos = nullptr;
    rd.spikeTimer = 0;
    rd.gaveUp = false;
    rd.gaveUpSide = -1;

    prepTeam(*rd.atk, findSpawn(g, SPAWN_ATK));
    prepTeam(*rd.def, findSpawn(g, SPAWN_DEF));
    if (rd.atk->first != nullptr) rd.atk->first->hasSpike = true;

    cout << endl << "Lawan (DLL Bot Sementara): ";
    for (adrAnggota b = bots.first; b != nullptr; b = b->next) {
        cout << b->agent->info.name << (b->next != nullptr ? ", " : "\n");
    }

    int winner = -1;
    string why = "";

    while (true) {
        ListTim *tm = rd.atkTurn ? rd.atk : rd.def;
        adrAnggota &last = rd.atkTurn ? rd.lastAtk : rd.lastDef;
        adrAnggota cur = nextAlive(*tm, last);

        if (cur != nullptr) {
            last = cur;
            bool myTurn = (rd.atkTurn && mySide == ATTACKER) ||
                          (!rd.atkTurn && mySide == DEFENDER);

            bool defused = myTurn ? playerTurn(rd, g, areas, cur, rd.atkTurn)
                                  : botTurn(rd, g, cur, rd.atkTurn);

            if (rd.gaveUp) {
                winner = (rd.gaveUpSide == ATTACKER) ? DEFENDER : ATTACKER;
                why = "Menyerah";
                break;
            }
            if (defused) {
                winner = DEFENDER;
                why = "Spike di-defuse";
                break;
            }

            tryGrabSpike(rd, cur, rd.atkTurn);
            runDuel(rd, cur, rd.atkTurn);
        }

        rd.turn++;
        if (rd.planted) {
            rd.spikeTimer--;
            if (rd.spikeTimer <= 0) {
                winner = ATTACKER;
                why = "Spike meledak";
                break;
            }
        }

        if (countAlive(*rd.def) == 0) {
            winner = ATTACKER;
            why = "Eliminasi Defender";
            break;
        }
        if (countAlive(*rd.atk) == 0 && !rd.planted) {
            winner = DEFENDER;
            why = "Eliminasi Attacker";
            break;
        }
        if (!rd.planted && rd.turn >= MAX_TURN) {
            winner = DEFENDER;
            why = "Waktu habis";
            break;
        }

        rd.atkTurn = !rd.atkTurn;
    }

    int totK = 0, totD = 0, topK = -1;
    string mvp = "-";

    for (adrAnggota p = user->team.first; p != nullptr; p = p->next) {
        totK += p->roundKills;
        p->kills += p->roundKills;
        if (!p->alive) {
            totD++;
            p->deaths++;
        }
        if (p->roundKills > topK) {
            topK = p->roundKills;
            mvp = p->agent->info.name;
        }
        clearHelp(p->steps);
    }
    for (adrAnggota b = bots.first; b != nullptr; b = b->next) {
        if (b->roundKills > topK) {
            topK = b->roundKills;
            mvp = b->agent->info.name + " (Bot)";
        }
    }

    bool won = (winner == mySide);
    user->info.played++;
    if (won) user->info.wins++;
    else user->info.losses++;
    user->info.kills += totK;
    user->info.deaths += totD;

    Pertandingan rec;
    rec.id = user->nextId++;
    rec.side = mySide;
    rec.win = won;
    rec.reason = why;
    rec.turns = rd.turn;
    rec.kills = totK;
    rec.deaths = totD;
    rec.mvp = mvp;
    insertLastHist(user->history, allocHist(rec));

    cout << endl << "============================================" << endl;
    cout << "              HASIL AKHIR RONDE             " << endl;
    cout << "============================================" << endl;
    cout << "Status   : " << (won ? "VICTORY (MENANG!)" : "DEFEAT (KALAH)") << endl;
    cout << "Alasan   : " << why << " (" << rd.turn << " giliran)" << endl;
    cout << "K/D Tim  : " << totK << " Kills / " << totD << " Deaths" << endl;
    cout << "MVP      : " << mvp << endl;
    cout << "============================================" << endl;

    clearTeam(bots);
}

// ================= CONSOLE MENUS =================

// submenu Admin buat manage Graph locations, paths, & BFS map validation
void mapMenu(Graph &g, ListArea &areas) {
    while (true) {
        cout << endl << "--- KELOLA MAP (GRAPH) ---" << endl;
        cout << "1. Tampilkan Map (Adjacency List)" << endl;
        cout << "2. Tambah Lokasi (+ Area MLL)" << endl;
        cout << "3. Hapus Lokasi" << endl;
        cout << "4. Tambah Jalur" << endl;
        cout << "5. Hapus Jalur" << endl;
        cout << "6. Validasi Map (BFS)" << endl;
        cout << "0. Kembali" << endl;
        int opt = getInt("Pilih (0-6): ", 0, 6);
        if (opt == 0) break;
        if (opt == 1) {
            printGraph(g);
        } else if (opt == 2) {
            if (areas.first == nullptr) {
                cout << "[!] Buat Area terlebih dahulu." << endl;
                continue;
            }
            string name = getInput("Nama lokasi baru: ");
            if (findVertex(g, name) != nullptr) {
                cout << "[!] Nama lokasi sudah ada." << endl;
                continue;
            }
            cout << "Tipe: 0=Umum, 1=Spawn Attacker, 2=Spawn Defender, 3=Site" << endl;
            int type = getInt("Pilih tipe (0-3): ", 0, 3);
            printAreas(areas);
            string zName = getInput("Masukkan nama Area tujuan: ");
            adrArea ar = findArea(areas, zName);
            if (ar == nullptr) {
                cout << "[!] Area tidak ditemukan." << endl;
                continue;
            }
            adrVertex v = allocVertex(name, type);
            insertLastVertex(g, v);
            addLocToArea(ar, v);
            cout << "[OK] Lokasi ditambahkan ke Graph dan Area " << ar->name << "." << endl;
        } else if (opt == 3) {
            string name = getInput("Nama lokasi yang dihapus: ");
            adrVertex v = findVertex(g, name);
            if (v == nullptr) {
                cout << "[!] Lokasi tidak ditemukan." << endl;
                continue;
            }
            removeLoc(g, v);
            cout << "[OK] Lokasi beserta jalur terkait berhasil dihapus." << endl;
            if (!checkMap(g, false)) {
                cout << "[PERINGATAN] Map saat ini menjadi tidak valid!" << endl;
            }
        } else if (opt == 4) {
            string src = getInput("Lokasi asal: ");
            string dst = getInput("Lokasi tujuan: ");
            int t = getInt("Waktu tempuh (detik, 1-99): ", 1, 99);
            bool both = askYesNo("Jalur dua arah?");
            if (addPath(g, src, dst, t, both)) {
                cout << "[OK] Jalur berhasil ditambahkan." << endl;
            }
        } else if (opt == 5) {
            string src = getInput("Lokasi asal: ");
            string dst = getInput("Lokasi tujuan: ");
            bool both = askYesNo("Hapus arah sebaliknya juga?");
            if (removePath(g, src, dst, both)) {
                cout << "[OK] Jalur berhasil dihapus." << endl;
            } else {
                cout << "[!] Jalur tidak ditemukan." << endl;
            }
        } else if (opt == 6) {
            checkMap(g, true);
        }
    }
}

// submenu Admin buat manage MLL areas & move location antar area
void areaMenu(ListArea &areas, Graph &g) {
    while (true) {
        cout << endl << "--- KELOLA AREA (MLL 1-ke-N) ---" << endl;
        cout << "1. Tampilkan Semua Area & Lokasinya" << endl;
        cout << "2. Tambah Area Baru" << endl;
        cout << "3. Hapus Area Kosong" << endl;
        cout << "4. Pindahkan Lokasi ke Area Lain" << endl;
        cout << "5. Cari Area dari Nama Lokasi (O(1))" << endl;
        cout << "0. Kembali" << endl;
        int opt = getInt("Pilih (0-5): ", 0, 5);
        if (opt == 0) break;
        if (opt == 1) {
            printAreas(areas);
        } else if (opt == 2) {
            string name = getInput("Nama area baru: ");
            if (findArea(areas, name) != nullptr) {
                cout << "[!] Area sudah ada." << endl;
            } else {
                insertLastArea(areas, allocArea(name));
                cout << "[OK] Area ditambahkan." << endl;
            }
        } else if (opt == 3) {
            string name = getInput("Nama area yang dihapus: ");
            adrArea a = findArea(areas, name);
            if (a == nullptr) {
                cout << "[!] Area tidak ditemukan." << endl;
            } else if (removeEmptyArea(areas, a)) {
                cout << "[OK] Area dihapus." << endl;
            }
        } else if (opt == 4) {
            string loc = getInput("Nama lokasi yang dipindah: ");
            adrVertex v = findVertex(g, loc);
            if (v == nullptr) {
                cout << "[!] Lokasi tidak ditemukan." << endl;
                continue;
            }
            string to = getInput("Nama area tujuan: ");
            adrArea a = findArea(areas, to);
            if (a == nullptr) {
                cout << "[!] Area tujuan tidak ditemukan." << endl;
                continue;
            }
            if (moveLocArea(v, a)) {
                cout << "[OK] Lokasi dipindahkan ke " << a->name << "." << endl;
            }
        } else if (opt == 5) {
            string loc = getInput("Nama lokasi: ");
            adrArea a = getLocArea(g, loc);
            if (a == nullptr) cout << "[!] Lokasi tidak ditemukan." << endl;
            else cout << "  -> Lokasi berada di Area: " << a->name << endl;
        }
    }
}

// submenu Admin buat manage Agent Pool DLL & bubble sort by name
void agentMenu(ListAgent &pool, ListAkun &accs) {
    while (true) {
        cout << endl << "--- KELOLA AGENT POOL (DLL) ---" << endl;
        cout << "1. Tampilkan Agent Maju & Mundur" << endl;
        cout << "2. Tambah Agent Baru" << endl;
        cout << "3. Hapus Agent" << endl;
        cout << "4. Urutkan Agent berdasarkan Nama (Bubble Sort Node)" << endl;
        cout << "0. Kembali" << endl;
        int opt = getInt("Pilih (0-4): ", 0, 4);
        if (opt == 0) break;
        if (opt == 1) {
            printAgentFwd(pool);
            printAgentBwd(pool);
        } else if (opt == 2) {
            string name = getInput("Nama agent baru: ");
            if (findAgent(pool, name) != nullptr) {
                cout << "[!] Agent sudah ada." << endl;
                continue;
            }
            cout << "Role: 0=Duelist, 1=Controller, 2=Initiator, 3=Sentinel" << endl;
            int role = getInt("Pilih role (0-3): ", 0, 3);
            cout << "Posisi sisip: 1=Depan (First), 2=Belakang (Last), 3=Setelah Agent tertentu" << endl;
            int pos = getInt("Pilih posisi (1-3): ", 1, 3);
            if (pos == 1) {
                insertFirstAgent(pool, allocAgent(name, role));
            } else if (pos == 2) {
                insertLastAgent(pool, allocAgent(name, role));
            } else {
                string ref = getInput("Sisipkan setelah agent: ");
                adrAgent pre = findAgent(pool, ref);
                if (pre == nullptr) {
                    cout << "[!] Agent patokan tidak ditemukan." << endl;
                    continue;
                }
                insertAfterAgent(pool, pre, allocAgent(name, role));
            }
            cout << "[OK] Agent ditambahkan." << endl;
        } else if (opt == 3) {
            string name = getInput("Nama agent yang dihapus: ");
            adrAgent ag = findAgent(pool, name);
            if (ag == nullptr) {
                cout << "[!] Agent tidak ditemukan." << endl;
                continue;
            }
            int used = countUsersOf(accs, ag);
            if (used > 0) {
                cout << "[INFO] " << ag->info.name << " dipakai di " << used << " tim." << endl;
                if (!askYesNo("Tetap hapus dari semua tim dan pool?")) continue;
            }
            dropAgent(pool, accs, ag);
            cout << "[OK] Agent berhasil dihapus dengan aman." << endl;
        } else if (opt == 4) {
            bool asc = (getInt("Urutan (1=Menaik A-Z, 2=Menurun Z-A): ", 1, 2) == 1);
            sortAgent(pool, asc);
            cout << "[OK] Agent pool berhasil diurutkan." << endl;
            printAgentFwd(pool);
        }
    }
}

// submenu Admin buat list, add new Admin, delete, & inspect Account SLL
void accMenu(ListAkun &accs, adrAkun cur) {
    while (true) {
        cout << endl << "--- KELOLA AKUN (SLL) ---" << endl;
        cout << "1. Tampilkan Semua Akun" << endl;
        cout << "2. Tambah Akun Admin" << endl;
        cout << "3. Hapus Akun" << endl;
        cout << "4. Cari Detail Akun" << endl;
        cout << "0. Kembali" << endl;
        int opt = getInt("Pilih (0-4): ", 0, 4);
        if (opt == 0) break;
        if (opt == 1) {
            printAcc(accs);
        } else if (opt == 2) {
            string u = getInput("Username Admin baru: ");
            if (!validNewUser(accs, u)) continue;
            string pw = getInput("Password (min 6 karakter): ");
            if (lenStr(pw) < 6) {
                cout << "[!] Password minimal 6 karakter." << endl;
                continue;
            }
            insertLastAcc(accs, allocAcc(u, pw, ADMIN));
            cout << "[OK] Akun Admin berhasil ditambahkan." << endl;
        } else if (opt == 3) {
            string u = getInput("Username yang dihapus: ");
            if (removeAcc(accs, findAcc(accs, u), cur)) {
                cout << "[OK] Akun berhasil dihapus." << endl;
            }
        } else if (opt == 4) {
            string u = getInput("Username yang dicari: ");
            adrAkun q = findAcc(accs, u);
            if (q == nullptr) {
                cout << "[!] Akun tidak ditemukan." << endl;
            } else {
                cout << "Username : " << q->info.username << " ("
                     << (q->info.role == ADMIN ? "Admin" : "Pemain") << ")" << endl;
                cout << "Statistik: Main " << q->info.played << ", Menang " << q->info.wins
                     << ", Kalah " << q->info.losses << endl;
                printTeamFwd(q->team);
            }
        }
    }
}

// submenu Player buat cek fastest route (Dijkstra) & fewest hops (BFS)
void navMenu(Graph &g) {
    while (true) {
        cout << endl << "--- NAVIGASI & RUTE MAP (GRAPH + SLL BANTU) ---" << endl;
        cout << "1. Rute Tercepat (Dijkstra)" << endl;
        cout << "2. Rute Langkah Tersedikit (BFS)" << endl;
        cout << "3. Tampilkan Daftar Lokasi Map" << endl;
        cout << "0. Kembali" << endl;
        int opt = getInt("Pilih (0-3): ", 0, 3);
        if (opt == 0) break;
        if (opt == 3) {
            printGraph(g);
            continue;
        }

        string from = getInput("Lokasi asal: ");
        string to   = getInput("Lokasi tujuan: ");
        adrVertex u = findVertex(g, from);
        adrVertex v = findVertex(g, to);
        if (u == nullptr || v == nullptr) {
            cout << "[!] Lokasi asal atau tujuan tidak ditemukan." << endl;
            continue;
        }
        if (opt == 1) {
            int sec = dijkstra(g, u, v);
            if (sec >= INF) {
                cout << "[!] Tidak ada rute dari " << u->info.name << " ke " << v->info.name << "." << endl;
            } else {
                ListBantu path = buildPath(v);
                cout << "Rute Tercepat (" << sec << " detik): ";
                printPath(path);
                clearHelp(path);
            }
        } else if (opt == 2) {
            int st = 0;
            if (!bfsPath(g, u, v, st)) {
                cout << "[!] Tidak ada rute." << endl;
            } else {
                ListBantu path = buildPath(v);
                cout << "Rute BFS (" << st << " langkah): ";
                printPath(path);
                clearHelp(path);
            }
        }
    }
}

// submenu Player buat manage team roster (add, remove, swap pointer, & insertion sort)
void teamMenu(adrAkun user, ListAgent pool) {
    while (true) {
        cout << endl << "--- TIM SAYA (" << user->team.size << "/" << MAX_TEAM << " AGENT - DLL) ---" << endl;
        cout << "1. Tampilkan Tim (Maju & Mundur)" << endl;
        cout << "2. Tambah Anggota dari Agent Pool" << endl;
        cout << "3. Hapus Anggota" << endl;
        cout << "4. Tukar Urutan Dua Anggota (Sambung Pointer)" << endl;
        cout << "5. Urutkan Tim (Insertion Sort Pointer)" << endl;
        cout << "0. Kembali" << endl;
        int opt = getInt("Pilih (0-5): ", 0, 5);
        if (opt == 0) break;
        if (opt == 1) {
            printTeamFwd(user->team);
            printTeamBwd(user->team);
        } else if (opt == 2) {
            if (user->team.size >= MAX_TEAM) {
                cout << "[!] Tim sudah penuh (maks 5)." << endl;
                continue;
            }
            printAgentFwd(pool);
            string name = getInput("Nama agent yang dipilih: ");
            adrAgent ag = findAgent(pool, name);
            if (ag == nullptr) {
                cout << "[!] Agent tidak ada di pool." << endl;
                continue;
            }
            if (findMember(user->team, ag->info.name) != nullptr) {
                cout << "[!] Agent tersebut sudah ada di Tim Saya." << endl;
                continue;
            }
            insertLastMember(user->team, allocMember(ag));
            cout << "[OK] " << ag->info.name << " masuk ke Tim Saya." << endl;
        } else if (opt == 3) {
            string name = getInput("Nama agent yang dihapus dari tim: ");
            adrAnggota m = findMember(user->team, name);
            if (m == nullptr) {
                cout << "[!] Agent tidak ada di tim." << endl;
            } else {
                adrAnggota out = nullptr;
                if (m == user->team.first) deleteFirstMember(user->team, out);
                else if (m == user->team.last) deleteLastMember(user->team, out);
                else deleteAfterMember(user->team, m->prev, out);
                if (out != nullptr) {
                    clearHelp(out->steps);
                    out->agent = nullptr;
                    out = nullptr;
                }
                cout << "[OK] Anggota dihapus dari tim." << endl;
            }
        } else if (opt == 4) {
            printTeamFwd(user->team);
            string n1 = getInput("Nama anggota pertama: ");
            string n2 = getInput("Nama anggota kedua: ");
            adrAnggota a = findMember(user->team, n1);
            adrAnggota b = findMember(user->team, n2);
            if (a == nullptr || b == nullptr || a == b) {
                cout << "[!] Pilihan anggota tidak valid." << endl;
            } else {
                swapMember(user->team, a, b);
                cout << "[OK] Urutan berhasil ditukar." << endl;
                printTeamFwd(user->team);
            }
        } else if (opt == 5) {
            bool byKill = (getInt("Kunci urut (1=Nama, 2=Kills): ", 1, 2) == 2);
            bool asc    = (getInt("Arah urut (1=Menaik, 2=Menurun): ", 1, 2) == 1);
            sortTeam(user->team, byKill, asc);
            cout << "[OK] Tim berhasil diurutkan." << endl;
            printTeamFwd(user->team);
        }
    }
}

// dashboard utama buat user dengan role ADMIN
void adminMenu(ListAkun &accs, adrAkun cur, ListAgent &pool, ListArea &areas, Graph &g) {
    while (true) {
        cout << endl << "============================================" << endl;
        cout << " DASHBOARD ADMIN [" << cur->info.username << "]" << endl;
        cout << "============================================" << endl;
        cout << "1. Kelola Map (Graph)" << endl;
        cout << "2. Kelola Area (MLL)" << endl;
        cout << "3. Kelola Agent Pool (DLL)" << endl;
        cout << "4. Kelola Akun (SLL)" << endl;
        cout << "0. Logout" << endl;
        int opt = getInt("Pilih menu (0-4): ", 0, 4);
        if (opt == 0) break;
        if (opt == 1) mapMenu(g, areas);
        else if (opt == 2) areaMenu(areas, g);
        else if (opt == 3) agentMenu(pool, accs);
        else if (opt == 4) accMenu(accs, cur);
    }
}

// dashboard utama buat user dengan role PLAYER
void playerMenu(ListAkun &accs, adrAkun cur, ListAgent &pool, ListArea &areas, Graph &g) {
    while (true) {
        int wr = (cur->info.played > 0) ? (cur->info.wins * 100 / cur->info.played) : 0;
        cout << endl << "============================================" << endl;
        cout << " DASHBOARD PEMAIN [" << cur->info.username << "]" << endl;
        cout << " Main: " << cur->info.played << " | Menang: " << cur->info.wins
             << " | Kalah: " << cur->info.losses << " | WR: " << wr << "%" << endl;
        cout << "============================================" << endl;
        if (cur->team.size == 0) {
            cout << " [INFO] Tim kamu masih kosong. Susun tim di menu 3!" << endl;
        }
        cout << "1. Lihat Map & Pembagian Area (Graph + MLL)" << endl;
        cout << "2. Navigasi & Rute Tercepat (Dijkstra & BFS)" << endl;
        cout << "3. Tim Saya (" << cur->team.size << "/" << MAX_TEAM << " agent - DLL)" << endl;
        cout << "4. Main Simulasi Ronde (vs Bot)" << endl;
        cout << "5. Riwayat Pertandingan (DLL)" << endl;
        cout << "6. Leaderboard Pemain (SLL)" << endl;
        cout << "0. Logout" << endl;
        int opt = getInt("Pilih menu (0-6): ", 0, 6);
        if (opt == 0) break;
        if (opt == 1) {
            printGraph(g);
            cout << endl;
            printAreas(areas);
        } else if (opt == 2) {
            navMenu(g);
        } else if (opt == 3) {
            teamMenu(cur, pool);
        } else if (opt == 4) {
            playRound(cur, pool, areas, g);
        } else if (opt == 5) {
            printHist(cur->history);
            if (cur->history.first != nullptr && askYesNo("Ingin menghapus salah satu nomor riwayat?")) {
                int id = getInt("Nomor pertandingan yang dihapus: ", 1, 9999);
                if (removeHistId(cur->history, id)) cout << "[OK] Riwayat dihapus." << endl;
                else cout << "[!] Nomor tidak ditemukan." << endl;
            }
        } else if (opt == 6) {
            showBoard(accs, cur);
        }
    }
}

// entry menu aplikasi: handle login (max 3x attempt), player registration, & exit cleanup
void mainMenu(ListAkun &accs, ListAgent &pool, ListArea &areas, Graph &g) {
    while (true) {
        cout << endl << "============================================" << endl;
        cout << "     VALORANT : MAP & SITE NAVIGATION       " << endl;
        cout << "============================================" << endl;
        cout << "1. Login" << endl;
        cout << "2. Registrasi Pemain" << endl;
        cout << "0. Keluar" << endl;
        cout << "--------------------------------------------" << endl;
        int opt = getInt("Pilih menu (0-2): ", 0, 2);
        if (opt == 0 || cin.eof()) {
            wipeAll(accs, pool, areas, g);
            cout << "Seluruh struktur data dikosongkan. Sampai jumpa!" << endl;
            break;
        }
        if (opt == 1) {
            adrAkun user = nullptr;
            for (int t = 1; t <= 3; t++) {
                cout << endl << "--- LOGIN (Percobaan " << t << "/3) ---" << endl;
                string u  = getInput("Username: ");
                string pw = getInput("Password: ");
                user = loginAcc(accs, u, pw);
                if (user != nullptr) break;
                cout << "[!] Username atau password salah." << endl;
            }
            if (user == nullptr) {
                cout << "[!] Gagal login 3 kali. Kembali ke Menu Awal." << endl;
            } else {
                cout << "Selamat datang, " << user->info.username << "!" << endl;
                if (user->info.role == ADMIN) adminMenu(accs, user, pool, areas, g);
                else playerMenu(accs, user, pool, areas, g);
            }
        } else if (opt == 2) {
            cout << endl << "--- REGISTRASI PEMAIN BARU ---" << endl;
            string u = getInput("Username (3-15 alfanumerik): ");
            if (!validNewUser(accs, u)) continue;
            string p1 = getInput("Password (min 6 karakter): ");
            if (lenStr(p1) < 6) {
                cout << "[!] Password minimal 6 karakter." << endl;
                continue;
            }
            string p2 = getInput("Konfirmasi Password: ");
            if (p1 != p2) {
                cout << "[!] Konfirmasi password tidak cocok." << endl;
                continue;
            }
            insertLastAcc(accs, allocAcc(u, p1, PLAYER));
            cout << "[OK] Registrasi berhasil! Silakan login." << endl;
        }
    }
}
