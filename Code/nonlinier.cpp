#include "../header/valorant.h"

// 1. Multi Linked List (1-to-N): Area (Parent) -> Location (Child)
void createListArea(ListArea &LA) {
    LA.first = nullptr;
    LA.last = nullptr;
}

adrArea allocateArea(string name) {
    adrArea A = new elmArea;
    A->name = name;
    A->child.first = nullptr;
    A->child.last = nullptr;
    A->next = nullptr;
    A->prev = nullptr;
    return A;
}

adrLokArea allocateChild(adrVertex v) {
    adrLokArea c = new elmLokArea;
    c->loc = v;
    c->next = nullptr;
    c->prev = nullptr;
    return c;
}

void insertLastArea(ListArea &LA, adrArea A) {
    if (A == nullptr) return;
    if (LA.first == nullptr) {
        LA.first = A;
        LA.last = A;
        A->next = nullptr;
        A->prev = nullptr;
    } else {
        A->prev = LA.last;
        A->next = nullptr;
        LA.last->next = A;
        LA.last = A;
    }
}

void deleteFirstArea(ListArea &LA, adrArea &p) {
    if (LA.first == nullptr) {
        p = nullptr;
    } else if (LA.first == LA.last) {
        p = LA.first;
        LA.first = nullptr;
        LA.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p = LA.first;
        LA.first = p->next;
        LA.first->prev = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

void deleteLastArea(ListArea &LA, adrArea &p) {
    if (LA.first == nullptr) {
        p = nullptr;
    } else if (LA.first == LA.last) {
        p = LA.last;
        LA.first = nullptr;
        LA.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p = LA.last;
        LA.last = p->prev;
        LA.last->next = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

void deleteAfterArea(ListArea &LA, adrArea prec, adrArea &p) {
    if (prec == nullptr || prec->next == nullptr) {
        p = nullptr;
    } else if (prec->next == LA.last) {
        deleteLastArea(LA, p);
    } else {
        p = prec->next;
        prec->next = p->next;
        p->next->prev = prec;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

void insertLastChild(ListLokArea &LC, adrLokArea c) {
    if (c == nullptr) return;
    if (LC.first == nullptr) {
        LC.first = c;
        LC.last = c;
        c->next = nullptr;
        c->prev = nullptr;
    } else {
        c->prev = LC.last;
        c->next = nullptr;
        LC.last->next = c;
        LC.last = c;
    }
}

void deleteFirstChild(ListLokArea &LC, adrLokArea &p) {
    if (LC.first == nullptr) {
        p = nullptr;
    } else if (LC.first == LC.last) {
        p = LC.first;
        LC.first = nullptr;
        LC.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p = LC.first;
        LC.first = p->next;
        LC.first->prev = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

void deleteLastChild(ListLokArea &LC, adrLokArea &p) {
    if (LC.first == nullptr) {
        p = nullptr;
    } else if (LC.first == LC.last) {
        p = LC.last;
        LC.first = nullptr;
        LC.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p = LC.last;
        LC.last = p->prev;
        LC.last->next = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

void deleteAfterChild(ListLokArea &LC, adrLokArea prec, adrLokArea &p) {
    if (prec == nullptr || prec->next == nullptr) {
        p = nullptr;
    } else if (prec->next == LC.last) {
        deleteLastChild(LC, p);
    } else {
        p = prec->next;
        prec->next = p->next;
        p->next->prev = prec;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

adrArea findArea(ListArea LA, string name) {
    adrArea p = LA.first;
    while (p != nullptr) {
        if (samaTanpaKapital(p->name, name)) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void tambahLokasiKeArea(adrArea A, adrVertex v) {
    if (A == nullptr || v == nullptr) return;
    adrLokArea c = allocateChild(v);
    insertLastChild(A->child, c);
    v->area = A; // Back-pointer to parent
}

adrLokArea findChild(ListLokArea LC, adrVertex v) {
    adrLokArea c = LC.first;
    while (c != nullptr) {
        if (c->loc == v) {
            return c;
        }
        c = c->next;
    }
    return nullptr;
}

bool pindahLokasiArea(adrVertex v, adrArea dst) {
    if (v == nullptr || dst == nullptr) return false;
    adrArea src = v->area;
    if (src == dst) {
        cout << "[!] Lokasi sudah berada di area tersebut." << endl;
        return false;
    }
    if (src != nullptr) {
        adrLokArea c = findChild(src->child, v);
        if (c != nullptr) {
            adrLokArea moved = nullptr;
            if (c == src->child.first) {
                deleteFirstChild(src->child, moved);
            } else if (c == src->child.last) {
                deleteLastChild(src->child, moved);
            } else {
                deleteAfterChild(src->child, c->prev, moved);
            }
            insertLastChild(dst->child, moved);
            v->area = dst;
            return true;
        }
    }
    tambahLokasiKeArea(dst, v);
    return true;
}

bool hapusAreaKosong(ListArea &LA, adrArea A) {
    if (A == nullptr) return false;
    if (A->child.first != nullptr) {
        cout << "[!] Area masih memiliki lokasi! Pindahkan atau hapus lokasinya dulu." << endl;
        return false;
    }
    adrArea p = nullptr;
    if (A == LA.first) {
        deleteFirstArea(LA, p);
    } else if (A == LA.last) {
        deleteLastArea(LA, p);
    } else {
        deleteAfterArea(LA, A->prev, p);
    }
    p = nullptr;
    return true;
}

adrArea cariAreaDariLokasi(Graph G, string locName) {
    adrVertex v = findVertex(G, locName);
    if (v == nullptr) return nullptr;
    return v->area; // O(1) via back-pointer
}

void printAreaLengkap(ListArea LA) {
    if (LA.first == nullptr) {
        cout << "(Belum ada area)" << endl;
        return;
    }
    cout << "=== PEMBAGIAN AREA MAP (MLL 1-ke-N) ===" << endl;
    int idx = 1;
    adrArea A = LA.first;
    while (A != nullptr) {
        int cnt = 0;
        adrLokArea cur = A->child.first;
        while (cur != nullptr) {
            cnt = cnt + 1;
            cur = cur->next;
        }
        cout << "[" << idx << "] " << A->name << " (" << cnt << " lokasi)" << endl;
        if (A->child.first == nullptr) {
            cout << "    - (kosong)" << endl;
        } else {
            adrLokArea c = A->child.first;
            while (c != nullptr) {
                cout << "    - " << c->loc->info.name
                     << " [" << namaTipeLokasi(c->loc->info.type) << "]" << endl;
                c = c->next;
            }
        }
        idx = idx + 1;
        A = A->next;
    }
}

void clearArea(ListArea &LA) {
    adrArea pA;
    while (LA.first != nullptr) {
        deleteFirstArea(LA, pA);
        if (pA != nullptr) {
            adrLokArea pC;
            while (pA->child.first != nullptr) {
                deleteFirstChild(pA->child, pC);
                if (pC != nullptr) {
                    pC->loc = nullptr;
                    pC = nullptr;
                }
            }
            pA = nullptr;
        }
    }
}

// 2. Directed Weighted Graph (Adjacency List)
void createGraph(Graph &G) {
    G.first = nullptr;
}

adrVertex allocateVertex(string name, int type) {
    adrVertex v = new elmVertex;
    v->info.name = name;
    v->info.type = type;
    v->firstEdge = nullptr;
    v->area = nullptr;
    v->visited = false;
    v->dist = INF;
    v->parent = nullptr;
    v->next = nullptr;
    return v;
}

adrEdge allocateEdge(adrVertex dst, int time) {
    adrEdge e = new elmEdge;
    e->dest = dst;
    e->time = time;
    e->next = nullptr;
    return e;
}

void insertLastVertex(Graph &G, adrVertex v) {
    if (v == nullptr) return;
    v->next = nullptr;
    if (G.first == nullptr) {
        G.first = v;
    } else {
        adrVertex q = G.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = v;
    }
}

void deleteFirstVertex(Graph &G, adrVertex &p) {
    if (G.first == nullptr) {
        p = nullptr;
    } else {
        p = G.first;
        G.first = p->next;
        p->next = nullptr;
    }
}

void deleteAfterVertex(Graph &G, adrVertex prec, adrVertex &p) {
    if (G.first == nullptr || prec == nullptr || prec->next == nullptr) {
        p = nullptr;
    } else {
        p = prec->next;
        prec->next = p->next;
        p->next = nullptr;
    }
}

void insertLastEdge(adrVertex src, adrEdge e) {
    if (src == nullptr || e == nullptr) return;
    e->next = nullptr;
    if (src->firstEdge == nullptr) {
        src->firstEdge = e;
    } else {
        adrEdge q = src->firstEdge;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = e;
    }
}

void deleteFirstEdge(adrVertex src, adrEdge &p) {
    if (src == nullptr || src->firstEdge == nullptr) {
        p = nullptr;
    } else {
        p = src->firstEdge;
        src->firstEdge = p->next;
        p->next = nullptr;
    }
}

void deleteAfterEdge(adrVertex src, adrEdge prec, adrEdge &p) {
    if (src == nullptr || prec == nullptr || prec->next == nullptr) {
        p = nullptr;
    } else {
        p = prec->next;
        prec->next = p->next;
        p->next = nullptr;
    }
}

adrVertex findVertex(Graph G, string name) {
    adrVertex v = G.first;
    while (v != nullptr) {
        if (samaTanpaKapital(v->info.name, name)) {
            return v;
        }
        v = v->next;
    }
    return nullptr;
}

adrVertex findSpawn(Graph G, int spawnType) {
    adrVertex v = G.first;
    while (v != nullptr) {
        if (v->info.type == spawnType) {
            return v;
        }
        v = v->next;
    }
    return nullptr;
}

adrEdge findEdge(adrVertex src, adrVertex dst) {
    if (src == nullptr || dst == nullptr) return nullptr;
    adrEdge e = src->firstEdge;
    while (e != nullptr) {
        if (e->dest == dst) {
            return e;
        }
        e = e->next;
    }
    return nullptr;
}

bool lepasSatuEdge(adrVertex src, adrVertex dst) {
    if (src == nullptr || src->firstEdge == nullptr) return false;
    adrEdge p = nullptr;
    if (src->firstEdge->dest == dst) {
        deleteFirstEdge(src, p);
        if (p != nullptr) {
            p->dest = nullptr;
            p = nullptr;
        }
        return true;
    }
    adrEdge prec = src->firstEdge;
    while (prec->next != nullptr && prec->next->dest != dst) {
        prec = prec->next;
    }
    if (prec->next != nullptr) {
        deleteAfterEdge(src, prec, p);
        if (p != nullptr) {
            p->dest = nullptr;
            p = nullptr;
        }
        return true;
    }
    return false;
}

bool tambahJalur(Graph &G, string src, string dst, int time, bool twoWay) {
    adrVertex u = findVertex(G, src);
    adrVertex v = findVertex(G, dst);
    if (u == nullptr || v == nullptr) {
        cout << "[!] Lokasi asal atau tujuan tidak ditemukan." << endl;
        return false;
    }
    if (u == v) {
        cout << "[!] Tidak boleh membuat jalur ke lokasi yang sama." << endl;
        return false;
    }
    if (time <= 0) {
        cout << "[!] Waktu tempuh harus lebih dari 0 detik." << endl;
        return false;
    }
    if (findEdge(u, v) != nullptr || (twoWay && findEdge(v, u) != nullptr)) {
        cout << "[!] Jalur tersebut sudah ada." << endl;
        return false;
    }
    insertLastEdge(u, allocateEdge(v, time));
    if (twoWay) {
        insertLastEdge(v, allocateEdge(u, time));
    }
    return true;
}

bool hapusJalur(Graph &G, string src, string dst, bool twoWay) {
    adrVertex u = findVertex(G, src);
    adrVertex v = findVertex(G, dst);
    if (u == nullptr || v == nullptr) return false;
    bool ok1 = lepasSatuEdge(u, v);
    bool ok2 = twoWay ? lepasSatuEdge(v, u) : false;
    return ok1 || ok2;
}

void hapusLokasi(Graph &G, adrVertex v) {
    if (v == nullptr) return;

    // 1. Remove incoming edges to v
    adrVertex u = G.first;
    while (u != nullptr) {
        if (u != v) {
            lepasSatuEdge(u, v);
        }
        u = u->next;
    }

    // 2. Remove outgoing edges from v
    adrEdge pE = nullptr;
    while (v->firstEdge != nullptr) {
        deleteFirstEdge(v, pE);
        if (pE != nullptr) {
            pE->dest = nullptr;
            pE = nullptr;
        }
    }

    // 3. Detach child from MLL Area
    if (v->area != nullptr) {
        adrLokArea c = findChild(v->area->child, v);
        if (c != nullptr) {
            adrLokArea pC = nullptr;
            if (c == v->area->child.first) {
                deleteFirstChild(v->area->child, pC);
            } else if (c == v->area->child.last) {
                deleteLastChild(v->area->child, pC);
            } else {
                deleteAfterChild(v->area->child, c->prev, pC);
            }
            if (pC != nullptr) {
                pC->loc = nullptr;
                pC = nullptr;
            }
        }
        v->area = nullptr;
    }

    // 4. Remove vertex from Graph
    adrVertex pV = nullptr;
    if (G.first == v) {
        deleteFirstVertex(G, pV);
    } else {
        adrVertex prec = G.first;
        while (prec != nullptr && prec->next != v) {
            prec = prec->next;
        }
        if (prec != nullptr) {
            deleteAfterVertex(G, prec, pV);
        }
    }
    pV = nullptr;
}

int outDegree(adrVertex v) {
    int deg = 0;
    adrEdge e = v->firstEdge;
    while (e != nullptr) {
        deg = deg + 1;
        e = e->next;
    }
    return deg;
}

int inDegree(Graph G, adrVertex v) {
    int deg = 0;
    adrVertex u = G.first;
    while (u != nullptr) {
        if (findEdge(u, v) != nullptr) {
            deg = deg + 1;
        }
        u = u->next;
    }
    return deg;
}

void resetPenanda(Graph &G) {
    adrVertex v = G.first;
    while (v != nullptr) {
        v->visited = false;
        v->dist = INF;
        v->parent = nullptr;
        v = v->next;
    }
}

bool bfsRute(Graph &G, adrVertex src, adrVertex dst, int &steps) {
    steps = 0;
    if (src == nullptr || dst == nullptr) return false;
    resetPenanda(G);
    if (src == dst) {
        src->visited = true;
        src->dist = 0;
        return true;
    }

    ListBantu Q;
    createBantu(Q);
    src->visited = true;
    src->dist = 0;
    insertLastBantu(Q, allocateBantu(src, 0));

    while (!isEmptyBantu(Q)) {
        adrBantu front = nullptr;
        deleteFirstBantu(Q, front);
        adrVertex u = front->loc;
        int curStep = front->val;
        front = nullptr;

        if (u == dst) {
            clearBantu(Q);
            steps = curStep;
            return true;
        }

        adrEdge e = u->firstEdge;
        while (e != nullptr) {
            if (!e->dest->visited) {
                e->dest->visited = true;
                e->dest->dist = curStep + 1;
                e->dest->parent = u;
                insertLastBantu(Q, allocateBantu(e->dest, curStep + 1));
            }
            e = e->next;
        }
    }
    return false;
}

int dijkstra(Graph &G, adrVertex src, adrVertex dst) {
    if (src == nullptr) return INF;
    resetPenanda(G);
    src->dist = 0;

    while (true) {
        adrVertex u = nullptr;
        adrVertex v = G.first;
        while (v != nullptr) {
            if (!v->visited && v->dist < INF) {
                if (u == nullptr || v->dist < u->dist) {
                    u = v;
                }
            }
            v = v->next;
        }
        if (u == nullptr) break;
        u->visited = true;
        if (u == dst) break;

        adrEdge e = u->firstEdge;
        while (e != nullptr) {
            adrVertex nb = e->dest;
            if (!nb->visited && u->dist + e->time < nb->dist) {
                nb->dist = u->dist + e->time;
                nb->parent = u;
            }
            e = e->next;
        }
    }
    if (dst != nullptr) return dst->dist;
    return 0;
}

ListBantu susunRute(adrVertex dst) {
    ListBantu R;
    createBantu(R);
    adrVertex v = dst;
    while (v != nullptr) {
        insertFirstBantu(R, allocateBantu(v, 0));
        v = v->parent;
    }
    return R;
}

bool validasiMap(Graph &G, bool showMsg) {
    int atkCnt = 0, defCnt = 0, siteCnt = 0;
    adrVertex atkSpawn = nullptr, defSpawn = nullptr;

    adrVertex v = G.first;
    while (v != nullptr) {
        if (v->info.type == SPAWN_ATK) {
            atkCnt = atkCnt + 1;
            atkSpawn = v;
        } else if (v->info.type == SPAWN_DEF) {
            defCnt = defCnt + 1;
            defSpawn = v;
        } else if (v->info.type == SITE) {
            siteCnt = siteCnt + 1;
        }
        v = v->next;
    }

    bool ok = true;
    if (atkCnt != 1) {
        ok = false;
        if (showMsg) cout << "  - Harus ada tepat 1 Spawn Attacker (saat ini: " << atkCnt << ")" << endl;
    }
    if (defCnt != 1) {
        ok = false;
        if (showMsg) cout << "  - Harus ada tepat 1 Spawn Defender (saat ini: " << defCnt << ")" << endl;
    }
    if (siteCnt < 1) {
        ok = false;
        if (showMsg) cout << "  - Minimal harus ada 1 lokasi Site" << endl;
    }

    if (atkCnt == 1 && defCnt == 1 && siteCnt >= 1) {
        adrVertex t = G.first;
        while (t != nullptr) {
            if (t->info.type == SITE) {
                int tmpSteps = 0;
                if (!bfsRute(G, atkSpawn, t, tmpSteps)) {
                    ok = false;
                    if (showMsg) cout << "  - " << t->info.name << " tidak terjangkau dari Spawn Attacker" << endl;
                }
                if (!bfsRute(G, defSpawn, t, tmpSteps)) {
                    ok = false;
                    if (showMsg) cout << "  - " << t->info.name << " tidak terjangkau dari Spawn Defender" << endl;
                }
            }
            t = t->next;
        }
    }

    if (ok && showMsg) {
        cout << "[OK] Map valid! Semua Site terhubung dari kedua Spawn." << endl;
    }
    return ok;
}

void printGraph(Graph G) {
    if (G.first == nullptr) {
        cout << "(Map kosong)" << endl;
        return;
    }
    cout << "=== PETA LOKASI & JALUR ASCENT (GRAPH ADJACENCY LIST) ===" << endl;
    int idx = 1;
    adrVertex v = G.first;
    while (v != nullptr) {
        cout << "[" << idx << "] " << v->info.name
             << " (" << namaTipeLokasi(v->info.type) << ", Area: "
             << (v->area != nullptr ? v->area->name : "-") << ") -> ";
        if (v->firstEdge == nullptr) {
            cout << "(buntu)";
        } else {
            adrEdge e = v->firstEdge;
            while (e != nullptr) {
                cout << e->dest->info.name << " (" << e->time << "d)";
                if (e->next != nullptr) {
                    cout << ", ";
                }
                e = e->next;
            }
        }
        cout << endl;
        idx = idx + 1;
        v = v->next;
    }
}

void clearGraph(Graph &G) {
    adrVertex pV;
    while (G.first != nullptr) {
        deleteFirstVertex(G, pV);
        if (pV != nullptr) {
            adrEdge pE;
            while (pV->firstEdge != nullptr) {
                deleteFirstEdge(pV, pE);
                if (pE != nullptr) {
                    pE->dest = nullptr;
                    pE = nullptr;
                }
            }
            pV->area = nullptr;
            pV = nullptr;
        }
    }
}
