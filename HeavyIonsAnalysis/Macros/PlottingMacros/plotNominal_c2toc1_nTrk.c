#include "TMath.h"
#include "TFile.h"
#include "TH1.h"
#include "TF1.h"
#include <iostream>
#include "Riostream.h"
#include <math.h>
#include "TStyle.h"
#include "TCanvas.h"
#include <TROOT.h>
#include <cmath>
#include <TMatrixTSym.h>
#include <TGraphAsymmErrors.h>
#include "tdrstyle.C"
#include "CMS_lumi.C"
#include "plottingHelper.c"

const TString sEffName= "Nominal";
const float cLowX = 0.0, cHighX = 250;
const TString sNameTag = "_nTrk_pol";
double systErrorWidth = 5;
double pointXShift = 0;
const float _markerSize = 2.4;
int plotNominal_c2toc1_nTrk()
{
    
    setTDRStyle();
	gStyle->SetEndErrorSize(8);
	gStyle->SetPadRightMargin(0.03);
    gStyle->SetOptStat(0);
    gStyle->SetOptFit(0000);

    TCanvas* cankres1 = new TCanvas("cankres1", "Canvas with results1", 800, 600);
	cankres1->SetLeftMargin(0.18);
    cankres1->SetRightMargin(0.05);
	cankres1->SetBottomMargin(0.145);
	
    TH1F* hframe = new TH1F("hframe", "", 1, cLowX, cHighX);
	hframe->Draw();
	hframe->GetYaxis()->SetRangeUser(0.0, 1.1);
	hframe->GetXaxis()->SetTitle("N_{tracks}");
	hframe->GetXaxis()->SetTitleOffset(1.03);
	hframe->GetYaxis()->SetTitle("#frac{#sigma (#chi_{c2}) #times #Beta (#chi_{c2}#rightarrow J/#psi#gamma)}{#sigma (#chi_{c1}) #times #Beta (#chi_{c1}#rightarrow J/#psi#gamma)}");
	hframe->GetYaxis()->SetTitleSize(0.055);
	hframe->GetYaxis()->SetTitleOffset(1.35);

	TFile* myFile1 = new TFile("/Users/shirsendunanda/research/PhysicsAnalysis/FinalPaperPlots/rootFiles/Chi_c_output_TwoOne_Nominal_v5Final-bothDir.root", "READ");
	TGraphAsymmErrors* gAS_Result = (TGraphAsymmErrors*)myFile1->Get("gAsChic_FitOutput_c2toc1ratio_nTrack_all");
	TFile* myFile2 = new TFile("/Users/shirsendunanda/research/PhysicsAnalysis/FinalPaperPlots/Systematics/TotalSyst_vDissertation.root", "READ");
	TGraph* g_Systematics = (TGraph*)myFile2->Get("gSystOutputArrayTotal_nTrack_all");
	TGraphAsymmErrors* gAS_Result_Syst = (TGraphAsymmErrors*)gAS_Result->Clone();
    PrepareSystPlotting(gAS_Result_Syst, gAS_Result, g_Systematics, systErrorWidth);
	gAS_Result_Syst->SetLineWidth(2);
	gAS_Result_Syst->SetLineColor(kRed);
	gAS_Result_Syst->SetMarkerSize(_markerSize);
	gAS_Result_Syst->SetFillColor(kRed);
	gAS_Result_Syst->SetFillStyle(3013);
	gAS_Result->SetMarkerSize(0.9*_markerSize);
	gAS_Result->SetMarkerColor(kGreen + 1);
	gAS_Result->SetMarkerStyle(20);
	gAS_Result->SetLineColor(kGreen + 1);
	gAS_Result->SetLineStyle(7);
	gAS_Result->SetLineWidth(3);

	TGraphAsymmErrors* gAS_Result_polarized = new TGraphAsymmErrors(gAS_Result->GetN());
	ApplyPolarization(gAS_Result_polarized, gAS_Result, "gPolarOverUnpolar_chiTotCorrChic2toChic1_1D_nTrack_all");
	TGraphAsymmErrors* gAS_Result_polarized_Syst = (TGraphAsymmErrors*)gAS_Result_Syst->Clone();
	ApplyPolarization(gAS_Result_polarized_Syst, gAS_Result_Syst, "gPolarOverUnpolar_chiTotCorrChic2toChic1_1D_nTrack_all");
	gAS_Result_polarized_Syst->SetLineWidth(2);
	gAS_Result_polarized_Syst->SetLineColor(kRed);
	gAS_Result_polarized_Syst->SetMarkerSize(_markerSize);
	gAS_Result_polarized_Syst->SetFillColor(kRed);
	gAS_Result_polarized_Syst->SetFillStyle(3013);
	gAS_Result_polarized->SetMarkerSize(0.9*_markerSize);
	gAS_Result_polarized->SetMarkerColor(kRed);
	gAS_Result_polarized->SetMarkerStyle(20);
	gAS_Result_polarized->SetLineColor(kRed);
	gAS_Result_polarized->SetLineWidth(2);
    
	TF1* fitFunct = new TF1("fitFunct", "pol0", cLowX, cHighX);
	TFitResultPtr resultPtr = gAS_Result_polarized->Fit(fitFunct, "EX0 S 0", "");
	cout << endl << endl << "Testing flatness hypothesis" << endl;
	cout<< "Chi2 /ndf: " << resultPtr->Chi2() <<" / " << resultPtr->Ndf() << endl;
	cout<< "Probability: " << resultPtr->Prob()<<endl;
	cout << "Constant: " << resultPtr->Parameter(0) << " +- " << resultPtr->ParError(0) << endl;

	cankres1->cd();
	gAS_Result->Draw("XL");
	gAS_Result_polarized_Syst->Draw("2");
	gAS_Result_polarized->Draw("ZPE");
    
    CMS_lumi(cankres1, 0, 10);
    
	TLegend*leg = new TLegend(0.25, 0.60, 0.55, 0.75, "");
	leg->SetFillColor(kWhite);
	leg->SetBorderSize(0);
	leg->SetTextFont(42);
	leg->SetTextSize(0.042);

    leg->AddEntry(gAS_Result_polarized, "J_{z}(#chi_{c1}) = 0, J_{z}(#chi_{c2}) = 0", "ep");
	leg->AddEntry(gAS_Result, "Unpolarized", "l");
	leg->Draw("same");
    
    string lumiText = "pPb 186 nb^{-1} (8.16 TeV)";
    TLatex latex;
    latex.SetNDC();
    latex.SetTextAngle(0);
    latex.SetTextColor(kBlack);
    float tMargin = cankres1->GetTopMargin();
    float rMargin = cankres1->GetRightMargin();
    latex.SetTextFont(42);
    latex.SetTextAlign(31);
    latex.SetTextSize(0.042);
    latex.DrawLatex(1- rMargin, 1 - tMargin + lumiTextOffset * tMargin, lumiText.c_str());
    
	cout << "Printing polarized table" << endl;
	PrintOutTable(gAS_Result_polarized, gAS_Result_polarized_Syst);
    
	cankres1->SaveAs("NominalResultDCB_" + sEffName + sNameTag + "_c2toc1.root");
	cankres1->SaveAs("NominalResultDCB_" + sEffName + sNameTag + "_c2toc1.pdf");
	cankres1->SaveAs("NominalResultDCB_" + sEffName + sNameTag + "_c2toc1.png");

	return 0;
}

