cd build
cmake ../AnalysisZipFramework
make


./analysis -r  200137  --analysis-config config/analyses/muon_neutrino.yaml -o 200137.old.root --isMC &
./analysis -r  200138  --analysis-config config/analyses/muon_neutrino.yaml -o 200138.old.root --isMC &
./analysis -r  200139  --analysis-config config/analyses/muon_neutrino.yaml -o 200139.old.root --isMC &
./analysis -r  200140  --analysis-config config/analyses/muon_neutrino.yaml -o 200140.old.root --isMC &
./analysis -r  200141  --analysis-config config/analyses/muon_neutrino.yaml -o 200141.old.root --isMC &
./analysis -r  200142  --analysis-config config/analyses/muon_neutrino.yaml -o 200142.old.root --isMC &
./analysis -r  200143  --analysis-config config/analyses/muon_neutrino.yaml -o 200143.old.root --isMC &
./analysis -r  200144  --analysis-config config/analyses/muon_neutrino.yaml -o 200144.old.root --isMC &
./analysis -r  200145  --analysis-config config/analyses/muon_neutrino.yaml -o 200145.old.root --isMC &
./analysis -r  200146  --analysis-config config/analyses/muon_neutrino.yaml -o 200146.old.root --isMC &
./analysis -r  200147  --analysis-config config/analyses/muon_neutrino.yaml -o 200147.old.root --isMC &
./analysis -r  200172  --analysis-config config/analyses/muon_neutrino.yaml -o 200172.old.root --isMC &
./analysis -r  200173  --analysis-config config/analyses/muon_neutrino.yaml -o 200173.old.root --isMC &
./analysis -r  200174  --analysis-config config/analyses/muon_neutrino.yaml -o 200174.old.root --isMC &
./analysis -r  200175  --analysis-config config/analyses/muon_neutrino.yaml -o 200175.old.root --isMC &
./analysis -r  200176  --analysis-config config/analyses/muon_neutrino.yaml -o 200176.old.root --isMC &
./analysis -r  200177  --analysis-config config/analyses/muon_neutrino.yaml -o 200177.old.root --isMC &
./analysis -r  200178  --analysis-config config/analyses/muon_neutrino.yaml -o 200178.old.root --isMC &
./analysis -r  200179  --analysis-config config/analyses/muon_neutrino.yaml -o 200179.old.root --isMC &
./analysis -r  200180  --analysis-config config/analyses/muon_neutrino.yaml -o 200180.old.root --isMC &
./analysis -r  200181  --analysis-config config/analyses/muon_neutrino.yaml -o 200181.old.root --isMC &
./analysis -r  200182  --analysis-config config/analyses/muon_neutrino.yaml -o 200182.old.root --isMC &
./analysis -r  200183  --analysis-config config/analyses/muon_neutrino.yaml -o 200183.old.root --isMC &
wait

./analysis -r  2001371  --analysis-config config/analyses/muon_neutrino.yaml -o 200137.new.root --isMC &
./analysis -r  2001381  --analysis-config config/analyses/muon_neutrino.yaml -o 200138.new.root --isMC &
./analysis -r  2001391  --analysis-config config/analyses/muon_neutrino.yaml -o 200139.new.root --isMC &
./analysis -r  2001401  --analysis-config config/analyses/muon_neutrino.yaml -o 200140.new.root --isMC &
./analysis -r  2001411  --analysis-config config/analyses/muon_neutrino.yaml -o 200141.new.root --isMC &
./analysis -r  2001421  --analysis-config config/analyses/muon_neutrino.yaml -o 200142.new.root --isMC &
./analysis -r  2001431  --analysis-config config/analyses/muon_neutrino.yaml -o 200143.new.root --isMC &
./analysis -r  2001441  --analysis-config config/analyses/muon_neutrino.yaml -o 200144.new.root --isMC &
./analysis -r  2001451  --analysis-config config/analyses/muon_neutrino.yaml -o 200145.new.root --isMC &
./analysis -r  2001461  --analysis-config config/analyses/muon_neutrino.yaml -o 200146.new.root --isMC &
./analysis -r  2001471  --analysis-config config/analyses/muon_neutrino.yaml -o 200147.new.root --isMC &
./analysis -r  2001721  --analysis-config config/analyses/muon_neutrino.yaml -o 200172.new.root --isMC &
./analysis -r  2001731  --analysis-config config/analyses/muon_neutrino.yaml -o 200173.new.root --isMC &
./analysis -r  2001741  --analysis-config config/analyses/muon_neutrino.yaml -o 200174.new.root --isMC &
./analysis -r  2001751  --analysis-config config/analyses/muon_neutrino.yaml -o 200175.new.root --isMC &
./analysis -r  2001761  --analysis-config config/analyses/muon_neutrino.yaml -o 200176.new.root --isMC &
./analysis -r  2001771  --analysis-config config/analyses/muon_neutrino.yaml -o 200177.new.root --isMC &
./analysis -r  2001781  --analysis-config config/analyses/muon_neutrino.yaml -o 200178.new.root --isMC &
./analysis -r  2001791  --analysis-config config/analyses/muon_neutrino.yaml -o 200179.new.root --isMC &
./analysis -r  2001801  --analysis-config config/analyses/muon_neutrino.yaml -o 200180.new.root --isMC &
./analysis -r  2001811  --analysis-config config/analyses/muon_neutrino.yaml -o 200181.new.root --isMC &
./analysis -r  2001821  --analysis-config config/analyses/muon_neutrino.yaml -o 200182.new.root --isMC &
./analysis -r  2001831  --analysis-config config/analyses/muon_neutrino.yaml -o 200183.new.root --isMC &

wait

hadd -f 2024_CaloNu.old.root                       200139.old.root 200140.old.root 200146.old.root &
hadd -f 2024_CaloNu.new.root                       200139.new.root 200140.new.root 200146.new.root &

hadd -f 2024_CaloNu.FTF_BIC.old.root               200172.old.root 200173.old.root 200174.old.root &
hadd -f 2024_CaloNu.FTF_BIC.new.root               200172.new.root 200173.new.root 200174.new.root &

hadd -f 2024_CaloNu.FTFP_INCLXX.old.root           200175.old.root 200176.old.root 200177.old.root &
hadd -f 2024_CaloNu.FTFP_INCLXX.new.root           200175.new.root 200176.new.root 200177.new.root &

hadd -f 2024_CaloNu.FTFP_BERT_HP_JEFF33.old.root   200178.old.root 200179.old.root 200180.old.root &
hadd -f 2024_CaloNu.FTFP_BERT_HP_JEFF33.new.root   200178.new.root 200179.new.root 200180.new.root &

hadd -f 2024_CaloNu.FTFP_BERT_HP_ENDFB8.old.root   200181.old.root 200182.old.root 200183.old.root &
hadd -f 2024_CaloNu.FTFP_BERT_HP_ENDFB8.new.root   200181.new.root 200182.new.root 200183.new.root &

wait