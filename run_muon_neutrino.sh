#!/bin/bash
# Run the analysis on all MC samples (--isMC), then merge the outputs per sample.

cd build
cmake ../AnalysisZipFramework
make

#2 024 no CaloNu
./analysis -r 200093 --analysis-config config/analyses/muon_neutrino.yaml -o 200093.root --isMC &
./analysis -r 200094 --analysis-config config/analyses/muon_neutrino.yaml -o 200094.root --isMC &
./analysis -r 200100 --analysis-config config/analyses/muon_neutrino.yaml -o 200100.root --isMC &

# 2024 CaloNu
./analysis -r 200139 --analysis-config config/analyses/muon_neutrino.yaml -o 200139.root --isMC &
./analysis -r 200140 --analysis-config config/analyses/muon_neutrino.yaml -o 200140.root --isMC &
./analysis -r 200146 --analysis-config config/analyses/muon_neutrino.yaml -o 200146.root --isMC &

# 2022-23
./analysis -r 200082 --analysis-config config/analyses/muon_neutrino.yaml -o 200082.root --isMC &
./analysis -r 200083 --analysis-config config/analyses/muon_neutrino.yaml -o 200083.root --isMC &
./analysis -r 200089 --analysis-config config/analyses/muon_neutrino.yaml -o 200089.root --isMC &
wait

# ── Merge per sample ──────────────────────────────────
hadd -f 2024_noCaloNu.root                     200093.root 200094.root 200100.root &
hadd -f 2024_CaloNu.root                       200139.root 200140.root 200146.root &
hadd -f 2022_2023.root                         200082.root 200083.root 200089.root &
wait

