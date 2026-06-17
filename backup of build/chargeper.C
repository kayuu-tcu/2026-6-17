void chargeper(int z = 59, const char* filename = "Edeposit29-60.root")
{
    TFile* file = TFile::Open(filename);
    if (file == nullptr || file->IsZombie()) {
        Error("chargeper", "Cannot open file: %s", filename);
        return;
    }

    TTree* tree = (TTree*)file->Get("tree");
    if (tree == nullptr) {
        Error("chargeper", "Cannot find TTree named tree in %s", filename);
        return;
    }

    const int nSeg = 6;
    const int dqMin = 0;
    const int dqMax = 6;
    const int nDQ = dqMax - dqMin + 1;

    TCut cut = Form("Z == %d", z);

    gStyle->SetOptStat(0);

    TCanvas* c1 = new TCanvas("c_chargeper", "Charge-state percentage", 900, 650);
    c1->SetGrid();
    c1->SetRightMargin(0.22);

    TH1D* hDQ[nDQ];
    const int colors[nDQ] = {
        kBlack, kRed, kBlue, kGreen + 2, kMagenta, kOrange + 1, kCyan + 2
    };

    for (int dq = dqMin; dq <= dqMax; ++dq) {
        const int idx = dq - dqMin;
        hDQ[idx] = new TH1D(Form("hper_dq%d", dq),
                            Form("Charge-state percentage for Z=%d;Segment;Percentage (%%)", z),
                            nSeg, -0.5, nSeg - 0.5);
        hDQ[idx]->SetLineColor(colors[idx]);
        hDQ[idx]->SetLineWidth(2);
        hDQ[idx]->SetMarkerColor(colors[idx]);
        hDQ[idx]->SetMarkerStyle(20 + idx);
        hDQ[idx]->SetMarkerSize(0.9);

        for (int seg = 0; seg < nSeg; ++seg) {
            hDQ[idx]->GetXaxis()->SetBinLabel(seg + 1, Form("seg%d", seg));
        }
    }

    double ymax = 0.0;
    TH1D* hSeg[nSeg];
    for (int seg = 0; seg < nSeg; ++seg) {
        hSeg[seg] = new TH1D(Form("hseg%d", seg),
                             Form("Z-Q for seg%d;Z-Q;Counts", seg),
                             nDQ, dqMin - 0.5, dqMax + 0.5);

        tree->Draw(Form("%d-QEnter%d>>hseg%d", z, seg, seg), cut, "goff");

        const double total = hSeg[seg]->Integral();
        if (total > 0.0) {
            hSeg[seg]->Scale(100.0 / total);
        }

        for (int dq = dqMin; dq <= dqMax; ++dq) {
            const int idx = dq - dqMin;
            const double percentage = hSeg[seg]->GetBinContent(hSeg[seg]->FindBin(dq));
            hDQ[idx]->SetBinContent(seg + 1, percentage);
            if (percentage > ymax) {
                ymax = percentage;
            }
        }
    }

    hDQ[0]->SetMaximum(ymax * 1.25);
    hDQ[0]->SetMinimum(0.0);
    hDQ[0]->Draw("hist p");
    for (int idx = 1; idx < nDQ; ++idx) {
        hDQ[idx]->Draw("hist p same");
    }

    TLegend* leg = new TLegend(0.80, 0.55, 0.98, 0.88);
    for (int dq = dqMin; dq <= dqMax; ++dq) {
        const int idx = dq - dqMin;
        leg->AddEntry(hDQ[idx], Form("Z-Q=%d", dq), "lp");
    }
    leg->Draw();

    printf("\nCharge-state percentage for Z=%d from %s\n", z, filename);
    printf("seg");
    for (int dq = dqMin; dq <= dqMax; ++dq) {
        printf("    Z-Q=%d", dq);
    }
    printf("\n");

    for (int seg = 0; seg < nSeg; ++seg) {
        printf("seg%d", seg);
        for (int dq = dqMin; dq <= dqMax; ++dq) {
            const int idx = dq - dqMin;
            printf("  %8.3f", hDQ[idx]->GetBinContent(seg + 1));
        }
        printf("\n");
    }
}
