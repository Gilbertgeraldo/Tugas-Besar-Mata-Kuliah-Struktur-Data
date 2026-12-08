#include "../header/valorant.h"

bool jalankanSelfTest() {
    ListAkun LA;
    ListAgent LP;
    ListArea LAr;
    Graph G;
    muatDataAwal(LA, LP, LAr, G);

    // 1. Test Account SLL & Auth
    if (autentikasi(LA, "ADMIN", "admin123") == nullptr) return false;
    if (autentikasi(LA, "admin", "ADMIN123") != nullptr) return false;
    if (validasiUsernameBaru(LA, "Pemain1")) return false;

    // 2. Test Team DLL & Agent Pool
    adrAkun p1 = findAkun(LA, "pemain1");
    if (p1 == nullptr || p1->team.size != 3) return false;
    tukarAnggota(p1->team, findAnggota(p1->team, "Jett"), findAnggota(p1->team, "Sage"));
    if (p1->team.first->agent->info.name != "Sage") return false;
    if (p1->team.last->agent->info.name != "Jett") return false;
    insertionSortTim(p1->team, false, true);
    if (p1->team.first->agent->info.name != "Jett") return false;

    bubbleSortAgent(LP, true);
    if (LP.first->info.name != "Breach") return false;
    if (p1->team.first->agent->info.name != "Jett") return false;

    hapusAgentAman(LP, LA, findAgent(LP, "Omen"));
    if (p1->team.size != 2) return false;

    // 3. Test Area MLL (O(1) lookup & move area)
    if (cariAreaDariLokasi(G, "A Heaven")->name != "Site A") return false;
    if (!pindahLokasiArea(findVertex(G, "Market"), findArea(LAr, "Site B"))) return false;
    if (cariAreaDariLokasi(G, "Market")->name != "Site B") return false;
    if (hapusAreaKosong(LAr, findArea(LAr, "Mid"))) return false;

    // 4. Test Graph (Validation, Dijkstra, BFS, One-way path)
    if (!validasiMap(G, false)) return false;
    if (dijkstra(G, findVertex(G, "Attacker Spawn"), findVertex(G, "B Site")) != 15) return false;
    if (dijkstra(G, findVertex(G, "Defender Spawn"), findVertex(G, "A Site")) != 6) return false;
    if (dijkstra(G, findVertex(G, "A Site"), findVertex(G, "Defender Spawn")) != 9) return false;
    int steps = 0;
    if (!bfsRute(G, findVertex(G, "Attacker Spawn"), findVertex(G, "B Site"), steps)) return false;
    if (steps != 3) return false;

    // 5. Clear all data structures
    hapusSemuaData(LA, LP, LAr, G);
    if (LA.first != nullptr || LP.first != nullptr || LAr.first != nullptr || G.first != nullptr) return false;

    cout << "[PASS] Seluruh 4 struktur data (SLL, DLL, MLL, Graph) lulus uji murni iostream!" << endl;
    return true;
}

int main(int argc, char *argv[]) {
    if (argc > 1 && samaTanpaKapital(argv[1], "--test")) {
        return jalankanSelfTest() ? 0 : 1;
    }

    ListAkun LA;
    ListAgent LP;
    ListArea LAr;
    Graph G;

    muatDataAwal(LA, LP, LAr, G);
    jalankanMenuUtama(LA, LP, LAr, G);
    return 0;
}
