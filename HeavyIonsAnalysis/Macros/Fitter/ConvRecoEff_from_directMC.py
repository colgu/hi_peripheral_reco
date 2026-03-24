
import ROOT
from array import array

input_str = 'Chic_ConversionRecoStudy_vTest-bothDir_lambdaTheta1_0.00_lambdaTheta2_0.00.root'

inputFile = ROOT.TFile(input_str,"r")
outputFile = ROOT.TFile("output.root","recreate")

hist1D ={}
hist2D = {}


hist1D["pT_den"] = inputFile.Get("pT_conv_den")
hist1D["eta_den"] = inputFile.Get("eta_conv_den")

hist1D["pT"] = inputFile.Get("pT_conv_num")
hist1D["pT_veryLoose"] = inputFile.Get("pT_conv_num_veryLoose")
hist1D["pT_highPurity"] = inputFile.Get("pT_conv_num_highPurity")

hist1D["pT_Loose"] = inputFile.Get("pT_conv_num_Loose")
hist1D["pT_Medium"] = inputFile.Get("pT_conv_num_Medium")
hist1D["pT_Tight"] = inputFile.Get("pT_conv_num_Tight")

hist1D["eta"] = inputFile.Get("eta_conv_num")
hist1D["eta_veryLoose"] = inputFile.Get("eta_conv_num_veryLoose")
hist1D["eta_highPurity"] = inputFile.Get("eta_conv_num_highPurity")

hist1D["eta_Loose"] = inputFile.Get("eta_conv_num_Loose")
hist1D["eta_Medium"] = inputFile.Get("eta_conv_num_Medium")
hist1D["eta_Tight"] = inputFile.Get("eta_conv_num_Tight")

eff1D = {}

#double bins_pT_conv[] = {0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 5.0, 10.0};
#double bins_eta[] = { -2.4, -1.6, -1.0, 0.0 , 1.0, 1.6, 2.4 };

eff1D["pT"] = hist1D["pT"].Clone()#ROOT.TH1D("Eff_pT_veryLoose","Eff_pT_veryLoose",)
eff1D["pT"].SetName("RecoEff_pT")
eff1D["pT"].Divide(hist1D["pT_den"])#(hist1D["pT_veryLoose"], hist1D["pT"], 1, 1, "B")

eff1D["pT_veryLoose"] = hist1D["pT_veryLoose"].Clone()#ROOT.TH1D("Eff_pT_veryLoose","Eff_pT_veryLoose",)
eff1D["pT_veryLoose"].SetName("Eff_pT_veryLoose")
eff1D["pT_veryLoose"].Divide(hist1D["pT"])#(hist1D["pT_veryLoose"], hist1D["pT"], 1, 1, "B")

eff1D["pT_highPurity"] = hist1D["pT_highPurity"].Clone()#ROOT.TH1D("Eff_pT_veryLoose","Eff_pT_veryLoose",)
eff1D["pT_highPurity"].SetName("Eff_pT_highPurity")
eff1D["pT_highPurity"].Divide(hist1D["pT"])#(hist1D["pT_veryLoose"], hist1D["pT"], 1, 1, "B")

eff1D["pT_Loose"] = hist1D["pT_Loose"].Clone()#ROOT.TH1D("Eff_pT_veryLoose","Eff_pT_veryLoose",)
eff1D["pT_Loose"].SetName("Eff_pT_Loose")
eff1D["pT_Loose"].Divide(hist1D["pT"])#(hist1D["pT_veryLoose"], hist1D["pT"], 1, 1, "B")

eff1D["pT_Medium"] = hist1D["pT_Medium"].Clone()#ROOT.TH1D("Eff_pT_veryLoose","Eff_pT_veryLoose",)
eff1D["pT_Medium"].SetName("Eff_pT_Medium")
eff1D["pT_Medium"].Divide(hist1D["pT"])#(hist1D["pT_veryLoose"], hist1D["pT"], 1, 1, "B")

eff1D["pT_Tight"] = hist1D["pT_Tight"].Clone()#ROOT.TH1D("Eff_pT_veryLoose","Eff_pT_veryLoose",)
eff1D["pT_Tight"].SetName("Eff_pT_Tight")
eff1D["pT_Tight"].Divide(hist1D["pT"])#(hist1D["pT_veryLoose"], hist1D["pT"], 1, 1, "B")

ROOT.gStyle.SetOptStat(0000)

c_reco = ROOT.TCanvas("c_reco","c_reco",1000,800)
c_reco.cd()
eff1D["pT"].SetMarkerStyle(20)
eff1D["pT"].SetMarkerSize(2)
eff1D["pT"].SetTitle("Converted photon reco efficiency")
eff1D["pT"].GetXaxis().SetTitle("pT_{conv}")
eff1D["pT"].Draw("ep3")

c_reco.Update()
c_reco.SaveAs("ConversionRecoEff_pt.png")

c = ROOT.TCanvas("c_pt","c_pt",1000,800)
c.cd()
eff1D["pT_veryLoose"].SetMarkerStyle(20)
eff1D["pT_veryLoose"].SetMarkerSize(2)
eff1D["pT_veryLoose"].SetTitle("Converted photon ID efficiency")
eff1D["pT_veryLoose"].GetXaxis().SetTitle("reco pT_{conv}")

eff1D["pT_highPurity"].SetMarkerStyle(22)
eff1D["pT_highPurity"].SetMarkerSize(2.5)
eff1D["pT_highPurity"].SetMarkerColor(ROOT.kMagenta)

eff1D["pT_Loose"].SetMarkerStyle(20)
eff1D["pT_Loose"].SetMarkerSize(2)
eff1D["pT_Loose"].SetMarkerColor(ROOT.kBlue)
eff1D["pT_Medium"].SetMarkerStyle(20)
eff1D["pT_Medium"].SetMarkerSize(2)
eff1D["pT_Medium"].SetMarkerColor(ROOT.kGreen+3)
eff1D["pT_Tight"].SetMarkerStyle(20)
eff1D["pT_Tight"].SetMarkerSize(2)
eff1D["pT_Tight"].SetMarkerColor(ROOT.kRed)

eff1D["pT_veryLoose"].SetMinimum(0)
eff1D["pT_veryLoose"].SetMaximum(1.5)
eff1D["pT_veryLoose"].Draw("ep3")

eff1D["pT_highPurity"].Draw("ep3same")

eff1D["pT_Loose"].Draw("ep3same")
eff1D["pT_Medium"].Draw("ep3same")
eff1D["pT_Tight"].Draw("ep3same")

legend = ROOT.TLegend(0.5,0.6,0.9,0.9)
legend.SetHeader("Conv ID Eff(denominator is conversion reconstructed for #chi_{c})","C")
legend.AddEntry(eff1D["pT_veryLoose"],"general track only (very loose)","p")
legend.AddEntry(eff1D["pT_highPurity"],"high purity track","p")
legend.AddEntry(eff1D["pT_Loose"],"loose ID","p")
legend.AddEntry(eff1D["pT_Medium"],"medium ID","p")
legend.AddEntry(eff1D["pT_Tight"],"tight ID","p")
legend.Draw("same")


c.Update()   
c.SaveAs("ConversionIDEff_pt.png")
c.SaveAs("ConversionIDEff_pt.root")

eff1D["pT_veryLoose"].Write()
eff1D["pT_highPurity"].Write()
eff1D["pT_Loose"].Write()
eff1D["pT_Medium"].Write()
eff1D["pT_Tight"].Write()

outputFile.Close()

eff1D["eta"] = hist1D["eta"].Clone()#ROOT.TH1D("Eff_pT_veryLoose","Eff_pT_veryLoose",)
eff1D["eta"].SetName("RecoEff_eta")
eff1D["eta"].Divide(hist1D["eta_den"])#(hist1D["pT_veryLoose"], hist1D["pT"], 1, 1, "B")

eff1D["eta_veryLoose"] = hist1D["eta_veryLoose"].Clone()#ROOT.TH1D("Eff_pT_veryLoose","Eff_pT_veryLoose",)
eff1D["eta_veryLoose"].SetName("Eff_eta_veryLoose")
eff1D["eta_veryLoose"].Divide(hist1D["eta"])#(hist1D["pT_veryLoose"], hist1D["pT"], 1, 1, "B")

eff1D["eta_highPurity"] = hist1D["eta_highPurity"].Clone()#ROOT.TH1D("Eff_pT_veryLoose","Eff_pT_veryLoose",)
eff1D["eta_highPurity"].SetName("Eff_eta_highPurity")
eff1D["eta_highPurity"].Divide(hist1D["eta"])#(hist1D["pT_veryLoose"], hist1D["pT"], 1, 1, "B")

eff1D["eta_Loose"] = hist1D["eta_Loose"].Clone()#ROOT.TH1D("Eff_pT_veryLoose","Eff_pT_veryLoose",)
eff1D["eta_Loose"].SetName("Eff_eta_Loose")
eff1D["eta_Loose"].Divide(hist1D["eta"])#(hist1D["pT_veryLoose"], hist1D["pT"], 1, 1, "B")

eff1D["eta_Medium"] = hist1D["eta_Medium"].Clone()#ROOT.TH1D("Eff_pT_veryLoose","Eff_pT_veryLoose",)
eff1D["eta_Medium"].SetName("Eff_eta_Medium")
eff1D["eta_Medium"].Divide(hist1D["eta"])#(hist1D["pT_veryLoose"], hist1D["pT"], 1, 1, "B")

eff1D["eta_Tight"] = hist1D["eta_Tight"].Clone()#ROOT.TH1D("Eff_pT_veryLoose","Eff_pT_veryLoose",)
eff1D["eta_Tight"].SetName("Eff_eta_Tight")
eff1D["eta_Tight"].Divide(hist1D["eta"])#(hist1D["pT_veryLoose"], hist1D["pT"], 1, 1, "B")

c = ROOT.TCanvas("c_eta","c_eta",1000,800)
c.cd()
eff1D["eta_veryLoose"].SetMarkerStyle(20)
eff1D["eta_veryLoose"].SetMarkerSize(2)
eff1D["eta_veryLoose"].SetTitle("Converted photon ID efficiency")
eff1D["eta_veryLoose"].GetXaxis().SetTitle("reco #eta_{conv}")

eff1D["eta_highPurity"].SetMarkerStyle(22)
eff1D["eta_highPurity"].SetMarkerSize(2)
eff1D["eta_highPurity"].SetMarkerColor(ROOT.kMagenta)

eff1D["eta_Loose"].SetMarkerStyle(20)
eff1D["eta_Loose"].SetMarkerSize(2)
eff1D["eta_Loose"].SetMarkerColor(ROOT.kBlue)
eff1D["eta_Medium"].SetMarkerStyle(20)
eff1D["eta_Medium"].SetMarkerSize(2)
eff1D["eta_Medium"].SetMarkerColor(ROOT.kGreen+3)
eff1D["eta_Tight"].SetMarkerStyle(20)
eff1D["eta_Tight"].SetMarkerSize(2)
eff1D["eta_Tight"].SetMarkerColor(ROOT.kRed)
eff1D["eta_veryLoose"].SetMinimum(0)
eff1D["eta_veryLoose"].SetMaximum(1.3)

eff1D["eta_veryLoose"].Draw("ep3")
eff1D["eta_highPurity"].Draw("ep3same")

eff1D["eta_Loose"].Draw("ep3same")
eff1D["eta_Medium"].Draw("ep3same")
eff1D["eta_Tight"].Draw("ep3same")
c.Update()
c.SaveAs("ConversionEff_eta.png")
c.SaveAs("ConversionEff_eta.root")
