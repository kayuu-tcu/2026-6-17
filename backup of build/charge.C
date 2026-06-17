void charge()
{
    TFile* file = TFile::Open("Edeposit29-60.root");
    TTree* tree = (TTree*)file->Get("tree");

    // 改这里可以选单个离子，比如 "Z == 92" 或 "Z == 92 && A == 238"
    double z = 59; // 
    TCut cut = Form("Z == %d", (int)z);


    TH1D* h0 = new TH1D("h0", "QEnter;Q;Counts", 100, z-3, z+3);
    TH1D* h1 = new TH1D("h1", "QEnter;Q;Counts", 100, z-3, z+3);
    TH1D* h2 = new TH1D("h2", "QEnter;Q;Counts", 100, z-3, z+3);
    TH1D* h3 = new TH1D("h3", "QEnter;Q;Counts", 100, z-3, z+3);
    TH1D* h4 = new TH1D("h4", "QEnter;Q;Counts", 100, z-3, z+3);
    TH1D* h5 = new TH1D("h5", "QEnter;Q;Counts", 100, z-3, z+3);

    tree->Draw("QEnter0>>h0", cut, "goff");
    tree->Draw("QEnter1>>h1", cut, "goff");
    tree->Draw("QEnter2>>h2", cut, "goff");
    tree->Draw("QEnter3>>h3", cut, "goff");
    tree->Draw("QEnter4>>h4", cut, "goff");
    tree->Draw("QEnter5>>h5", cut, "goff");

    h0->SetLineColor(kBlack);
    h1->SetLineColor(kRed);
    h2->SetLineColor(kBlue);
    h3->SetLineColor(kGreen + 2);
    h4->SetLineColor(kMagenta);
    h5->SetLineColor(kOrange + 1);

    h0->Draw("hist");
    h1->Draw("hist same");
    h2->Draw("hist same");
    h3->Draw("hist same");
    h4->Draw("hist same");
    h5->Draw("hist same");

    TLegend* leg = new TLegend(0.70, 0.65, 0.88, 0.88);
    leg->AddEntry(h0, "seg0", "l");
    leg->AddEntry(h1, "seg1", "l");
    leg->AddEntry(h2, "seg2", "l");
    leg->AddEntry(h3, "seg3", "l");
    leg->AddEntry(h4, "seg4", "l");
    leg->AddEntry(h5, "seg5", "l");
    leg->Draw();
}
