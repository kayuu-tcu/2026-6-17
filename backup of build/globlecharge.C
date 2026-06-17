void globlecharge(int dq = 0,
                  const char* filename = "Edeposit29-60.root",
                  int zMin = 29,
                  int zMax = 60)
{
    TFile* file = TFile::Open(filename);
    if (file == nullptr || file->IsZombie()) {
        Error("globlecharge", "Cannot open file: %s", filename);
        return;
    }

    TTree* tree = (TTree*)file->Get("tree");
    if (tree == nullptr) {
        Error("globlecharge", "Cannot find TTree named tree in %s", filename);
        return;
    }

    const int nSeg = 6;
    const int dqMin = 0;
    const int dqMax = 6;
    if (dq < dqMin || dq > dqMax) {
        Error("globlecharge", "dq must be between %d and %d", dqMin, dqMax);
        return;
    }

    gStyle->SetOptStat(0);

    TCanvas* c1 = new TCanvas("c_chargeper3d", "Charge-state percentage 3D", 1000, 750);
    c1->SetRightMargin(0.16);

    TH2D* h3d = new TH2D("h_chargeper3d",
                         Form("Charge-state percentage for Z-Q=%d;Z;Segment;Percentage (%%)", dq),
                         zMax - zMin + 1, zMin - 0.5, zMax + 0.5,
                         nSeg, -0.5, nSeg - 0.5);

    for (int seg = 0; seg < nSeg; ++seg) {
        h3d->GetYaxis()->SetBinLabel(seg + 1, Form("seg%d", seg));
    }

    for (int z = zMin; z <= zMax; ++z) {
        for (int seg = 0; seg < nSeg; ++seg) {
            const Long64_t total =
                tree->GetEntries(Form("Z == %d && QEnter%d >= %d && QEnter%d <= %d",
                                      z, seg, z - dqMax, seg, z));
            const Long64_t selected =
                tree->GetEntries(Form("Z == %d && QEnter%d == %d",
                                      z, seg, z - dq));

            double percentage = 0.0;
            if (total > 0) {
                percentage = 100.0 * selected / total;
            }

            h3d->SetBinContent(z - zMin + 1, seg + 1, percentage);
        }
    }

    h3d->SetMinimum(0.0);
    h3d->SetMaximum(100.0);
    h3d->Draw("LEGO2Z");

    printf("\nCharge-state percentage for Z-Q=%d from %s\n", dq, filename);
    printf("Z");
    for (int seg = 0; seg < nSeg; ++seg) {
        printf("      seg%d", seg);
    }
    printf("\n");

    for (int z = zMin; z <= zMax; ++z) {
        printf("%d", z);
        for (int seg = 0; seg < nSeg; ++seg) {
            printf("  %8.3f", h3d->GetBinContent(z - zMin + 1, seg + 1));
        }
        printf("\n");
    }
}
