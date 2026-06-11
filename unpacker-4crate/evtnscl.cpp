// evtnscl.cpp - Implementation file
#include "evtnscl.h"
#include "evt2root.h"
#include <cstdio>
#include <cstring>
#include "pxitree.h"
#include <iostream>

Subevent::Subevent() : chn(0), sln(0), crn(0), id(0), hlen(0), elen(0), trlen(0), trwlen(0), fcode(0), time(0), ctime(0), ctimef(0), energy(0), extra(0) {
    std::fill_n(tr, 4096, 0);
    std::fill_n(esum, 4, 0);
    std::fill_n(qsum, 8, 0);
}

Fragment::Fragment() = default;

void evtreader(unsigned int sub[], Subevent subevts[],  PXIData& pxiData, FILE* fpr, TTree* Pixie16, double percentage, bool printOutputs) {

//    PXIData pxiData;  // Create a PXIData object
//  pxiData.reset();

    // Step 1: Determine the total file size
    fseek(fpr, 0, SEEK_END);
    long total_file_size = ftell(fpr);
    fseek(fpr, 0, SEEK_SET);

    // Step 2: Calculate the stopping position
    long stopping_position = static_cast<long>(total_file_size * (percentage / 100.0));
    std::cout << "Total file size: " << total_file_size << " bytes." << std::endl;
    std::cout << "Processing up to: " << stopping_position << " bytes (" << percentage << "%)." << std::endl;

    int event_count = 0;
    int i = 0, j = 0, k = 0;
    int cfdtimetemp;

    Fragment frag[MAX_CHANNELS];

    while (true) {
// std::cout << "Current file position: " << ftell(fpr) << std::endl;
        long current_position = ftell(fpr);
        if (current_position >= stopping_position) {
            std::cout << "Reached desired percentage of data." << std::endl;
            break;
        }

        int rihsize, rihtype, ribhsize, ribhsid, ribhbt, ribhbsize;
        long long int ribht;
        bool cfd_forced, cfd_source;

        if (fread(&rihsize, sizeof(int), 1, fpr) != 1) break;
        if (fread(&rihtype, sizeof(int), 1, fpr) != 1) break;
        if (rihtype != 30) {
            fseek(fpr, rihsize - 8, SEEK_CUR);
            continue;
        }
        if (fread(&ribhsize, sizeof(int), 1, fpr) != 1) break;
        if (fread(&ribht, sizeof(long long int), 1, fpr) != 1) break;
        if (fread(&ribhsid, sizeof(int), 1, fpr) != 1) break;
        if (fread(&ribhbt, sizeof(int), 1, fpr) != 1) break;
        if (fread(&ribhbsize, sizeof(int), 1, fpr) != 1) break;

        int temporary = ribhbsize - 4;
        int ind = 0;

// Print the ring variables
if(printOutputs){									
		std::cout << "\n" << "************ Event ***************" << std::endl;
		std::cout << "rihsize: " << rihsize << std::endl;		
		std::cout << "rihtype: " << rihtype << std::endl;		
		std::cout << "ribhsize: " << ribhsize << std::endl;	
		std::cout << "ribht: " << ribht << std::endl;		
		std::cout << "ribhsid: " << ribhsid << std::endl;			
		std::cout << "ribhbt: " << ribhbt << std::endl;		
		std::cout << "ribhbsize: " << ribhbsize << std::endl;
}

        while (temporary > 0) {
            if (fread(&frag[ind], sizeof(Fragment), 1, fpr) != 1) break;

if(printOutputs){
std::cout << "\n Fragment Variables:" << std::endl;
std::cout << "Temporary 1: " << temporary << std::endl;
std::cout << "frtmp (Timestamp): " << "frag[" << ind << "].frtmp: " <<frag[ind].frtmp << std::endl;
std::cout << "sid (Source ID): " << "frag[" << ind << "].sid: " << frag[ind].sid << std::endl;
std::cout << "frPayload (frPayload Size): " << "frag[" << ind << "].frPayload: " << frag[ind].frPayload << std::endl;
std::cout << "frbt (Barrier Type): " << "frag[" << ind << "].frbt: " << frag[ind].frbt << std::endl;
std::cout << "FRrihsize (Ring Item Size): " << "frag[" << ind << "].FRrihsize: " << frag[ind].FRrihsize << std::endl;
std::cout << "FRrihtype (Ring Item Type): " << "frag[" << ind << "].FRrihtype: " << frag[ind].FRrihtype << std::endl;
std::cout << "FRribhsize (Body Header Size): " << "frag[" << ind << "].FRribhsize: " << frag[ind].FRribhsize << std::endl;
std::cout << "tmp (frPayload Timestamp): " << "frag[" << ind << "].tmp: " << frag[ind].tmp << std::endl;
std::cout << "sid2 (fragment payload Source ID): " << "frag[" << ind << "].sid2: " << frag[ind].sid2 << std::endl;
std::cout << "frbt2 (fragment payload Barrier Type): " << "frag[" << ind << "].frbt2: " << frag[ind].frbt2 << std::endl;
std::cout << "bsize (Body Size): " << "frag[" << ind << "].bsize: " << frag[ind].bsize << std::endl;
std::cout << "device (Device ID): " << "frag[" << ind << "].device: " << frag[ind].device << std::endl;
}

            temporary -= (48 + 2 * frag[ind].bsize);

            unsigned int subheader[HEADER_LENGTH];
            if (fread(subheader, sizeof(int) * HEADER_LENGTH, 1, fpr) != 1) break;

            Subevent& subevt = subevts[ind];
            subevt.chn = subheader[0] & 0xF;
            subevt.sln = (subheader[0] & 0xF0) >> 4;
            subevt.crn = (subheader[0] & 0xF00) >> 8;
            subevt.id = subevt.crn * MAX_BOARDS_PER_CRATE * MAX_CHANNELS_PER_BOARD + (subevt.sln - BOARD_START) * MAX_CHANNELS_PER_BOARD + subevt.chn;
            subevt.hlen = (subheader[0] & 0x1F000) >> 12;
            subevt.elen = (subheader[0] & 0x7FFE0000) >> 17;
            subevt.fcode = (subheader[0] & 0x80000000) >> 31;
            subevt.time = ((long long int)(subheader[2] & 0xFFFF) << 32) + subheader[1];
            cfdtimetemp = subheader[2] >> 16 & 0x3FFF;
            subevt.ctimef = (subheader[2] & 0x80000000) >> 31;
            cfd_forced = subheader[2] >> 16 & 0x8000;
            cfd_source = subheader[2] >> 16 & 0x4000;
            subevt.energy = (subheader[3] & 0xFFFF);
            subevt.trlen = (subheader[3] & 0x7FFF0000) >> 16;
            subevt.trwlen = subevt.trlen / 2;
            subevt.extra = (subheader[3] & 0x80000000) >> 31;


// Print the variables in frag[ind]
if(printOutputs){  
			std::cout << "channel: " << /* "subevt.chn = " << std::hex << subheader[0] << " & 0xF is "  << */std::dec << subevt.chn << std::endl;
			std::cout << "slot: " << /* "subevt.slot = (" << std::hex << subheader[0] << " & 0xF0) >> 4 is " << */std::dec << subevt.sln << std::endl;
			std::cout << "crn: " << /* "subevt.crn = (" << std::hex << subheader[0] << " & 0xF00) >> 8 is " << */std::dec << subevt.crn << std::endl;  
			std::cout << "id: " << /*"subevt.id = " << */subevt.id << std::endl;
			std::cout << "header length: " << /*"subevt.hlen = (" << std::hex << subheader[0] << " & 0x1F000) >> 12 is " << */std::dec << subevt.hlen << std::endl;
			std::cout << "event length: " << /*"subevt.elen = (" << std::hex << subheader[0] << " & 0x7FFE0000) >> 17 is " << */std::dec << subevt.elen << std::endl;
			std::cout << "finish code (1 if piled up): " << /*"subevt.fcode = (" << std::hex << subheader[0] << " & 0x80000000) >> 31 is " << */std::dec << subevt.fcode << std::endl;
			std::cout << "time: " << /*"subevt.time = " << */subevt.time << std::endl;
//			std::cout << "high-order timestamp: " << "subevt[" << ind << "].ctime = (" << std::hex << sub[2] << "& 0x7FFF0000) >> 16 is " << std::dec << subevt[0].ctime << std::endl;
			std::cout << "cfdtimetemp = " << /*std:: hex << subheader[2] << ">> 16 & " << 0x3FFF << " is " << */ std::dec << cfdtimetemp << std::endl;
//			std::cout << "cfd interpolation: " << "subevt[" << ind << "].ctimef = (" << std::hex << sub[2] << "& 0x80000000) >> 31 is " << std::dec << subevt[ind].ctimef << std::endl;
			std::cout << "cfd_forced = " << /*std:: hex << subheader[2] << ">> 16 & " << 0x8000 << " is "<< */std::dec << cfd_forced << std::endl;
			std::cout << "cfd_source = " << /*std:: hex << subheader[2] << ">> 16 & " << 0x4000 << " is " << */std::dec << cfd_source << std::endl;
			std::cout << "energy: " << /*"subevt.energy (" << std::hex << subheader[3] << " & 0xFFFF) is " << */std::dec << subevt.energy << std::endl; 
			std::cout << "trace length " << /*"subevt.trlen (" << std::hex << subheader[3] << " & 0x7FFF0000) >> 16 is " << */std::dec << subevt.trlen << std::endl;
			std::cout << "trace length in words: " << /*"subevt.trwlen is " << */subevt.trwlen << std::endl;
			std::cout << "extra " << /*"subevt.extra (" << std::hex << subheader[3] << " & 0x80000000) >> 31 is " << */std::dec << subevt.extra << std::endl;     
			std::cout << "Temporary 2: " << temporary << std::endl;  

}

	e_cal->Fill(subevt.energy, subevt.id);
	ID->Fill(subevt.id);

// Fill histograms only for selected detector IDs
if (subevt.id >= 48 && subevt.id <= 133) {
int index = subevt.id - 48;

// Guard: Only proceed for valid range
if (index < 0 || index >= 86) {
    continue; // Ignore IDs outside 256–341
}

// Guard: Skip excluded IDs (you already do this in initializeHistograms)
if (subevt.id == 57 || subevt.id == 58 ||
    (subevt.id >= 60 && subevt.id < 64) ||
    subevt.id == 72 || subevt.id == 73 || subevt.id == 74 ||
    (subevt.id >= 76 && subevt.id < 80) ||
    subevt.id == 92 || subevt.id == 93 ||
    (subevt.id >= 105 && subevt.id < 132)) {
    continue;
}

// Final guard before fill
if (hge_eraw[index] != nullptr) {
    hge_eraw[index]->Fill(subevt.energy);
} else {
    std::cerr << "Warning: Tried to fill uninitialized histogram for det ID = "
              << subevt.id << ", index = " << index << std::endl;
}

}

// LaBr

// Fill histograms only for selected detector IDs
if (subevt.id >= 176 && subevt.id <= 195) {
int index = subevt.id - 176;

// Guard: Only proceed for valid range
if (index < 0 || index >= 20) {
    continue; // 
}

// Final guard before fill
if (hla_eraw[index] != nullptr) {
    hla_eraw[index]->Fill(subevt.energy);
} else {
    std::cerr << "Warning: Tried to fill uninitialized histogram for det ID = "
              << subevt.id << ", index = " << index << std::endl;
}

}


            if (subevt.hlen == HEADER_LENGTH && subevt.trwlen == 0) {
                ind = ind + 1;
                continue;
            }

            fseek(fpr, -sizeof(int) * HEADER_LENGTH, SEEK_CUR);
            if (fread(sub, sizeof(int) * subevt.elen, 1, fpr) != 1) break;

            k = 0;
            for (i = subevt.hlen; i < subevt.elen; i++) {
                subevt.tr[i - subevt.hlen + k] = sub[i] & 0x3FFF;
                subevt.tr[i - subevt.hlen + k + 1] = (sub[i] >> 16) & 0x3FFF;
                k = k + 1;
            }

            if (subevt.hlen == 8 || subevt.hlen == 16) {
                for (i = 4; i < 8; i++) {
                    subevt.esum[i - 4] = sub[i];
                }
            }

            if (subevt.hlen == 12) {
                for (i = 4; i < 12; i++) {
                    subevt.qsum[i - 4] = sub[i];
                }
            }

            if (subevt.hlen == 16) {
                for (i = 8; i < 16; i++) {
                    subevt.qsum[i - 8] = sub[i];
                }
            }

            ind++;
        }

        evt2root(ind, subevts, pxiData, Pixie16);
//std::cout<< "ind: " << ind << " sizeof(subevts) "<< sizeof(subevts) << std::endl;
    }
//    std::cout << "Size of Fragment: " << sizeof(Fragment) << " bytes" << std::endl;
}


