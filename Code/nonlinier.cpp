#include <iostream>
#include "../header/valorant.h"

// ================= AREA MLL (1-TO-N) =================

// init empty parent area list
void createAreaList(ListArea &areas) {
    areas.first = nullptr;
    areas.last = nullptr;
}

// allocate parent area baru dengan empty child list
adrArea allocArea(string name) {
    adrArea a = new elmArea;
    a->name = name;
    a->child.first = nullptr;
    a->child.last = nullptr;
    a->next = nullptr;
    a->prev = nullptr;
    return a;
}

// allocate child node yang point langsung ke graph vertex
adrLokArea allocChild(adrVertex v) {
    adrLokArea c = new elmLokArea;
    c->loc = v;
    c->next = nullptr;
    c->prev = nullptr;
    return c;
}

// append parent area ke tail DLL
void insertLastArea (ListArea &areas, adrArea a) {
    if (a == nullptr) return;
    if (areas.first == nullptr) {
        areas.first = a;
        areas.last = a;
        a->next = nullptr;
        a->prev = nullptr;
    } else {
        a->prev = areas.last;
        a->next = nullptr;
        areas.last->next = a;
        areas.last = a;
    }
}

// detach first parent area
void deleteFirstArea(ListArea &areas, adrArea &p) {
    if (areas.first == nullptr) {
        p = nullptr;
    } else if (areas.first == areas.last) {
        p = areas.first;
        areas.first = nullptr;
        areas.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p = areas.first;
        areas.first = p->next;
        areas.first->prev = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

// detach last parent area
void deleteLastArea(ListArea &areas, adrArea &p) {
    if (areas.first == nullptr) {
        p = nullptr;
    } else if (areas.first == areas.last) {
        p = areas.last;
        areas.first = nullptr;
        areas.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p = areas.last;
        areas.last = p->prev;
        areas.last->next = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

// detach parent area tepat setelah pre
void deleteAfterArea(ListArea &areas, adrArea pre, adrArea &p) {
    if (pre == nullptr || pre->next == nullptr) {
        p = nullptr;
    } else if (pre->next == areas.last) {
        deleteLastArea(areas, p);
    } else {
        p = pre->next;
        pre->next = p->next;
        p->next->prev = pre;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

// append child location ke child list milik suatu area
void insertLastChild(ListLokArea &ch, adrLokArea c) {
    if (c == nullptr) return;
    if (ch.first == nullptr) {
        ch.first = c;
        ch.last = c;
        c->next = nullptr;
        c->prev = nullptr;
    } else {
        c->prev = ch.last;
        c->next = nullptr;
        ch.last->next = c;
        ch.last = c;
    }
}

// detach first child dari child list area
void deleteFirstChild(ListLokArea &ch, adrLokArea &p) {
    if (ch.first == nullptr) {
        p = nullptr;
    } else if (ch.first == ch.last) {
        p = ch.first;
        ch.first = nullptr;
        ch.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p = ch.first;
        ch.first = p->next;
        ch.first->prev = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

// detach last child dari child list area
void deleteLastChild(ListLokArea &ch, adrLokArea &p) {
    if (ch.first == nullptr) {
        p = nullptr;
    } else if (ch.first == ch.last) {
        p = ch.last;
        ch.first = nullptr;
        ch.last = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p = ch.last;
        ch.last = p->prev;
        ch.last->next = nullptr;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

// detach child node tepat setelah pre
void deleteAfterChild(ListLokArea &ch, adrLokArea pre, adrLokArea &p) {
    if (pre == nullptr || pre->next == nullptr) {
        p = nullptr;
    } else if (pre->next == ch.last) {
        deleteLastChild(ch, p);
    } else {
        p = pre->next;
        pre->next = p->next;
        p->next->prev = pre;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

// search parent area by name (case-insensitive)
adrArea findArea(ListArea areas, string name) {
    for (adrArea p = areas.first; p != nullptr; p = p->next) {
        if (noCap(p->name, name)) return p;
    }
    return nullptr;
}

// link vertex v sebagai child dari area a + pasang back-pointer v->area
void addLocToArea(adrArea a, adrVertex v) {
    if (a == nullptr || v == nullptr) return;
    insertLastChild(a->child, allocChild(v));
    v->area = a;
}

// cari child node yang menunjuk ke vertex v
adrLokArea findChild(ListLokArea ch, adrVertex v) {
    for (adrLokArea c = ch.first; c != nullptr; c = c->next) {
        if (c->loc == v) return c;
    }
    return nullptr;
}

// pindahin child node milik vertex v dari old area ke dst area
bool moveLocArea(adrVertex v, adrArea dst) {
    if (v == nullptr || dst == nullptr) return false;
    adrArea src = v->area;
    if (src == dst) {
        cout << "[!] Lokasi sudah berada di area tersebut." << endl;
        return false;
    }
    if (src != nullptr) {
        adrLokArea c = findChild(src->child, v);
        if (c != nullptr) {
            adrLokArea mv = nullptr;
            if (c == src->child.first) deleteFirstChild(src->child, mv);
            else if (c == src->child.last) deleteLastChild(src->child, mv);
            else deleteAfterChild(src->child, c->prev, mv);
            insertLastChild(dst->child, mv);
            v->area = dst;
            return true;
        }
    }
    addLocToArea(dst, v);
    return true;
}

// delete area dari MLL kalau child list-nya udah kosong
bool removeEmptyArea(ListArea &areas, adrArea a) {
    if (a == nullptr) return false;
    if (a->child.first != nullptr) {
        cout << "[!] Area masih memiliki lokasi! Pindahkan atau hapus lokasinya dulu." << endl;
        return false;
    }
    adrArea p = nullptr;
    if (a == areas.first) deleteFirstArea(areas, p);
    else if (a == areas.last) deleteLastArea(areas, p);
    else deleteAfterArea(areas, a->prev, p);
    p = nullptr;
    return true;
}

// O(1) parent area lookup lewat back-pointer v->area
adrArea getLocArea(Graph g, string name) {
    adrVertex v = findVertex(g, name);
    return (v != nullptr) ? v->area : nullptr;
}

// print semua parent area beserta daftar child locations-nya
void printAreas(ListArea areas) {
    if (areas.first == nullptr) {
        cout << "(Belum ada area)" << endl;
        return;
    }
    cout << "=== PEMBAGIAN AREA MAP (MLL 1-ke-N) ===" << endl;
    int no = 1;
    for (adrArea a = areas.first; a != nullptr; a = a->next, no++) {
        int c = 0;
        for (adrLokArea cur = a->child.first; cur != nullptr; cur = cur->next) c++;
        cout << "[" << no << "] " << a->name << " (" << c << " lokasi)" << endl;
        if (a->child.first == nullptr) {
            cout << "    - (kosong)" << endl;
        } else {
            for (adrLokArea ch = a->child.first; ch != nullptr; ch = ch->next) {
                cout << "    - " << ch->loc->info.name
                     << " [" << locType(ch->loc->info.type) << "]" << endl;
            }
        }
    }
}

// clear seluruh parent area beserta child list-nya
void clearArea(ListArea &areas) {
    adrArea pa;
    while (areas.first != nullptr) {
        deleteFirstArea(areas, pa);
        if (pa != nullptr) {
            adrLokArea pc;
            while (pa->child.first != nullptr) {
                deleteFirstChild(pa->child, pc);
                if (pc != nullptr) {
                    pc->loc = nullptr;
                    pc = nullptr;
                }
            }
            pa = nullptr;
        }
    }
}

// ================= MAP GRAPH & PATHFINDING =================

// init empty graph
void createGraph(Graph &g) {
    g.first = nullptr;
}

// allocate location vertex baru
adrVertex allocVertex(string name, int type) {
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

// allocate directed edge ke dst dengan travel time t detik
adrEdge allocEdge(adrVertex dst, int t) {
    adrEdge e = new elmEdge;
    e->dest = dst;
    e->time = t;
    e->next = nullptr;
    return e;
}

// append vertex ke tail graph
void insertLastVertex(Graph &g, adrVertex v) {
    if (v == nullptr) return;
    v->next = nullptr;
    if (g.first == nullptr) {
        g.first = v;
    } else {
        adrVertex q = g.first;
        while (q->next != nullptr) q = q->next;
        q->next = v;
    }
}

// detach first vertex dari graph
void deleteFirstVertex(Graph &g, adrVertex &p) {
    if (g.first == nullptr) {
        p = nullptr;
    } else {
        p = g.first;
        g.first = p->next;
        p->next = nullptr;
    }
}

// detach vertex tepat setelah pre
void deleteAfterVertex(Graph &g, adrVertex pre, adrVertex &p) {
    if (g.first == nullptr || pre == nullptr || pre->next == nullptr) {
        p = nullptr;
    } else {
        p = pre->next;
        pre->next = p->next;
        p->next = nullptr;
    }
}

// append outgoing edge ke adjacency list milik src
void insertLastEdge(adrVertex src, adrEdge e) {
    if (src == nullptr || e == nullptr) return;
    e->next = nullptr;
    if (src->firstEdge == nullptr) {
        src->firstEdge = e;
    } else {
        adrEdge q = src->firstEdge;
        while (q->next != nullptr) q = q->next;
        q->next = e;
    }
}

// detach first outgoing edge dari src
void deleteFirstEdge(adrVertex src, adrEdge &p) {
    if (src == nullptr || src->firstEdge == nullptr) {
        p = nullptr;
    } else {
        p = src->firstEdge;
        src->firstEdge = p->next;
        p->next = nullptr;
    }
}

// detach outgoing edge tepat setelah pre dari src
void deleteAfterEdge(adrVertex src, adrEdge pre, adrEdge &p) {
    if (src == nullptr || pre == nullptr || pre->next == nullptr) {
        p = nullptr;
    } else {
        p = pre->next;
        pre->next = p->next;
        p->next = nullptr;
    }
}

// search vertex di graph by location name (case-insensitive)
adrVertex findVertex(Graph g, string name) {
    for (adrVertex v = g.first; v != nullptr; v = v->next) {
        if (noCap(v->info.name, name)) return v;
    }
    return nullptr;
}

// cari spawn vertex sesuai tipe (SPAWN_ATK / SPAWN_DEF)
adrVertex findSpawn(Graph g, int type) {
    for (adrVertex v = g.first; v != nullptr; v = v->next) {
        if (v->info.type == type) return v;
    }
    return nullptr;
}

// cek apakah ada direct edge dari src ke dst
adrEdge findEdge(adrVertex src, adrVertex dst) {
    if (src == nullptr || dst == nullptr) return nullptr;
    for (adrEdge e = src->firstEdge; e != nullptr; e = e->next) {
        if (e->dest == dst) return e;
    }
    return nullptr;
}

// detach 1 directed edge dari src yang menuju dst
bool unlinkEdge(adrVertex src, adrVertex dst) {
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
    adrEdge pre = src->firstEdge;
    while (pre->next != nullptr && pre->next->dest != dst) pre = pre->next;
    if (pre->next != nullptr) {
        deleteAfterEdge(src, pre, p);
        if (p != nullptr) {
            p->dest = nullptr;
            p = nullptr;
        }
        return true;
    }
    return false;
}

// tambah path baru src -> dst (plus reverse edge kalau both = true)
bool addPath(Graph &g, string src, string dst, int t, bool both) {
    adrVertex u = findVertex(g, src);
    adrVertex v = findVertex(g, dst);
    if (u == nullptr || v == nullptr) {
        cout << "[!] Lokasi asal atau tujuan tidak ditemukan." << endl;
        return false;
    }
    if (u == v) {
        cout << "[!] Tidak boleh membuat jalur ke lokasi yang sama." << endl;
        return false;
    }
    if (t <= 0) {
        cout << "[!] Waktu tempuh harus lebih dari 0 detik." << endl;
        return false;
    }
    if (findEdge(u, v) != nullptr || (both && findEdge(v, u) != nullptr)) {
        cout << "[!] Jalur tersebut sudah ada." << endl;
        return false;
    }
    insertLastEdge(u, allocEdge(v, t));
    if (both) insertLastEdge(v, allocEdge(u, t));
    return true;
}

// hapus path src -> dst (plus reverse edge kalau both = true)
bool removePath(Graph &g, string src, string dst, bool both) {
    adrVertex u = findVertex(g, src);
    adrVertex v = findVertex(g, dst);
    if (u == nullptr || v == nullptr) return false;
    bool c1 = unlinkEdge(u, v);
    bool c2 = both ? unlinkEdge(v, u) : false;
    return c1 || c2;
}

// cascade delete location: hapus incoming/outgoing edges, child MLL, lalu vertex-nya
void removeLoc(Graph &g, adrVertex v) {
    if (v == nullptr) return;

    for (adrVertex u = g.first; u != nullptr; u = u->next) {
        if (u != v) unlinkEdge(u, v);
    }

    adrEdge pe = nullptr;
    while (v->firstEdge != nullptr) {
        deleteFirstEdge(v, pe);
        if (pe != nullptr) {
            pe->dest = nullptr;
            pe = nullptr;
        }
    }

    if (v->area != nullptr) {
        adrLokArea c = findChild(v->area->child, v);
        if (c != nullptr) {
            adrLokArea pc = nullptr;
            if (c == v->area->child.first) deleteFirstChild(v->area->child, pc);
            else if (c == v->area->child.last) deleteLastChild(v->area->child, pc);
            else deleteAfterChild(v->area->child, c->prev, pc);
            if (pc != nullptr) {
                pc->loc = nullptr;
                pc = nullptr;
            }
        }
        v->area = nullptr;
    }

    adrVertex pv = nullptr;
    if (g.first == v) {
        deleteFirstVertex(g, pv);
    } else {
        adrVertex pre = g.first;
        while (pre != nullptr && pre->next != v) pre = pre->next;
        if (pre != nullptr) deleteAfterVertex(g, pre, pv);
    }
    pv = nullptr;
}

// hitung jumlah outgoing edges dari vertex v
int outDeg(adrVertex v) {
    int deg = 0;
    for (adrEdge e = v->firstEdge; e != nullptr; e = e->next) deg++;
    return deg;
}

// hitung jumlah incoming edges yang masuk ke vertex v
int inDeg(Graph g, adrVertex v) {
    int deg = 0;
    for (adrVertex u = g.first; u != nullptr; u = u->next) {
        if (findEdge(u, v) != nullptr) deg++;
    }
    return deg;
}

// reset semua flag visited, dist, & parent sebelum run BFS / Dijkstra
void resetMarks(Graph &g) {
    for (adrVertex v = g.first; v != nullptr; v = v->next) {
        v->visited = false;
        v->dist = INF;
        v->parent = nullptr;
    }
}

// BFS shortest path berdasarkan jumlah step/hop minimum
bool bfsPath(Graph &g, adrVertex src, adrVertex dst, int &steps) {
    steps = 0;
    if (src == nullptr || dst == nullptr) return false;
    resetMarks(g);
    if (src == dst) {
        src->visited = true;
        src->dist = 0;
        return true;
    }

    ListBantu q;
    createHelp(q);
    src->visited = true;
    src->dist = 0;
    insertLastHelp(q, allocHelp(src, 0));

    while (!emptyHelp(q)) {
        adrBantu head = nullptr;
        deleteFirstHelp(q, head);
        adrVertex u = head->loc;
        int lv = head->val;
        head = nullptr;

        if (u == dst) {
            clearHelp(q);
            steps = lv;
            return true;
        }

        for (adrEdge e = u->firstEdge; e != nullptr; e = e->next) {
            if (!e->dest->visited) {
                e->dest->visited = true;
                e->dest->dist = lv + 1;
                e->dest->parent = u;
                insertLastHelp(q, allocHelp(e->dest, lv + 1));
            }
        }
    }
    return false;
}

// Dijkstra shortest path berdasarkan total travel time tercepat
int dijkstra(Graph &g, adrVertex src, adrVertex dst) {
    if (src == nullptr) return INF;
    resetMarks(g);
    src->dist = 0;

    while (true) {
        adrVertex u = nullptr;
        for (adrVertex v = g.first; v != nullptr; v = v->next) {
            if (!v->visited && v->dist < INF) {
                if (u == nullptr || v->dist < u->dist) u = v;
            }
        }
        if (u == nullptr) break;
        u->visited = true;
        if (u == dst) break;

        for (adrEdge e = u->firstEdge; e != nullptr; e = e->next) {
            adrVertex nb = e->dest;
            if (!nb->visited && u->dist + e->time < nb->dist) {
                nb->dist = u->dist + e->time;
                nb->parent = u;
            }
        }
    }
    return (dst != nullptr) ? dst->dist : 0;
}

// trace parent pointer mundur dari dst buat reconstruct urutan path
ListBantu buildPath(adrVertex dst) {
    ListBantu path;
    createHelp(path);
    for (adrVertex v = dst; v != nullptr; v = v->parent) {
        insertFirstHelp(path, allocHelp(v, 0));
    }
    return path;
}

// validate map: wajib punya tepat 1 ATK spawn, 1 DEF spawn, & semua Site reachable
bool checkMap(Graph &g, bool show) {
    int nAtk = 0, nDef = 0, nSite = 0;
    adrVertex spAtk = nullptr, spDef = nullptr;

    for (adrVertex v = g.first; v != nullptr; v = v->next) {
        if (v->info.type == SPAWN_ATK) { nAtk++; spAtk = v; }
        else if (v->info.type == SPAWN_DEF) { nDef++; spDef = v; }
        else if (v->info.type == SITE) nSite++;
    }

    bool ok = true;
    if (nAtk != 1) {
        ok = false;
        if (show) cout << "  - Harus ada tepat 1 Spawn Attacker (saat ini: " << nAtk << ")" << endl;
    }
    if (nDef != 1) {
        ok = false;
        if (show) cout << "  - Harus ada tepat 1 Spawn Defender (saat ini: " << nDef << ")" << endl;
    }
    if (nSite < 1) {
        ok = false;
        if (show) cout << "  - Minimal harus ada 1 lokasi Site" << endl;
    }

    if (nAtk == 1 && nDef == 1 && nSite >= 1) {
        for (adrVertex t = g.first; t != nullptr; t = t->next) {
            if (t->info.type == SITE) {
                int st = 0;
                if (!bfsPath(g, spAtk, t, st)) {
                    ok = false;
                    if (show) cout << "  - " << t->info.name << " tidak terjangkau dari Spawn Attacker" << endl;
                }
                if (!bfsPath(g, spDef, t, st)) {
                    ok = false;
                    if (show) cout << "  - " << t->info.name << " tidak terjangkau dari Spawn Defender" << endl;
                }
            }
        }
    }

    if (ok && show) {
        cout << "[OK] Map valid! Semua Site terhubung dari kedua Spawn." << endl;
    }
    return ok;
}

// print adjacency list semua location beserta neighbor & travel time-nya
void printGraph(Graph g) {
    if (g.first == nullptr) {
        cout << "(Map kosong)" << endl;
        return;
    }
    cout << "=== PETA LOKASI & JALUR ASCENT (GRAPH ADJACENCY LIST) ===" << endl;
    int no = 1;
    for (adrVertex v = g.first; v != nullptr; v = v->next, no++) {
        cout << "[" << no << "] " << v->info.name
             << " (" << locType(v->info.type) << ", Area: "
             << (v->area != nullptr ? v->area->name : "-") << ") -> ";
        if (v->firstEdge == nullptr) {
            cout << "(buntu)";
        } else {
            for (adrEdge e = v->firstEdge; e != nullptr; e = e->next) {
                cout << e->dest->info.name << " (" << e->time << "d)";
                if (e->next != nullptr) cout << ", ";
            }
        }
        cout << endl;
    }
}

// clear seluruh vertex & edge di dalam graph
void clearGraph(Graph &g) {
    adrVertex pv;
    while (g.first != nullptr) {
        deleteFirstVertex(g, pv);
        if (pv != nullptr) {
            adrEdge pe;
            while (pv->firstEdge != nullptr) {
                deleteFirstEdge(pv, pe);
                if (pe != nullptr) {
                    pe->dest = nullptr;
                    pe = nullptr;
                }
            }
            pv->area = nullptr;
            pv = nullptr;
        }
    }
}
