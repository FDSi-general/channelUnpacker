// evt2root.h - Header file for evt2root function
#ifndef EVT2ROOT_H
#define EVT2ROOT_H

#include "pxitree.h"
#include "evtnscl.h"
#include "TTree.h"

// Function to process subevents and fill the TTree
void evt2root(int len, const Subevent subevts[], PXIData& pxiData, TTree* tree);

#endif // EVT2ROOT_H

