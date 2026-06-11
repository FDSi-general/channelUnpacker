// pxitree.cpp - Implementation file for PXIData
#include "pxitree.h"
#include<iostream>

// Global histograms
TH2D* e_cal = new TH2D("e_cal", "ID vs Energy", 15000, 0, 15000, 832, 0, 832);
TH1D* ID = new TH1D("ID", "ID", 832, 0, 832);
TH1D* hge_eraw[112] = {nullptr};
TH1D* hla_eraw[20] = {nullptr};

void initializeHistograms() {
    for (int det_id = 48; det_id <= 133; det_id++) {
        // Skip histograms for unwanted detector IDs
        if (det_id == 57 || det_id == 57 ||
            (det_id >= 60 && det_id < 64) ||
            det_id == 72 || det_id == 73 || det_id == 74 ||
            (det_id >= 76 && det_id < 80) ||
            det_id == 92 || det_id == 93 ||
            (det_id >= 105 && det_id < 132)) {
            continue;
        }

        int index = det_id - 48;
        std::string hist_name = "hge_eraw_" + std::to_string(det_id);
        std::string hist_title = "Energy for Detector ID " + std::to_string(det_id);
        hge_eraw[index] = new TH1D(hist_name.c_str(), hist_title.c_str(), 10000, 0, 10000);

// std::cout << "Histogram initialization completed." << std::endl;

    }
}

void initializeHistogramsLa() {
    for (int det_id = 176; det_id <= 195; det_id++) {

        int index = det_id - 176;
        std::string hist_name = "hla_eraw_" + std::to_string(det_id);
        std::string hist_title = "Energy for Detector ID " + std::to_string(det_id);
        hla_eraw[index] = new TH1D(hist_name.c_str(), hist_title.c_str(), 65000, 0, 65000);

// std::cout << "Histogram initialization completed." << std::endl;

    }
}

PXIData::PXIData() {
    reset();
}

void PXIData::reset() {
    mult = 0;
    std::fill_n(chn, MAX_CHANNELS, 0);
    std::fill_n(sln, MAX_CHANNELS, 0);
    std::fill_n(crn, MAX_CHANNELS, 0);
    std::fill_n(id, MAX_CHANNELS, 0);
    std::fill_n(hlen, MAX_CHANNELS, 0);
    std::fill_n(elen, MAX_CHANNELS, 0);
    std::fill_n(trlen, MAX_CHANNELS, 0);
    std::fill_n(trwlen, MAX_CHANNELS, 0);
    std::fill_n(energy, MAX_CHANNELS, 0);
    std::fill_n(fcode, MAX_CHANNELS, 0);
    std::fill_n(pxitime, MAX_CHANNELS, 0);
    std::fill_n(cfdtime, MAX_CHANNELS, 0);
    std::fill_n(cfdtimef, MAX_CHANNELS, 0);
    std::fill_n(extra, MAX_CHANNELS, 0);
}


