namespace
{
struct ResolutionData
{
    std::vector<double> z;
    std::vector<double> resolution;
    std::vector<double> error;
};

ResolutionData GetResolutionData(const char* filename,
                                 const char* tag,
                                 int zMin,
                                 int zMax)
{
    ResolutionData data;

    TFile* file = TFile::Open(filename);
    if (file == nullptr || file->IsZombie()) {
        Error("EsigaCompare", "Cannot open file: %s", filename);
        return data;
    }

    TTree* tree = (TTree*)file->Get("tree");
    if (tree == nullptr) {
        Error("EsigaCompare", "Cannot find TTree named tree in %s", filename);
        file->Close();
        return data;
    }

    tree->SetAlias("Edep_sum",
                   "Edep0 + Edep1 + Edep2 + Edep3 + Edep4 + Edep5");

    std::cout << "\n===== " << tag << " : " << filename << " =====" << std::endl;

    for (int z = zMin; z <= zMax; ++z) {
        TCut cut = Form("Z == %d", z);
        TString hname = Form("h_%s_%d", tag, z);
        hname.ReplaceAll(" ", "_");

        TH1D* h = new TH1D(hname, "", 1000, 0, 3000);
        tree->Draw(Form("Edep_sum>>%s", hname.Data()), cut, "goff");

        if (h->GetEntries() <= 0) {
            std::cout << "Z = " << z << "  No entries" << std::endl;
            delete h;
            continue;
        }

        const double peak = h->GetBinCenter(h->GetMaximumBin());
        TString fname = Form("gaus_%s_%d", tag, z);
        fname.ReplaceAll(" ", "_");

        TF1* gaus = new TF1(fname, "gaus", peak - 50, peak + 50);
        gaus->SetParameters(h->GetMaximum(), peak, 5.0);

        h->Fit(gaus, "QRLN");

        const double mean = gaus->GetParameter(1);
        const double sigma = gaus->GetParameter(2);
        const double mean_err = gaus->GetParError(1);
        const double sigma_err = gaus->GetParError(2);

        if (mean <= 0.0 || sigma <= 0.0) {
            std::cout << "Z = " << z << "  Fit failed!" << std::endl;
            delete gaus;
            delete h;
            continue;
        }

        const double resolution = (sigma / mean) * 100.0;
        const double resolution_err =
            resolution * sqrt(pow(sigma_err / sigma, 2) + pow(mean_err / mean, 2));

        data.z.push_back(z);
        data.resolution.push_back(resolution);
        data.error.push_back(resolution_err);

        std::cout << "Z = " << z
                  << "  Mean = " << mean << " +/- " << mean_err
                  << "  Resolution = " << resolution << " +/- "
                  << resolution_err << " %"
                  << std::endl;

        delete gaus;
        delete h;
    }

    file->Close();
    return data;
}
}

void EsigaCompare(int zMin = 25,
                  int zMax = 60,
                  const char* chargeFile = "Edeposit.root",
                  const char* noChargeFile = "Edeposit_F3IC.root")
{
    gStyle->SetOptStat(0);

    ResolutionData charge =
        GetResolutionData(chargeFile, "Charge exchange", zMin, zMax);
    ResolutionData noCharge =
        GetResolutionData(noChargeFile, "No charge exchange", zMin, zMax);

    if (charge.z.empty() || noCharge.z.empty()) {
        Error("EsigaCompare", "No data to draw");
        return;
    }

    std::cout << "\n===== Difference: charge exchange - no charge exchange ====="
              << std::endl;
    for (size_t i = 0; i < charge.z.size(); ++i) {
        for (size_t j = 0; j < noCharge.z.size(); ++j) {
            if ((int)charge.z[i] != (int)noCharge.z[j]) {
                continue;
            }
            const double diff = charge.resolution[i] - noCharge.resolution[j];
            std::cout << "Z = " << (int)charge.z[i]
                      << "  Delta Resolution = " << diff << " %"
                      << std::endl;
        }
    }

    TCanvas* c1 = new TCanvas("c_EsigaCompare",
                              "Energy Resolution Comparison",
                              900,
                              650);
    c1->SetGrid();

    TGraphErrors* grCharge =
        new TGraphErrors(charge.z.size(),
                         &charge.z[0],
                         &charge.resolution[0],
                         nullptr,
                         &charge.error[0]);

    TGraphErrors* grNoCharge =
        new TGraphErrors(noCharge.z.size(),
                         &noCharge.z[0],
                         &noCharge.resolution[0],
                         nullptr,
                         &noCharge.error[0]);

    grCharge->SetTitle("Energy Resolution Comparison;Z;Resolution (%)");
    grCharge->SetMinimum(0.0);
    grCharge->SetMaximum(2.0);
    grCharge->SetMarkerStyle(20);
    grCharge->SetMarkerColor(kRed);
    grCharge->SetLineColor(kRed);
    grCharge->SetLineWidth(2);

    grNoCharge->SetMarkerStyle(21);
    grNoCharge->SetMarkerColor(kBlue);
    grNoCharge->SetLineColor(kBlue);
    grNoCharge->SetLineWidth(2);

    grCharge->Draw("AP");
    grCharge->GetXaxis()->SetLimits(zMin, zMax);
    grNoCharge->Draw("P same");

    TLegend* leg = new TLegend(0.56, 0.72, 0.88, 0.88);
    leg->AddEntry(grCharge, "with charge changing", "lp");
    leg->AddEntry(grNoCharge, "without charge changing", "lp");
    leg->Draw();
}
