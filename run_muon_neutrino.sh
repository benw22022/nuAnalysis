#!/bin/bash
# Run the analysis on all MC samples (--isMC), then merge the outputs per sample.
# Replaces run_MC_truth.sh and run_MC_asimov.sh: the MC truth selection (signal / background)
# is now done with the MC categories (config/categories.yaml), so one MC mode covers both.

cd build
cmake ../AnalysisZipFramework
make

# Each run appears once (two parallel jobs writing the same output file would corrupt it)

./analysis -r 200093 --analysis-config config/analyses/muon_neutrino.yaml -o 200093.bck.root --isMC &
./analysis -r 200094 --analysis-config config/analyses/muon_neutrino.yaml -o 200094.bck.root --isMC &
./analysis -r 200100 --analysis-config config/analyses/muon_neutrino.yaml -o 200100.bck.root --isMC &

# 2024 CaloNu
./analysis -r 2001391 --analysis-config config/analyses/muon_neutrino.yaml -o 200139.bck.root --isMC &
./analysis -r 2001401 --analysis-config config/analyses/muon_neutrino.yaml -o 200140.bck.root --isMC &
./analysis -r 2001461 --analysis-config config/analyses/muon_neutrino.yaml -o 200146.bck.root --isMC &

./analysis -r 200139 --analysis-config config/analyses/muon_neutrino.yaml -o 200139.old.bck.root --isMC &
./analysis -r 200140 --analysis-config config/analyses/muon_neutrino.yaml -o 200140.old.bck.root --isMC &
./analysis -r 200146 --analysis-config config/analyses/muon_neutrino.yaml -o 200146.old.bck.root --isMC &

# 2022-23 / 2024 no CaloNu
./analysis -r 200082 --analysis-config config/analyses/muon_neutrino.yaml -o 200082.bck.root --isMC &
./analysis -r 200083 --analysis-config config/analyses/muon_neutrino.yaml -o 200083.bck.root --isMC &
./analysis -r 200089 --analysis-config config/analyses/muon_neutrino.yaml -o 200089.bck.root --isMC &
wait

# ── Merge per sample (from run_MC_truth.sh) ──────────────────────────────────
hadd -f 2024_noCaloNu.bck.root                     200093.bck.root 200094.bck.root 200100.bck.root &
hadd -f 2024_CaloNu.bck.root                       200139.bck.root 200140.bck.root 200146.bck.root &
hadd -f 2022_2023.bck.root                         200082.bck.root 200083.bck.root 200089.bck.root &
hadd -f 2024_CaloNu.old.bck.root                       200139.old.bck.root 200140.old.bck.root 200146.old.bck.root &
wait

