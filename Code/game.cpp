#include "../header/valorant.h"

// 1. Basic string, RNG, and input helpers (pure iostream)
static int rngSeed = 202611;

int angkaAcak(int minVal, int maxVal) {
    rngSeed = rngSeed * 1103515245 + 12345;
    if (rngSeed < 0) {
        rngSeed = -rngSeed;
    }
    int range = maxVal - minVal + 1;
    if (range <= 1) return minVal;
    return minVal + (rngSeed % range);
}

int panjangString(string s) {
    int i = 0;
    while (s[i] != '\0') {
        i = i + 1;
    }
    return i;
}

char keHurufKecilChar(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c - 'A' + 'a';
    }
    return c;
}

bool samaTanpaKapital(string a, string b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (keHurufKecilChar(a[i]) != keHurufKecilChar(b[i])) {
            return false;
        }
        i = i + 1;
    }
    return a[i] == '\0' && b[i] == '\0';
}

bool lebihKecilAbjad(string a, string b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        char ca = keHurufKecilChar(a[i]);
        char cb = keHurufKecilChar(b[i]);
        if (ca != cb) {
            return ca < cb;
        }
        i = i + 1;
    }
    return a[i] == '\0' && b[i] != '\0';
}

bool hanyaAlfanumerik(string s) {
    if (s[0] == '\0') return false;
    int i = 0;
    while (s[i] != '\0') {
        char c = s[i];
        bool isAlpha = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        bool isDigit = (c >= '0' && c <= '9');
        if (!isAlpha && !isDigit) {
            return false;
        }
        i = i + 1;
    }
    return true;
}

string pangkasSpasiManual(string s) {
    int n = panjangString(s);
    int start = 0;
    while (start < n && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r')) {
        start = start + 1;
    }
    if (start >= n) return "";
    int end = n - 1;
    while (end > start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r')) {
        end = end - 1;
    }
    string res = "";
    int i = start;
    while (i <= end) {
        res = res + s[i];
        i = i + 1;
    }
    return res;
}

int bacaInt(string prompt, int minVal, int maxVal) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return minVal;
        }
        line = pangkasSpasiManual(line);
        int n = panjangString(line);
        if (n == 0) {
            cout << "[!] Input tidak boleh kosong." << endl;
            continue;
        }

        bool isNeg = false;
        int start = 0;
        if (line[0] == '-') {
            isNeg = true;
            start = 1;
        }
        if (start >= n) {
            cout << "[!] Masukkan angka yang valid." << endl;
            continue;
        }

        bool ok = true;
        int val = 0;
        int i = start;
        while (i < n) {
            if (line[i] < '0' || line[i] > '9') {
                ok = false;
                break;
            }
            val = val * 10 + (line[i] - '0');
            i = i + 1;
        }
        if (isNeg) {
            val = -val;
        }

        if (!ok || val < minVal || val > maxVal) {
            cout << "[!] Pilihan harus berupa angka dari " << minVal << " sampai " << maxVal << "." << endl;
            continue;
        }
        rngSeed = rngSeed + val + n;
        return val;
    }
}

string bacaBaris(string prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return "";
        }
        line = pangkasSpasiManual(line);
        if (panjangString(line) > 0) {
            rngSeed = rngSeed + line[0];
            return line;
        }
        cout << "[!] Input tidak boleh kosong." << endl;
    }
}

bool konfirmasi(string prompt) {
    while (true) {
        string ans = bacaBaris(prompt + " (y/n): ");
        if (ans == "") return false;
        if (samaTanpaKapital(ans, "y") || samaTanpaKapital(ans, "ya")) return true;
        if (samaTanpaKapital(ans, "n") || samaTanpaKapital(ans, "tidak")) return false;
        cout << "[!] Ketik 'y' atau 'n'." << endl;
    }
}

string namaRoleAgent(int role) {
    if (role == DUELIST) return "Duelist";
    if (role == CONTROLLER) return "Controller";
    if (role == INITIATOR) return "Initiator";
    return "Sentinel";
}

string namaTipeLokasi(int type) {
    if (type == SPAWN_ATK) return "Spawn Attacker";
    if (type == SPAWN_DEF) return "Spawn Defender";
    if (type == SITE) return "Site";
    return "Umum";
}

// 2. Initial seed data & cleanup
void tambahLokAwal(Graph &G, adrArea area, string name, int type) {
    adrVertex v = allocateVertex(name, type);
    insertLastVertex(G, v);
    tambahLokasiKeArea(area, v);
}

void muatDataAwal(ListAkun &LA, ListAgent &LP, ListArea &LAr, Graph &G) {
    createListAkun(LA);
    createListAgent(LP);
    createListArea(LAr);
    createGraph(G);

    // 1. Default Agent Pool (12 Agents - DLL)
    insertLastAgent(LP, allocateAgent("Jett", DUELIST));
    insertLastAgent(LP, allocateAgent("Reyna", DUELIST));
    insertLastAgent(LP, allocateAgent("Phoenix", DUELIST));
    insertLastAgent(LP, allocateAgent("Omen", CONTROLLER));
    insertLastAgent(LP, allocateAgent("Brimstone", CONTROLLER));
    insertLastAgent(LP, allocateAgent("Viper", CONTROLLER));
    insertLastAgent(LP, allocateAgent("Sova", INITIATOR));
    insertLastAgent(LP, allocateAgent("Skye", INITIATOR));
    insertLastAgent(LP, allocateAgent("Breach", INITIATOR));
    insertLastAgent(LP, allocateAgent("Sage", SENTINEL));
    insertLastAgent(LP, allocateAgent("Cypher", SENTINEL));
    insertLastAgent(LP, allocateAgent("Killjoy", SENTINEL));

    // 2. Areas (5 MLL parents) & Ascent Map Locations (13 Graph vertices)
    adrArea atkArea   = allocateArea("Attacker Side"); insertLastArea(LAr, atkArea);
    adrArea midArea   = allocateArea("Mid");           insertLastArea(LAr, midArea);
    adrArea siteAArea = allocateArea("Site A");        insertLastArea(LAr, siteAArea);
    adrArea siteBArea = allocateArea("Site B");        insertLastArea(LAr, siteBArea);
    adrArea defArea   = allocateArea("Defender Side"); insertLastArea(LAr, defArea);

    tambahLokAwal(G, atkArea,   "Attacker Spawn", SPAWN_ATK);
    tambahLokAwal(G, atkArea,   "A Lobby",        NORMAL);
    tambahLokAwal(G, atkArea,   "B Lobby",        NORMAL);

    tambahLokAwal(G, midArea,   "Mid Bottom",     NORMAL);
    tambahLokAwal(G, midArea,   "Mid Catwalk",    NORMAL);
    tambahLokAwal(G, midArea,   "Mid Courtyard",  NORMAL);
    tambahLokAwal(G, midArea,   "Market",         NORMAL);

    tambahLokAwal(G, siteAArea, "A Main",         NORMAL);
    tambahLokAwal(G, siteAArea, "A Site",         SITE);
    tambahLokAwal(G, siteAArea, "A Heaven",       NORMAL);

    tambahLokAwal(G, siteBArea, "B Main",         NORMAL);
    tambahLokAwal(G, siteBArea, "B Site",         SITE);

    tambahLokAwal(G, defArea,   "Defender Spawn", SPAWN_DEF);

    // 3. Ascent Map Paths (15 two-way + 2 one-way = 32 directed edges)
    tambahJalur(G, "Attacker Spawn", "A Lobby",        6, true);
    tambahJalur(G, "Attacker Spawn", "Mid Bottom",     7, true);
    tambahJalur(G, "Attacker Spawn", "B Lobby",        6, true);
    tambahJalur(G, "A Lobby",        "A Main",         5, true);
    tambahJalur(G, "A Main",         "A Site",         4, true);
    tambahJalur(G, "A Site",         "A Heaven",       4, false); // climb stairs
    tambahJalur(G, "A Heaven",       "A Site",         1, false); // drop down
    tambahJalur(G, "A Heaven",       "Defender Spawn", 5, true);
    tambahJalur(G, "Mid Bottom",     "Mid Courtyard",  5, true);
    tambahJalur(G, "Mid Bottom",     "Mid Catwalk",    4, true);
    tambahJalur(G, "Mid Catwalk",    "A Main",         4, true);
    tambahJalur(G, "Mid Courtyard",  "Market",         4, true);
    tambahJalur(G, "Market",         "B Site",         3, true);
    tambahJalur(G, "Market",         "Defender Spawn", 5, true);
    tambahJalur(G, "B Lobby",        "B Main",         5, true);
    tambahJalur(G, "B Main",         "B Site",         4, true);
    tambahJalur(G, "B Site",         "Defender Spawn", 7, true);

    // 4. Default Accounts (SLL)
    insertLastAkun(LA, allocateAkun("admin",   "admin123",  ADMIN));
    adrAkun p1 = allocateAkun("pemain1", "pemain123", PLAYER);
    insertLastAnggota(p1->team, allocateAnggota(findAgent(LP, "Jett")));
    insertLastAnggota(p1->team, allocateAnggota(findAgent(LP, "Omen")));
    insertLastAnggota(p1->team, allocateAnggota(findAgent(LP, "Sage")));
    insertLastAkun(LA, p1);
    insertLastAkun(LA, allocateAkun("pemain2", "pemain123", PLAYER));
}

void hapusSemuaData(ListAkun &LA, ListAgent &LP, ListArea &LAr, Graph &G) {
    clearAkun(LA);
    clearAgent(LP);
    clearArea(LAr);
    clearGraph(G);
}

// 3. Round Simulation (Player vs Dijkstra Bot)
void siapkanTimRonde(ListTim &T, adrVertex spawn) {
    adrAnggota p = T.first;
    while (p != nullptr) {
        p->pos = spawn;
        p->alive = true;
        p->hasSpike = false;
        p->roundKills = 0;
        clearBantu(p->steps);
        p = p->next;
    }
}

void buatTimBot(ListTim &bot, ListAgent LP, int count) {
    createListTim(bot);
    int poolSize = countAgent(LP);
    if (poolSize == 0) return;
    int i = 0;
    while (i < count) {
        int pick = angkaAcak(1, poolSize);
        adrAgent ag = findAgentKe(LP, pick);
        insertLastAnggota(bot, allocateAnggota(ag));
        i = i + 1;
    }
}

adrVertex cariSiteTerdekat(Graph &G, adrVertex pos) {
    dijkstra(G, pos, nullptr);
    adrVertex best = nullptr;
    adrVertex v = G.first;
    while (v != nullptr) {
        if (v->info.type == SITE && v->dist < INF) {
            if (best == nullptr || v->dist < best->dist) {
                best = v;
            }
        }
        v = v->next;
    }
    return best;
}

adrVertex langkahPertamaMenuju(Graph &G, adrVertex src, adrVertex dst) {
    if (src == nullptr || dst == nullptr || src == dst) return nullptr;
    int total = dijkstra(G, src, dst);
    if (total >= INF) return nullptr;
    ListBantu path = susunRute(dst);
    adrVertex nextStep = nullptr;
    if (path.first != nullptr && path.first->next != nullptr) {
        nextStep = path.first->next->loc;
    }
    clearBantu(path);
    return nextStep;
}

void cekDuelOtomatis(Ronde &R, adrAnggota actor, bool isAtk) {
    ListTim *enemies = isAtk ? R.def : R.atk;
    adrAnggota enemy = nullptr;
    adrAnggota m = enemies->first;
    while (m != nullptr) {
        if (m->alive && m->pos == actor->pos) {
            enemy = m;
            break;
        }
        m = m->next;
    }
    if (enemy == nullptr) return;

    int chance = 50;
    if (actor->agent->info.role == DUELIST) chance = chance + 15;
    if (enemy->agent->info.role == SENTINEL) chance = chance - 15;
    if (actor->agent->info.role == INITIATOR || actor->agent->info.role == CONTROLLER) {
        chance = chance + 5;
    }

    cout << "  [DUEL!] " << actor->agent->info.name << " bertemu "
         << enemy->agent->info.name << " di " << actor->pos->info.name << "! ";

    int roll = angkaAcak(1, 100);
    adrAnggota winner = (roll <= chance) ? actor : enemy;
    adrAnggota loser  = (winner == actor) ? enemy : actor;

    loser->alive = false;
    winner->roundKills = winner->roundKills + 1;
    cout << winner->agent->info.name << " memenangkan duel!" << endl;

    if (loser->hasSpike && !R.planted) {
        loser->hasSpike = false;
        R.spikePos = loser->pos;
        cout << "  [SPIKE] Spike terjatuh di " << R.spikePos->info.name << "!" << endl;
    }
}

void cekAmbilSpike(Ronde &R, adrAnggota a, bool isAtk) {
    if (isAtk && a->alive && !R.planted && R.spikePos != nullptr && a->pos == R.spikePos) {
        a->hasSpike = true;
        R.spikePos = nullptr;
        cout << "  [SPIKE] " << a->agent->info.name << " mengambil kembali Spike!" << endl;
    }
}

bool aksiBot(Ronde &R, Graph &G, adrAnggota bot, bool isAtk) {
    if (isAtk) {
        if (bot->hasSpike && bot->pos->info.type == SITE && !R.planted) {
            R.planted = true;
            bot->hasSpike = false;
            R.spikePos = bot->pos;
            R.spikeTimer = SPIKE_TIME;
            cout << "[BOT ATK] " << bot->agent->info.name << " menanam SPIKE di "
                 << bot->pos->info.name << "! (Timer: " << R.spikeTimer << " giliran)" << endl;
            return false;
        }
        adrVertex target = (!R.planted && R.spikePos != nullptr)
                           ? R.spikePos
                           : cariSiteTerdekat(G, bot->pos);
        adrVertex nextV = langkahPertamaMenuju(G, bot->pos, target);
        if (nextV != nullptr) {
            insertFirstBantu(bot->steps, allocateBantu(bot->pos, 0));
            bot->pos = nextV;
            cout << "[BOT ATK] " << bot->agent->info.name << " bergerak ke " << nextV->info.name << "." << endl;
        } else {
            cout << "[BOT ATK] " << bot->agent->info.name << " berjaga di " << bot->pos->info.name << "." << endl;
        }
    } else {
        if (R.planted && bot->pos == R.spikePos) {
            cout << "[BOT DEF] " << bot->agent->info.name << " menjinakkan (DEFUSE) Spike di "
                 << bot->pos->info.name << "!" << endl;
            return true;
        }
        adrVertex target = R.planted ? R.spikePos : cariSiteTerdekat(G, bot->pos);
        if (!R.planted && bot->pos->info.type == SITE) {
            cout << "[BOT DEF] " << bot->agent->info.name << " menjaga " << bot->pos->info.name << "." << endl;
        } else {
            adrVertex nextV = langkahPertamaMenuju(G, bot->pos, target);
            if (nextV != nullptr) {
                insertFirstBantu(bot->steps, allocateBantu(bot->pos, 0));
                bot->pos = nextV;
                cout << "[BOT DEF] " << bot->agent->info.name << " rotasi ke " << nextV->info.name << "." << endl;
            } else {
                cout << "[BOT DEF] " << bot->agent->info.name << " bertahan di " << bot->pos->info.name << "." << endl;
            }
        }
    }
    return false;
}

void tampilInfoTaktis(Graph &G, ListArea LAr, Ronde &R, adrAnggota a, ListTim *myTeam) {
    cout << endl << "--- INFO TAKTIS (GRATIS) ---" << endl;
    cout << "[Status Tim per Area (MLL)]:" << endl;
    adrArea A = LAr.first;
    while (A != nullptr) {
        cout << "  * " << A->name << ": ";
        bool found = false;
        adrAnggota m = myTeam->first;
        while (m != nullptr) {
            if (m->alive && m->pos->area == A) {
                cout << m->agent->info.name << "(" << m->pos->info.name << ") ";
                found = true;
            }
            m = m->next;
        }
        if (R.spikePos != nullptr && R.spikePos->area == A) {
            cout << "[SPIKE di " << R.spikePos->info.name << "]";
            found = true;
        }
        if (!found) cout << "-";
        cout << endl;
        A = A->next;
    }

    adrVertex target = (R.planted && R.spikePos != nullptr)
                       ? R.spikePos
                       : cariSiteTerdekat(G, a->pos);
    if (target != nullptr) {
        int w = dijkstra(G, a->pos, target);
        cout << "[Rekomendasi Dijkstra ke " << target->info.name << " (" << w << "d)]: ";
        ListBantu path = susunRute(target);
        printRuteBantu(path);
        clearBantu(path);
    }

    cout << "[Riwayat Langkah Mundur (SLL)]: ";
    if (isEmptyBantu(a->steps)) {
        cout << "(belum melangkah)" << endl;
    } else {
        printRuteBantu(a->steps);
    }
}

bool aksiPemain(Ronde &R, Graph &G, ListArea LAr, adrAnggota a, bool isAtk) {
    while (true) {
        cout << endl << "----------------------------------------------------" << endl;
        cout << "GILIRAN #" << (R.turn + 1) << " | Spike: ";
        if (R.planted) {
            cout << "TERTANAM di " << R.spikePos->info.name << " (" << R.spikeTimer << " giliran lagi)";
        } else if (R.spikePos != nullptr) {
            cout << "JATUH di " << R.spikePos->info.name;
        } else {
            cout << "Belum ditanam";
        }
        cout << endl << "[" << (isAtk ? "ATTACKER" : "DEFENDER") << "] "
             << a->agent->info.name << " (" << namaRoleAgent(a->agent->info.role) << ")"
             << (a->hasSpike ? " [MEMBAWA SPIKE]" : "")
             << " di " << a->pos->info.name
             << " (Area: " << (a->pos->area != nullptr ? a->pos->area->name : "-") << ")" << endl;

        cout << "Jalur keluar: ";
        int idx = 1;
        adrEdge e = a->pos->firstEdge;
        while (e != nullptr) {
            cout << "[" << idx << "] " << e->dest->info.name << " (" << e->time << "d)  ";
            idx = idx + 1;
            e = e->next;
        }
        cout << endl << "----------------------------------------------------" << endl;
        cout << "1. Bergerak ke tetangga     4. Info Taktis & Rute (Gratis)" << endl;
        cout << "2. Mundur 1 langkah (SLL)   5. Diam" << endl;
        cout << "3. Plant / Defuse Spike     0. Menyerah" << endl;

        int choice = bacaInt("Pilih aksi (0-5): ", 0, 5);
        if (choice == 4) {
            tampilInfoTaktis(G, LAr, R, a, isAtk ? R.atk : R.def);
            continue;
        }
        if (choice == 0) {
            if (konfirmasi("Yakin ingin menyerah?")) {
                R.gaveUp = true;
                R.gaveUpSide = isAtk ? ATTACKER : DEFENDER;
                return false;
            }
            continue;
        }
        if (choice == 5) {
            cout << "  -> " << a->agent->info.name << " memilih berdiam." << endl;
            return false;
        }
        if (choice == 1) {
            int deg = outDegree(a->pos);
            if (deg == 0) {
                cout << "[!] Lokasi buntu, tidak ada jalur keluar." << endl;
                continue;
            }
            cout << "Nomor jalur tujuan (1-" << deg << ")";
            int edgeIdx = bacaInt(": ", 1, deg);
            adrEdge edge = a->pos->firstEdge;
            int k = 1;
            while (k < edgeIdx) {
                edge = edge->next;
                k = k + 1;
            }
            insertFirstBantu(a->steps, allocateBantu(a->pos, 0));
            a->pos = edge->dest;
            cout << "  -> " << a->agent->info.name << " bergerak ke " << a->pos->info.name << "." << endl;
            return false;
        }
        if (choice == 2) {
            if (isEmptyBantu(a->steps)) {
                cout << "[!] Riwayat langkah kosong, belum bisa mundur." << endl;
                continue;
            }
            adrVertex prevLoc = a->steps.first->loc;
            if (findEdge(a->pos, prevLoc) == nullptr) {
                cout << "[!] Tidak ada jalur balik ke " << prevLoc->info.name << " (jalur satu arah!)." << endl;
                continue;
            }
            adrBantu popNode = nullptr;
            deleteFirstBantu(a->steps, popNode);
            popNode = nullptr;
            a->pos = prevLoc;
            cout << "  -> " << a->agent->info.name << " mundur kembali ke " << a->pos->info.name << "." << endl;
            return false;
        }
        if (choice == 3) {
            if (isAtk) {
                if (!a->hasSpike) {
                    cout << "[!] Agent ini tidak membawa Spike." << endl;
                    continue;
                }
                if (a->pos->info.type != SITE) {
                    cout << "[!] Plant Spike hanya bisa dilakukan di lokasi bertipe Site." << endl;
                    continue;
                }
                R.planted = true;
                a->hasSpike = false;
                R.spikePos = a->pos;
                R.spikeTimer = SPIKE_TIME;
                cout << "  -> [SPIKE PLANTED!] " << a->agent->info.name << " menanam Spike di "
                     << a->pos->info.name << "! Timer: " << R.spikeTimer << " giliran." << endl;
                return false;
            } else {
                if (!R.planted || a->pos != R.spikePos) {
                    cout << "[!] Defuse hanya bisa dilakukan di lokasi tempat Spike ditanam." << endl;
                    continue;
                }
                cout << "  -> [SPIKE DEFUSED!] " << a->agent->info.name << " berhasil menjinakkan Spike!" << endl;
                return true;
            }
        }
    }
}

void mulaiRonde(adrAkun player, ListAgent LP, ListArea LAr, Graph &G) {
    if (player->team.size == 0) {
        cout << "[!] Tim Saya masih kosong! Silakan susun tim dulu di menu Tim Saya." << endl;
        return;
    }
    if (!validasiMap(G, false)) {
        cout << "[!] Map belum siap/valid, hubungi Admin." << endl;
        return;
    }

    cout << endl << "=== PERSIAPAN RONDE VALORANT ===" << endl;
    cout << "1. Bermain sebagai Attacker (Tanam & kawal Spike)" << endl;
    cout << "2. Bermain sebagai Defender (Jaga Site & Defuse Spike)" << endl;
    int sideChoice = bacaInt("Pilih sisi (1-2): ", 1, 2);
    int playerSide = (sideChoice == 1) ? ATTACKER : DEFENDER;

    ListTim botTeam;
    buatTimBot(botTeam, LP, player->team.size);

    Ronde R;
    R.atk = (playerSide == ATTACKER) ? &player->team : &botTeam;
    R.def = (playerSide == DEFENDER) ? &player->team : &botTeam;
    R.lastAtk = nullptr;
    R.lastDef = nullptr;
    R.atkTurn = true;
    R.turn = 0;
    R.planted = false;
    R.spikePos = nullptr;
    R.spikeTimer = 0;
    R.gaveUp = false;
    R.gaveUpSide = -1;

    siapkanTimRonde(*R.atk, findSpawn(G, SPAWN_ATK));
    siapkanTimRonde(*R.def, findSpawn(G, SPAWN_DEF));
    if (R.atk->first != nullptr) {
        R.atk->first->hasSpike = true;
    }

    cout << endl << "Lawan (DLL Bot Sementara): ";
    adrAnggota b = botTeam.first;
    while (b != nullptr) {
        cout << b->agent->info.name << (b->next != nullptr ? ", " : "\n");
        b = b->next;
    }

    int winSide = -1;
    string endReason = "";

    while (true) {
        ListTim *curTeam = R.atkTurn ? R.atk : R.def;
        adrAnggota &last = R.atkTurn ? R.lastAtk : R.lastDef;
        adrAnggota curr = anggotaHidupBerikut(*curTeam, last);

        if (curr != nullptr) {
            last = curr;
            bool playerTurn = (R.atkTurn && playerSide == ATTACKER) ||
                              (!R.atkTurn && playerSide == DEFENDER);

            bool defused = false;
            if (playerTurn) {
                defused = aksiPemain(R, G, LAr, curr, R.atkTurn);
            } else {
                defused = aksiBot(R, G, curr, R.atkTurn);
            }

            if (R.gaveUp) {
                winSide = (R.gaveUpSide == ATTACKER) ? DEFENDER : ATTACKER;
                endReason = "Menyerah";
                break;
            }
            if (defused) {
                winSide = DEFENDER;
                endReason = "Spike di-defuse";
                break;
            }

            cekAmbilSpike(R, curr, R.atkTurn);
            cekDuelOtomatis(R, curr, R.atkTurn);
        }

        R.turn = R.turn + 1;
        if (R.planted) {
            R.spikeTimer = R.spikeTimer - 1;
            if (R.spikeTimer <= 0) {
                winSide = ATTACKER;
                endReason = "Spike meledak";
                break;
            }
        }

        if (hitungHidup(*R.def) == 0) {
            winSide = ATTACKER;
            endReason = "Eliminasi Defender";
            break;
        }
        if (hitungHidup(*R.atk) == 0 && !R.planted) {
            winSide = DEFENDER;
            endReason = "Eliminasi Attacker";
            break;
        }
        if (!R.planted && R.turn >= MAX_TURN) {
            winSide = DEFENDER;
            endReason = "Waktu habis";
            break;
        }

        R.atkTurn = !R.atkTurn;
    }

    int totalKills = 0, totalDeaths = 0;
    string mvpName = "-";
    int mvpKills = -1;

    adrAnggota p = player->team.first;
    while (p != nullptr) {
        totalKills = totalKills + p->roundKills;
        p->kills = p->kills + p->roundKills;
        if (!p->alive) {
            totalDeaths = totalDeaths + 1;
            p->deaths = p->deaths + 1;
        }
        if (p->roundKills > mvpKills) {
            mvpKills = p->roundKills;
            mvpName = p->agent->info.name;
        }
        clearBantu(p->steps);
        p = p->next;
    }
    b = botTeam.first;
    while (b != nullptr) {
        if (b->roundKills > mvpKills) {
            mvpKills = b->roundKills;
            mvpName = b->agent->info.name + " (Bot)";
        }
        b = b->next;
    }

    bool playerWon = (winSide == playerSide);
    player->info.played = player->info.played + 1;
    if (playerWon) {
        player->info.wins = player->info.wins + 1;
    } else {
        player->info.losses = player->info.losses + 1;
    }
    player->info.kills = player->info.kills + totalKills;
    player->info.deaths = player->info.deaths + totalDeaths;

    Pertandingan match;
    match.id = player->nextId;
    player->nextId = player->nextId + 1;
    match.side = playerSide;
    match.win = playerWon;
    match.reason = endReason;
    match.turns = R.turn;
    match.kills = totalKills;
    match.deaths = totalDeaths;
    match.mvp = mvpName;
    insertLastRiwayat(player->history, allocateRiwayat(match));

    cout << endl << "============================================" << endl;
    cout << "              HASIL AKHIR RONDE             " << endl;
    cout << "============================================" << endl;
    cout << "Status   : " << (playerWon ? "VICTORY (MENANG!)" : "DEFEAT (KALAH)") << endl;
    cout << "Alasan   : " << endReason << " (" << R.turn << " giliran)" << endl;
    cout << "K/D Tim  : " << totalKills << " Kills / " << totalDeaths << " Deaths" << endl;
    cout << "MVP      : " << mvpName << endl;
    cout << "============================================" << endl;

    clearTim(botTeam);
}

// 4. Console Menus (Admin & Player)
void menuKelolaMap(Graph &G, ListArea &LAr) {
    while (true) {
        cout << endl << "--- KELOLA MAP (GRAPH) ---" << endl;
        cout << "1. Tampilkan Map (Adjacency List)" << endl;
        cout << "2. Tambah Lokasi (+ Area MLL)" << endl;
        cout << "3. Hapus Lokasi" << endl;
        cout << "4. Tambah Jalur" << endl;
        cout << "5. Hapus Jalur" << endl;
        cout << "6. Validasi Map (BFS)" << endl;
        cout << "0. Kembali" << endl;
        int choice = bacaInt("Pilih (0-6): ", 0, 6);
        if (choice == 0) break;
        if (choice == 1) {
            printGraph(G);
        } else if (choice == 2) {
            if (LAr.first == nullptr) {
                cout << "[!] Buat Area terlebih dahulu." << endl;
                continue;
            }
            string name = bacaBaris("Nama lokasi baru: ");
            if (findVertex(G, name) != nullptr) {
                cout << "[!] Nama lokasi sudah ada." << endl;
                continue;
            }
            cout << "Tipe: 0=Umum, 1=Spawn Attacker, 2=Spawn Defender, 3=Site" << endl;
            int type = bacaInt("Pilih tipe (0-3): ", 0, 3);
            printAreaLengkap(LAr);
            string areaName = bacaBaris("Masukkan nama Area tujuan: ");
            adrArea ar = findArea(LAr, areaName);
            if (ar == nullptr) {
                cout << "[!] Area tidak ditemukan." << endl;
                continue;
            }
            adrVertex v = allocateVertex(name, type);
            insertLastVertex(G, v);
            tambahLokasiKeArea(ar, v);
            cout << "[OK] Lokasi ditambahkan ke Graph dan Area " << ar->name << "." << endl;
        } else if (choice == 3) {
            string name = bacaBaris("Nama lokasi yang dihapus: ");
            adrVertex v = findVertex(G, name);
            if (v == nullptr) {
                cout << "[!] Lokasi tidak ditemukan." << endl;
                continue;
            }
            hapusLokasi(G, v);
            cout << "[OK] Lokasi beserta jalur terkait berhasil dihapus." << endl;
            if (!validasiMap(G, false)) {
                cout << "[PERINGATAN] Map saat ini menjadi tidak valid!" << endl;
            }
        } else if (choice == 4) {
            string src = bacaBaris("Lokasi asal: ");
            string dst = bacaBaris("Lokasi tujuan: ");
            int time = bacaInt("Waktu tempuh (detik, 1-99): ", 1, 99);
            bool twoWay = konfirmasi("Jalur dua arah?");
            if (tambahJalur(G, src, dst, time, twoWay)) {
                cout << "[OK] Jalur berhasil ditambahkan." << endl;
            }
        } else if (choice == 5) {
            string src = bacaBaris("Lokasi asal: ");
            string dst = bacaBaris("Lokasi tujuan: ");
            bool twoWay = konfirmasi("Hapus arah sebaliknya juga?");
            if (hapusJalur(G, src, dst, twoWay)) {
                cout << "[OK] Jalur berhasil dihapus." << endl;
            } else {
                cout << "[!] Jalur tidak ditemukan." << endl;
            }
        } else if (choice == 6) {
            validasiMap(G, true);
        }
    }
}

void menuKelolaArea(ListArea &LAr, Graph &G) {
    while (true) {
        cout << endl << "--- KELOLA AREA (MLL 1-ke-N) ---" << endl;
        cout << "1. Tampilkan Semua Area & Lokasinya" << endl;
        cout << "2. Tambah Area Baru" << endl;
        cout << "3. Hapus Area Kosong" << endl;
        cout << "4. Pindahkan Lokasi ke Area Lain" << endl;
        cout << "5. Cari Area dari Nama Lokasi (O(1))" << endl;
        cout << "0. Kembali" << endl;
        int choice = bacaInt("Pilih (0-5): ", 0, 5);
        if (choice == 0) break;
        if (choice == 1) {
            printAreaLengkap(LAr);
        } else if (choice == 2) {
            string name = bacaBaris("Nama area baru: ");
            if (findArea(LAr, name) != nullptr) {
                cout << "[!] Area sudah ada." << endl;
            } else {
                insertLastArea(LAr, allocateArea(name));
                cout << "[OK] Area ditambahkan." << endl;
            }
        } else if (choice == 3) {
            string name = bacaBaris("Nama area yang dihapus: ");
            adrArea A = findArea(LAr, name);
            if (A == nullptr) {
                cout << "[!] Area tidak ditemukan." << endl;
            } else if (hapusAreaKosong(LAr, A)) {
                cout << "[OK] Area dihapus." << endl;
            }
        } else if (choice == 4) {
            string locName = bacaBaris("Nama lokasi yang dipindah: ");
            adrVertex v = findVertex(G, locName);
            if (v == nullptr) {
                cout << "[!] Lokasi tidak ditemukan." << endl;
                continue;
            }
            string dstArea = bacaBaris("Nama area tujuan: ");
            adrArea A = findArea(LAr, dstArea);
            if (A == nullptr) {
                cout << "[!] Area tujuan tidak ditemukan." << endl;
                continue;
            }
            if (pindahLokasiArea(v, A)) {
                cout << "[OK] Lokasi dipindahkan ke " << A->name << "." << endl;
            }
        } else if (choice == 5) {
            string locName = bacaBaris("Nama lokasi: ");
            adrArea A = cariAreaDariLokasi(G, locName);
            if (A == nullptr) {
                cout << "[!] Lokasi tidak ditemukan." << endl;
            } else {
                cout << "  -> Lokasi berada di Area: " << A->name << endl;
            }
        }
    }
}

void menuKelolaAgent(ListAgent &LP, ListAkun &LA) {
    while (true) {
        cout << endl << "--- KELOLA AGENT POOL (DLL) ---" << endl;
        cout << "1. Tampilkan Agent Maju & Mundur" << endl;
        cout << "2. Tambah Agent Baru" << endl;
        cout << "3. Hapus Agent" << endl;
        cout << "4. Urutkan Agent berdasarkan Nama (Bubble Sort Node)" << endl;
        cout << "0. Kembali" << endl;
        int choice = bacaInt("Pilih (0-4): ", 0, 4);
        if (choice == 0) break;
        if (choice == 1) {
            printAgentMaju(LP);
            printAgentMundur(LP);
        } else if (choice == 2) {
            string name = bacaBaris("Nama agent baru: ");
            if (findAgent(LP, name) != nullptr) {
                cout << "[!] Agent sudah ada." << endl;
                continue;
            }
            cout << "Role: 0=Duelist, 1=Controller, 2=Initiator, 3=Sentinel" << endl;
            int role = bacaInt("Pilih role (0-3): ", 0, 3);
            cout << "Posisi sisip: 1=Depan (First), 2=Belakang (Last), 3=Setelah Agent tertentu" << endl;
            int pos = bacaInt("Pilih posisi (1-3): ", 1, 3);
            if (pos == 1) {
                insertFirstAgent(LP, allocateAgent(name, role));
            } else if (pos == 2) {
                insertLastAgent(LP, allocateAgent(name, role));
            } else {
                string afterName = bacaBaris("Sisipkan setelah agent: ");
                adrAgent prec = findAgent(LP, afterName);
                if (prec == nullptr) {
                    cout << "[!] Agent patokan tidak ditemukan." << endl;
                    continue;
                }
                insertAfterAgent(LP, prec, allocateAgent(name, role));
            }
            cout << "[OK] Agent ditambahkan." << endl;
        } else if (choice == 3) {
            string name = bacaBaris("Nama agent yang dihapus: ");
            adrAgent ag = findAgent(LP, name);
            if (ag == nullptr) {
                cout << "[!] Agent tidak ditemukan." << endl;
                continue;
            }
            int usedBy = hitungPemakaiAgent(LA, ag);
            if (usedBy > 0) {
                cout << "[INFO] " << ag->info.name << " dipakai di " << usedBy << " tim." << endl;
                if (!konfirmasi("Tetap hapus dari semua tim dan pool?")) continue;
            }
            hapusAgentAman(LP, LA, ag);
            cout << "[OK] Agent berhasil dihapus dengan aman." << endl;
        } else if (choice == 4) {
            bool asc = (bacaInt("Urutan (1=Menaik A-Z, 2=Menurun Z-A): ", 1, 2) == 1);
            bubbleSortAgent(LP, asc);
            cout << "[OK] Agent pool berhasil diurutkan." << endl;
            printAgentMaju(LP);
        }
    }
}

void menuKelolaAkun(ListAkun &LA, adrAkun curr) {
    while (true) {
        cout << endl << "--- KELOLA AKUN (SLL) ---" << endl;
        cout << "1. Tampilkan Semua Akun" << endl;
        cout << "2. Tambah Akun Admin" << endl;
        cout << "3. Hapus Akun" << endl;
        cout << "4. Cari Detail Akun" << endl;
        cout << "0. Kembali" << endl;
        int choice = bacaInt("Pilih (0-4): ", 0, 4);
        if (choice == 0) break;
        if (choice == 1) {
            printAkun(LA);
        } else if (choice == 2) {
            string u = bacaBaris("Username Admin baru: ");
            if (!validasiUsernameBaru(LA, u)) continue;
            string p = bacaBaris("Password (min 6 karakter): ");
            if (panjangString(p) < 6) {
                cout << "[!] Password minimal 6 karakter." << endl;
                continue;
            }
            insertLastAkun(LA, allocateAkun(u, p, ADMIN));
            cout << "[OK] Akun Admin berhasil ditambahkan." << endl;
        } else if (choice == 3) {
            string u = bacaBaris("Username yang dihapus: ");
            if (hapusAkun(LA, findAkun(LA, u), curr)) {
                cout << "[OK] Akun berhasil dihapus." << endl;
            }
        } else if (choice == 4) {
            string u = bacaBaris("Username yang dicari: ");
            adrAkun q = findAkun(LA, u);
            if (q == nullptr) {
                cout << "[!] Akun tidak ditemukan." << endl;
            } else {
                cout << "Username : " << q->info.username << " ("
                     << (q->info.role == ADMIN ? "Admin" : "Pemain") << ")" << endl;
                cout << "Statistik: Main " << q->info.played << ", Menang " << q->info.wins
                     << ", Kalah " << q->info.losses << endl;
                printTimMaju(q->team);
            }
        }
    }
}

void menuNavigasi(Graph &G) {
    while (true) {
        cout << endl << "--- NAVIGASI & RUTE MAP (GRAPH + SLL BANTU) ---" << endl;
        cout << "1. Rute Tercepat (Dijkstra)" << endl;
        cout << "2. Rute Langkah Tersedikit (BFS)" << endl;
        cout << "3. Tampilkan Daftar Lokasi Map" << endl;
        cout << "0. Kembali" << endl;
        int choice = bacaInt("Pilih (0-3): ", 0, 3);
        if (choice == 0) break;
        if (choice == 3) {
            printGraph(G);
            continue;
        }

        string srcName = bacaBaris("Lokasi asal: ");
        string dstName = bacaBaris("Lokasi tujuan: ");
        adrVertex u = findVertex(G, srcName);
        adrVertex v = findVertex(G, dstName);
        if (u == nullptr || v == nullptr) {
            cout << "[!] Lokasi asal atau tujuan tidak ditemukan." << endl;
            continue;
        }
        if (choice == 1) {
            int total = dijkstra(G, u, v);
            if (total >= INF) {
                cout << "[!] Tidak ada rute dari " << u->info.name << " ke " << v->info.name << "." << endl;
            } else {
                ListBantu path = susunRute(v);
                cout << "Rute Tercepat (" << total << " detik): ";
                printRuteBantu(path);
                clearBantu(path);
            }
        } else if (choice == 2) {
            int steps = 0;
            if (!bfsRute(G, u, v, steps)) {
                cout << "[!] Tidak ada rute." << endl;
            } else {
                ListBantu path = susunRute(v);
                cout << "Rute BFS (" << steps << " langkah): ";
                printRuteBantu(path);
                clearBantu(path);
            }
        }
    }
}

void menuTimSaya(adrAkun player, ListAgent LP) {
    while (true) {
        cout << endl << "--- TIM SAYA (" << player->team.size << "/" << MAX_TEAM << " AGENT - DLL) ---" << endl;
        cout << "1. Tampilkan Tim (Maju & Mundur)" << endl;
        cout << "2. Tambah Anggota dari Agent Pool" << endl;
        cout << "3. Hapus Anggota" << endl;
        cout << "4. Tukar Urutan Dua Anggota (Sambung Pointer)" << endl;
        cout << "5. Urutkan Tim (Insertion Sort Pointer)" << endl;
        cout << "0. Kembali" << endl;
        int choice = bacaInt("Pilih (0-5): ", 0, 5);
        if (choice == 0) break;
        if (choice == 1) {
            printTimMaju(player->team);
            printTimMundur(player->team);
        } else if (choice == 2) {
            if (player->team.size >= MAX_TEAM) {
                cout << "[!] Tim sudah penuh (maks 5)." << endl;
                continue;
            }
            printAgentMaju(LP);
            string name = bacaBaris("Nama agent yang dipilih: ");
            adrAgent ag = findAgent(LP, name);
            if (ag == nullptr) {
                cout << "[!] Agent tidak ada di pool." << endl;
                continue;
            }
            if (findAnggota(player->team, ag->info.name) != nullptr) {
                cout << "[!] Agent tersebut sudah ada di Tim Saya." << endl;
                continue;
            }
            insertLastAnggota(player->team, allocateAnggota(ag));
            cout << "[OK] " << ag->info.name << " masuk ke Tim Saya." << endl;
        } else if (choice == 3) {
            string name = bacaBaris("Nama agent yang dihapus dari tim: ");
            adrAnggota m = findAnggota(player->team, name);
            if (m == nullptr) {
                cout << "[!] Agent tidak ada di tim." << endl;
            } else {
                adrAnggota del = nullptr;
                if (m == player->team.first) {
                    deleteFirstAnggota(player->team, del);
                } else if (m == player->team.last) {
                    deleteLastAnggota(player->team, del);
                } else {
                    deleteAfterAnggota(player->team, m->prev, del);
                }
                if (del != nullptr) {
                    clearBantu(del->steps);
                    del->agent = nullptr;
                    del = nullptr;
                }
                cout << "[OK] Anggota dihapus dari tim." << endl;
            }
        } else if (choice == 4) {
            printTimMaju(player->team);
            string n1 = bacaBaris("Nama anggota pertama: ");
            string n2 = bacaBaris("Nama anggota kedua: ");
            adrAnggota a = findAnggota(player->team, n1);
            adrAnggota b = findAnggota(player->team, n2);
            if (a == nullptr || b == nullptr || a == b) {
                cout << "[!] Pilihan anggota tidak valid." << endl;
            } else {
                tukarAnggota(player->team, a, b);
                cout << "[OK] Urutan berhasil ditukar." << endl;
                printTimMaju(player->team);
            }
        } else if (choice == 5) {
            bool byKills = (bacaInt("Kunci urut (1=Nama, 2=Kills): ", 1, 2) == 2);
            bool asc     = (bacaInt("Arah urut (1=Menaik, 2=Menurun): ", 1, 2) == 1);
            insertionSortTim(player->team, byKills, asc);
            cout << "[OK] Tim berhasil diurutkan." << endl;
            printTimMaju(player->team);
        }
    }
}

void dashboardAdmin(ListAkun &LA, adrAkun curr, ListAgent &LP, ListArea &LAr, Graph &G) {
    while (true) {
        cout << endl << "============================================" << endl;
        cout << " DASHBOARD ADMIN [" << curr->info.username << "]" << endl;
        cout << "============================================" << endl;
        cout << "1. Kelola Map (Graph)" << endl;
        cout << "2. Kelola Area (MLL)" << endl;
        cout << "3. Kelola Agent Pool (DLL)" << endl;
        cout << "4. Kelola Akun (SLL)" << endl;
        cout << "0. Logout" << endl;
        int choice = bacaInt("Pilih menu (0-4): ", 0, 4);
        if (choice == 0) break;
        if (choice == 1) menuKelolaMap(G, LAr);
        else if (choice == 2) menuKelolaArea(LAr, G);
        else if (choice == 3) menuKelolaAgent(LP, LA);
        else if (choice == 4) menuKelolaAkun(LA, curr);
    }
}

void dashboardPemain(ListAkun &LA, adrAkun curr, ListAgent &LP, ListArea &LAr, Graph &G) {
    while (true) {
        int wr = (curr->info.played > 0) ? (curr->info.wins * 100 / curr->info.played) : 0;
        cout << endl << "============================================" << endl;
        cout << " DASHBOARD PEMAIN [" << curr->info.username << "]" << endl;
        cout << " Main: " << curr->info.played << " | Menang: " << curr->info.wins
             << " | Kalah: " << curr->info.losses << " | WR: " << wr << "%" << endl;
        cout << "============================================" << endl;
        if (curr->team.size == 0) {
            cout << " [INFO] Tim kamu masih kosong. Susun tim di menu 3!" << endl;
        }
        cout << "1. Lihat Map & Pembagian Area (Graph + MLL)" << endl;
        cout << "2. Navigasi & Rute Tercepat (Dijkstra & BFS)" << endl;
        cout << "3. Tim Saya (" << curr->team.size << "/" << MAX_TEAM << " agent - DLL)" << endl;
        cout << "4. Main Simulasi Ronde (vs Bot)" << endl;
        cout << "5. Riwayat Pertandingan (DLL)" << endl;
        cout << "6. Leaderboard Pemain (SLL)" << endl;
        cout << "0. Logout" << endl;
        int choice = bacaInt("Pilih menu (0-6): ", 0, 6);
        if (choice == 0) break;
        if (choice == 1) {
            printGraph(G);
            cout << endl;
            printAreaLengkap(LAr);
        } else if (choice == 2) {
            menuNavigasi(G);
        } else if (choice == 3) {
            menuTimSaya(curr, LP);
        } else if (choice == 4) {
            mulaiRonde(curr, LP, LAr, G);
        } else if (choice == 5) {
            printRiwayatTerbaru(curr->history);
            if (curr->history.first != nullptr && konfirmasi("Ingin menghapus salah satu nomor riwayat?")) {
                int id = bacaInt("Nomor pertandingan yang dihapus: ", 1, 9999);
                if (hapusRiwayatNomor(curr->history, id)) {
                    cout << "[OK] Riwayat dihapus." << endl;
                } else {
                    cout << "[!] Nomor tidak ditemukan." << endl;
                }
            }
        } else if (choice == 6) {
            tampilLeaderboard(LA, curr);
        }
    }
}

void jalankanMenuUtama(ListAkun &LA, ListAgent &LP, ListArea &LAr, Graph &G) {
    while (true) {
        cout << endl << "============================================" << endl;
        cout << "     VALORANT : MAP & SITE NAVIGATION       " << endl;
        cout << "============================================" << endl;
        cout << "1. Login" << endl;
        cout << "2. Registrasi Pemain" << endl;
        cout << "0. Keluar" << endl;
        cout << "--------------------------------------------" << endl;
        int choice = bacaInt("Pilih menu (0-2): ", 0, 2);
        if (choice == 0 || cin.eof()) {
            hapusSemuaData(LA, LP, LAr, G);
            cout << "Seluruh struktur data dikosongkan. Sampai jumpa!" << endl;
            break;
        }
        if (choice == 1) {
            adrAkun loggedIn = nullptr;
            int tries = 1;
            while (tries <= 3) {
                cout << endl << "--- LOGIN (Percobaan " << tries << "/3) ---" << endl;
                string u = bacaBaris("Username: ");
                string p = bacaBaris("Password: ");
                loggedIn = autentikasi(LA, u, p);
                if (loggedIn != nullptr) break;
                cout << "[!] Username atau password salah." << endl;
                tries = tries + 1;
            }
            if (loggedIn == nullptr) {
                cout << "[!] Gagal login 3 kali. Kembali ke Menu Awal." << endl;
            } else {
                cout << "Selamat datang, " << loggedIn->info.username << "!" << endl;
                if (loggedIn->info.role == ADMIN) {
                    dashboardAdmin(LA, loggedIn, LP, LAr, G);
                } else {
                    dashboardPemain(LA, loggedIn, LP, LAr, G);
                }
            }
        } else if (choice == 2) {
            cout << endl << "--- REGISTRASI PEMAIN BARU ---" << endl;
            string u = bacaBaris("Username (3-15 alfanumerik): ");
            if (!validasiUsernameBaru(LA, u)) continue;
            string p1 = bacaBaris("Password (min 6 karakter): ");
            if (panjangString(p1) < 6) {
                cout << "[!] Password minimal 6 karakter." << endl;
                continue;
            }
            string p2 = bacaBaris("Konfirmasi Password: ");
            if (p1 != p2) {
                cout << "[!] Konfirmasi password tidak cocok." << endl;
                continue;
            }
            insertLastAkun(LA, allocateAkun(u, p1, PLAYER));
            cout << "[OK] Registrasi berhasil! Silakan login." << endl;
        }
    }
}
