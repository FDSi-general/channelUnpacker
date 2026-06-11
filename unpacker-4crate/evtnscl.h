// evtnscl.h - Header file
#ifndef EVTNSCL_H
#define EVTNSCL_H

#include "TTree.h"
#include "pxitree.h"
#include <iostream>

#define HEADER_LENGTH 4     // unit = words with 4 bytes per word
#define MAX_CRATES 4
#define MAX_BOARDS_PER_CRATE 13
#define MAX_CHANNELS_PER_BOARD 16
#define BOARD_START 2
#define MAX_ID MAX_CRATES * MAX_BOARDS_PER_CRATE * MAX_CHANNELS_PER_BOARD

class Subevent {
public:
    int chn;
    int sln;
    int crn;
    int id;
    int hlen;
    int elen;
    int trlen;          // number of samples
    int trwlen;         // number of words (two samples per word)
    int fcode;          // pileup flag
    long long int time;
    unsigned int ctime;
    char ctimef;
    unsigned int energy;
    int extra;
    short tr[4096];
    int esum[4];
    int qsum[8];

    Subevent();
};

class Fragment {
public:
    long long int frtmp;
    int sid;
    int frPayload;
    int frbt;
    int FRrihsize;
    int FRrihtype;
    int FRribhsize;
    long long int tmp;
    int sid2;
    int frbt2;
    int bsize;
    int device;

    Fragment();
};

void evtreader(unsigned int sub[], Subevent subevts[],  PXIData& pxiData, FILE* fpr, TTree* Pixie16, double percentage, bool printOutputs);

#endif // EVTNSCL_H

