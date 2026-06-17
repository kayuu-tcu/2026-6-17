void Zsiga()
{
    TFile* file = TFile::Open("Edeposit_F11IC.root");
    TTree* tree = (TTree*)file->Get("tree");

    // 能量沉积总和
    tree->SetAlias("Edep_sum",
                   "Edep0 + Edep1 + Edep2 + Edep3 + Edep4 + Edep5");

    std::vector<double> z_vec;
    std::vector<double> z_sigma_vec;      // σ_Z
    std::vector<double> z_sigma_err_vec;

    // ===== 参考 Z = 40 =====
    TCut ref_cut = "Z == 40";

    TH1D *h_ref = new TH1D("h_ref", "", 1000, 0, 3000);

    tree->Draw("Edep_sum>>h_ref", ref_cut, "goff");

    double Edep_ref =
        h_ref->GetBinCenter(h_ref->GetMaximumBin());

    std::cout << "Reference Edep (Z=40) = "
              << Edep_ref << std::endl;

    delete h_ref;

    // ===== 循环不同 Z =====
    for (int z = 25; z <= 60; z++)
    {
        // cut
        TCut cut = Form("Z == %d", z);

        TString hname = Form("h_%d", z);

        TH1D *h = new TH1D(hname, "", 1000, 0, 3000);

        // 填充能量沉积
        tree->Draw(Form("Edep_sum>>%s", hname.Data()),
                   cut,
                   "goff");

        double Edep_peak =
            h->GetBinCenter(h->GetMaximumBin());

        // 用 ΔE ∝ Z² 反推 Z
        double Z_calc =
            40.0 * sqrt(Edep_peak / Edep_ref);

        // 高斯拟合
        TF1 *gaus =
            new TF1("gaus",
                     "gaus",
                     Edep_peak - 50,
                     Edep_peak + 50);

        gaus->SetParameters(h->GetMaximum(),
                            Edep_peak,
                            5.0);

        h->Fit(gaus, "QRL");

        TF1 *fitFunc = h->GetFunction("gaus");

        if (!fitFunc)
        {
            std::cout << "Z = "
                      << z
                      << " Fit failed!"
                      << std::endl;

            delete h;
            delete gaus;

            continue;
        }

        // 拟合参数
        double mean      = fitFunc->GetParameter(1);
        double sigma     = fitFunc->GetParameter(2);

        double mean_err  = fitFunc->GetParError(1);
        double sigma_err = fitFunc->GetParError(2);

        // ====================================================
        // σ_Z = (Z/2) × (σ_E / E)
        // ====================================================

        double z_sigma =
            0.5 * z * (sigma / mean);

        double z_sigma_err =
            z_sigma *
            sqrt(pow(sigma_err / sigma, 2)
               + pow(mean_err / mean, 2));

        // 存储
        z_vec.push_back(z);

        z_sigma_vec.push_back(z_sigma);

        z_sigma_err_vec.push_back(z_sigma_err);

        // 输出
        std::cout
            << "Z = " << z
            << "  Mean = " << mean
            << " ± " << mean_err
            << "  Sigma = " << sigma
            << " ± " << sigma_err
            << "  Z_calc = " << Z_calc
            << "  sigma_Z = "
            << z_sigma
            << " ± "
            << z_sigma_err
            << std::endl;

        delete h;
        delete gaus;
    }

    // ====================================================
    // 画图
    // ====================================================

    TCanvas *c1 =
        new TCanvas("c1",
                    "Z Sigma vs Z",
                    800,
                    600);

    TGraphErrors *gr =
        new TGraphErrors(z_vec.size(),
                         &z_vec[0],
                         &z_sigma_vec[0],
                         nullptr,
                         &z_sigma_err_vec[0]);

    gr->SetTitle("Z Sigma from Energy Loss P10;Atomic Number Z;#sigma_{Z}");

    gr->SetMarkerStyle(20);

    gr->SetMarkerColor(kBlue);

    gr->SetLineColor(kBlue);

    gr->SetLineWidth(2);

    gr->Draw("AP");
}