// mainnscl.cpp - Main program implementation

#include <iostream>
#include <cstdio>
#include <cstdlib>
#include "evtnscl.h"
#include "pxitree.h"
#include "evt2root.h"
#include "TFile.h"
#include "TTree.h"

#define MAX_SUBEVENTS 1000

Subevent subevts[MAX_SUBEVENTS];  // Consistent with the original global array

int main(int argc, char* argv[]) {
    // Check for correct number of arguments
    if (argc < 5) {
        std::cerr << "Usage: " << argv[0] << " <input_file> <output_file> <percentage> <print_flag (1 or 0)>" << std::endl;
        return 1;
    }

    // Parse command-line arguments
    std::string input_file = argv[1];
    std::string output_file = argv[2];
    double percentage = std::stod(argv[3]);   // stod used to convert from string to double
    bool printOutputs = (std::atoi(argv[4]) == 1);

    FILE* fp = fopen(input_file.c_str(), "rb");
    if (!fp) {
        std::cerr << "Error opening input file: " << input_file << std::endl;
        return 1;
    }

    TFile* evt2root = new TFile(output_file.c_str(), "RECREATE");
    TTree* Pixie16 = new TTree("Pixie16", "Pixie16Tree");

    PXIData pxiData;

    Pixie16->Branch("mult", &pxiData.mult, "mult/I");
    Pixie16->Branch("chn", pxiData.chn, "chn[mult]/B");
    Pixie16->Branch("crn", pxiData.crn, "crn[mult]/B");
    Pixie16->Branch("sln", pxiData.sln, "sln[mult]/B");
    Pixie16->Branch("id", pxiData.id, "id[mult]/I");
    Pixie16->Branch("hlen", pxiData.hlen, "hlen[mult]/I");
    Pixie16->Branch("elen", pxiData.elen, "elen[mult]/I");
    Pixie16->Branch("trlen", pxiData.trlen, "trlen[mult]/I");
    Pixie16->Branch("trwlen", pxiData.trwlen, "trwlen[mult]/I");
    Pixie16->Branch("energy", pxiData.energy, "energy[mult]/i");
    Pixie16->Branch("fcode", pxiData.fcode, "fcode[mult]/I");
    Pixie16->Branch("pxitime", pxiData.pxitime, "pxitime[mult]/L");
    Pixie16->Branch("cfdtime", pxiData.cfdtime, "cfdtime[mult]/i");
    Pixie16->Branch("cfdtimef", pxiData.cfdtimef, "cfdtimef[mult]/B");
    Pixie16->Branch("extra", pxiData.extra, "extra[mult]/I");

    // Call histogram initialization BEFORE event processing
    initializeHistograms();
    initializeHistogramsLa();

//std::cout << "initializeHistograms() called" << std::endl;

    unsigned int sub[2016] = {0};

// std::cout << "Size of subevts array in main: " << sizeof(subevts) << " bytes" << std::endl;

    evtreader(sub, subevts, pxiData, fp, Pixie16, percentage, printOutputs);

//    std::cout << "Number of subevents processed: " << pxiData.mult << std::endl;
//    std::cout << "Number of subevents passed: sizeof(sub) " << sizeof(sub) << " sizeof(subevts) " << sizeof(subevts) << std::endl;

    evt2root->cd();

// Write histograms after the tree is written
for (int i = 0; i < 112; ++i) {
    if (hge_eraw[i] != nullptr) {
        hge_eraw[i]->Write();
    }
}

// Write histograms after the tree is written
for (int i = 0; i < 20; ++i) {
    if (hla_eraw[i] != nullptr) {
        hla_eraw[i]->Write();
    }
}


e_cal->Write();
ID->Write();

    Pixie16->Write();
    evt2root->Close();

    fclose(fp);
    return 0;
}

