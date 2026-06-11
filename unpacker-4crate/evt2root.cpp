// evt2root.cpp - Implementation of evt2root function
#include "evt2root.h"
#include "TTree.h"
#include <iostream>

void evt2root(int len, const Subevent subevts[], PXIData& pxiData, TTree* tree) {
    int i, j = 0;

    // Loop through all subevents
    for (i = 0; i < len; i++) {
        if (subevts[i].crn != 1) continue;

        pxiData.chn[j] = subevts[i].chn;
        pxiData.sln[j] = subevts[i].sln;
        pxiData.crn[j] = subevts[i].crn;
        pxiData.id[j] = subevts[i].id;
        pxiData.hlen[j] = subevts[i].hlen;
        pxiData.elen[j] = subevts[i].elen;
        pxiData.trlen[j] = subevts[i].trlen;
        pxiData.trwlen[j] = subevts[i].trwlen;
        pxiData.energy[j] = subevts[i].energy;
        pxiData.fcode[j] = subevts[i].fcode;
        pxiData.pxitime[j] = subevts[i].time;
        pxiData.cfdtime[j] = subevts[i].ctime;
        pxiData.cfdtimef[j] = subevts[i].ctimef;
        pxiData.extra[j] = subevts[i].extra;

if (j >= MAX_CHANNELS) {
    std::cerr << "Warning: mult exceeds MAX_CHANNELS. Truncating data." << std::endl;
    break;
}


        j++;
    }

    pxiData.mult = j;  // Set multiplicity
//    std::cout << "mult: " << pxiData.mult << " j: " << j << std::endl;

    // Fill the TTree
    tree->Fill();

//  std::cout << "After tree->Fill(), pxiData.mult: " << pxiData.mult << std::endl;

}

