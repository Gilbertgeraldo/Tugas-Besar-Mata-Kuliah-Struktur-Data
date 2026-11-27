#include<iostream>
#include "../header/adt.h"
#include "../header/team.h"
using namespace std;

void teamCreateList(ListTeam &team){
    team.first = nullptr;
    team.last = nullptr;
}

adrMember teamDeallocateMember(adrAgent agent){
    adrMember p = new elmMember;
    p->agent->info.name = nullptr;
    p->next
}