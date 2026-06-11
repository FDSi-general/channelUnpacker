// pxitree.h - Header file for the PXI data
#ifndef PXITREE_H
#define PXITREE_H

#include <string>
#include "TH1.h"
#include "TH2.h"

// Declare histograms as extern to avoid multiple definitions
extern TH2D* e_cal;
extern TH1D* ID;
extern TH1D* hge_eraw[112]; // Array for histograms
extern TH1D* hla_eraw[20]; // Array for histograms

void initializeHistograms();  // Function to initialize histograms
void initializeHistogramsLa();  // Function to initialize histograms

#define MAX_CHANNELS 832

class PXIData {
public:
    int mult;   // An integer representing the multiplicity, i.e., the number of valid channels in a given event.
    char chn[MAX_CHANNELS];
    char sln[MAX_CHANNELS];
    char crn[MAX_CHANNELS];
    int id[MAX_CHANNELS];
    int hlen[MAX_CHANNELS];
    int elen[MAX_CHANNELS];
    int trlen[MAX_CHANNELS];
    int trwlen[MAX_CHANNELS];
    unsigned int energy[MAX_CHANNELS];
    int fcode[MAX_CHANNELS];
    long long int pxitime[MAX_CHANNELS];
    unsigned int cfdtime[MAX_CHANNELS];
    char cfdtimef[MAX_CHANNELS];
    int extra[MAX_CHANNELS];

    PXIData();
    void reset();
};
#endif // PXITREE_H

