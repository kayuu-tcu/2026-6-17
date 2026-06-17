void dep()
{

TFile* f = TFile::Open("Edeposit.root");
TTree* tree = (TTree*)f->Get("tree");
TCut Z = "Z == 26";
TCut A = "A == 57";
tree->SetAlias("N","A - Z");

//tree->Draw("Edep>>h(1000, 0, 1000)");
tree->SetAlias("Edep_sum","Edep0 + Edep1 + Edep2 + Edep3 + Edep4 + Edep5");
tree->SetAlias("IonEdep_sum","IonEdep0 + IonEdep1 + IonEdep2 + IonEdep3 + IonEdep4 + IonEdep5");
tree->SetAlias("e_Edep_sum","ElecEdep0 + ElecEdep1 + ElecEdep2 + ElecEdep3 + ElecEdep4 + ElecEdep5");
//tree->Draw("Edep_sum>>h(1000, 0, 1000)");
//tree->Draw("Edep2>>h(1000, 0, 100)");
//tree->Draw("IonEdep_sum>>h(1000, 0, 500)");
//tree->Draw("Edep_sum>>h(1000, 100, 300)");
//tree->Draw("Edep0:Edep4>>h(1000,15, 60, 1000, 15, 60)","","COLZ");
//tree->Print();
//tree->Scan("Z");
//tree->Draw("EnterX5:EnterY5>>h(1000, -1, 1, 1000, -1, 1)","","COLZ");
//tree->Draw("EnterBeta0:EnterBeta3>>h(1000, 0.62, 0.623, 1000, 0.622, 0.624)","","COLZ");
//tree->Draw("EnterBeta4:Edep4>>h(1000, 20, 30, 1000, 0.620, 0.622)","","COLZ");
//tree->Draw("tof");
//tree->Draw("Z>>h(100, 0, 61)");
//tree->Draw("Z:N>>h(100, 0, 40, 100, 0, 40)","","COLZ");
//tree->Draw("e_Init>>h(1000, 0.0001, 0.01)");
//tree->Draw("EnterEnergy-ExitEnergy>>h(1000, 50, 1000)");



//tree->Draw("InitialEnergy>>h(1000, 13130, 13140)");
//tree->Draw("EnterEnergy>>h(1000, 13000, 93140)");
//tree->Draw("ExitEnergy>>h(1000, 12700, 13130)");
//tree->Draw("e_fEdep>>h(1000, 0, 300)");
//tree->Draw("Edep:e_fEdep>>h(1000, 0, 50, 1000, 0, 100)","","COLZ");
}