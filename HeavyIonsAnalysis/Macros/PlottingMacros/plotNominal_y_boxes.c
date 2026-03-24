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
#include "plottingHelper.C"

const TString sEffName= "Nominal";
//const float cLowX = 5, cHighX = 30;
//const TString sNameTag = "_pT_CMS";
const float cLowX = -2.4, cHighX = 2.4;
const TString sNameTag = "_y_pol_boxes";
//const float cLowX = 0.0, cHighX = 270;
//const TString sNameTag = "_ntrk";
double systErrorWidth = 0.1;
double pointXShift = 0;

const float _markerSize = 2.4;


int plotNominal_y_boxes()
{

	setTDRStyle();
	gStyle->SetOptFit(0000);
	gStyle->SetEndErrorSize(1);
	gStyle->SetPadRightMargin(0.03);
	gStyle->SetLabelSize(0.047, "XYZ"); //default 0.05 too big for these plots


	//gStyle->SetOptStat(000000000);
	//gStyle->SetOptFit(0);
	//gStyle->SetEndErrorSize(5);
	//gStyle->SetLineWidth(2);
	////gStyle->SetErrorX(0); //remove bars along X

	//gStyle->SetLabelFont(62, "xyz");
	//gStyle->SetTitleFont(62, "xyzt");
	//gStyle->SetLabelSize(0.042, "xyz");
	//gStyle->SetCanvasBorderMode(0);
	//gStyle->SetCanvasColor(kWhite);
	//gStyle->SetFrameBorderMode(0);
	//gStyle->SetFrameFillColor(kWhite);
	//gStyle->SetPalette(1, 0);
	//gStyle->SetTitleSize(0.07, "t");
	//gStyle->SetLabelSize(0.042, "t");
	
	//TCanvas* cankres1 = new TCanvas("cankres1", "Canvas with results1", 640, 480);
	TCanvas* cankres1 = new TCanvas("cankres1", "Canvas with results1", 800, 600);
	cankres1->SetLeftMargin(0.18);
	cankres1->SetBottomMargin(0.145);
	TH1F* hframe = new TH1F("hframe", "", 1, cLowX, cHighX);
	hframe->Draw();
	hframe->GetYaxis()->SetRangeUser(0.0, 0.45);
	//hframe->GetXaxis()->SetTitle("p_{T} (J/#psi) [GeV/c]");
	hframe->GetXaxis()->SetTitle("y_{lab,p} (J/#psi)");
	//hframe->GetXaxis()->SetTitle("N_{tracks}");
	hframe->GetXaxis()->SetTitleSize(0.055);//default 0.06 looks too big
	hframe->GetXaxis()->SetTitleOffset(1.03);
	hframe->GetYaxis()->SetTitle("#frac{#sigma[(#chi_{c1}+#chi_{c2}) #rightarrow J/#psi#gamma]}{#sigma (J/#psi)}");
	hframe->GetYaxis()->SetTitleSize(0.052);
	hframe->GetYaxis()->SetTitleOffset(1.45);


	





	//TF1* one = new TF1("one", "1", cLowX, cHighX);
	//one->SetLineStyle(2);
	//one->SetLineWidth(2);
	//one->SetLineColor(kBlack);

	// Load data
	
	TFile* myFile1 = new TFile("Chi_c_output_Nominal_vDissertation-bothDir_DCB_NewBins.root", "READ");
	//TCanvas* c1 = (TCanvas*)myFile1->Get("tpTreeTrk/Trk_ntracksdep/fit_eff_plots/tag_hiBin_PLOT_TrackCuts_true"); //Get canvas with the plot
	//TGraphAsymmErrors* gAS_PbPb= (TGraphAsymmErrors*)c1->GetListOfPrimitives()->FindObject("hxy_fit_eff");

	//TGraphAsymmErrors* gAS_Result = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT");
	//TGraphAsymmErrors* gAS_Result2 = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT_mid");
	//TGraphAsymmErrors* gAS_Result3 = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT_fwd");

	//TGraphAsymmErrors* gAS_Result = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT_midCMS");
	//TGraphAsymmErrors* gAS_Result2 = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT_fwdCMS");
	//TGraphAsymmErrors* gAS_Result3 = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT_bkwCMS");

	TGraphAsymmErrors* gAS_Result = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_y");
	//TGraphAsymmErrors* gAS_Result = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_nTrk");

		/////////// SYSTEMATICS

	TFile* myFile2 = new TFile("TotalSyst_vDissertation.root", "READ");
	TGraph* g_Systematics = (TGraph*)myFile2->Get("gSystOutputArrayTotal_y");
	//TGraph* g_Systematics2 = (TGraph*)myFile2->Get("gSystOutputArrayTotal_nTrack");

	TGraphAsymmErrors* gAS_Result_Syst = (TGraphAsymmErrors*)gAS_Result->Clone();
	//TGraphAsymmErrors* gAS_Result_Syst2 = (TGraphAsymmErrors*)gAS_Result2->Clone();

	PrepareSystPlotting(gAS_Result_Syst, gAS_Result, g_Systematics, systErrorWidth);
	//PrepareSystPlotting(gAS_Result_Syst2, gAS_Result2, g_Systematics2, systErrorWidth);


	cout << "Loading done" << endl;

	//Setup

	gAS_Result_Syst->SetLineWidth(2);
	gAS_Result_Syst->SetLineColor(kRed);
	gAS_Result_Syst->SetMarkerSize(_markerSize);
	gAS_Result_Syst->SetFillColor(kRed);
	//gAS_Result_Syst->SetFillStyle(3002);//3002 looks good as png, but poor in pdf
	gAS_Result_Syst->SetFillStyle(3013);

	//gAS_Result->SetMarkerSize(0.9*_markerSize);
	//gAS_Result->SetMarkerColor(kRed);
	//gAS_Result->SetMarkerStyle(20);
	//gAS_Result->SetLineColor(kRed);
	//gAS_Result->SetLineWidth(2);

	gAS_Result->SetMarkerSize(0.9*_markerSize);
	gAS_Result->SetMarkerColor(kGreen + 1);
	gAS_Result->SetMarkerStyle(20);
	gAS_Result->SetLineColor(kGreen + 1);
	gAS_Result->SetLineStyle(7);
	gAS_Result->SetLineWidth(3);

	// Polarization

	TGraphAsymmErrors* gAS_Result_polarized = new TGraphAsymmErrors(gAS_Result->GetN());
	ApplyPolarization(gAS_Result_polarized, gAS_Result, "gPolarOverUnpolar_chiTotalCorrection1D_y");

	//gAS_Result_polarized->SetMarkerSize(0.9*_markerSize);
	//gAS_Result_polarized->SetMarkerColor(kGreen + 1);
	//gAS_Result_polarized->SetMarkerStyle(20);
	//gAS_Result_polarized->SetLineColor(kGreen + 1);
	//gAS_Result_polarized->SetLineStyle(7);
	//gAS_Result_polarized->SetLineWidth(3);



	TGraphAsymmErrors* gAS_Result_polarized_Syst = (TGraphAsymmErrors*)gAS_Result_Syst->Clone(); //copy and scale systematics
	ApplyPolarization(gAS_Result_polarized_Syst, gAS_Result_Syst, "gPolarOverUnpolar_chiTotalCorrection1D_y");

	//plot the polarized results as the main ones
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


	////// Fit with constant to quantify flatness hypothesis
	TF1* fitFunct = new TF1("fitFunct", "pol0", cLowX, cHighX);
	TFitResultPtr resultPtr = gAS_Result_polarized->Fit(fitFunct, "EX0 S 0", "");
	cout << endl << endl << "Testing flatness hypothesis" << endl;
	cout << "Chi2 /ndf: " << resultPtr->Chi2() << " / " << resultPtr->Ndf() << endl;
	cout << "Probability: " << resultPtr->Prob() << endl;
	cout << "Constant: " << resultPtr->Parameter(0) << " +- " << resultPtr->ParError(0) << endl;


	cankres1->cd();
	//cankres1->SetLogx();
	//one->Draw("Same");


	//gAS_Result->Draw("XL");


	gAS_Result_polarized_Syst->Draw("2");
	//gAS_Result_Syst2->Draw("2");

	gAS_Result_polarized->Draw("ZPE");

	// add CMS text
	//CMS_lumi(cankres1, 0, 22); //mid top
	CMS_lumi(cankres1, 0, 10); //left top

	string lumiText = "pPb 175 nb^{-1} (8.16 TeV)";
	TLatex latex;
	latex.SetNDC();
	latex.SetTextAngle(0);
	latex.SetTextColor(kBlack);
	float tMargin = cankres1->GetTopMargin();
	float rMargin = cankres1->GetRightMargin();
	latex.SetTextFont(42);
	latex.SetTextAlign(31);
	latex.SetTextSize(0.042);
	latex.DrawLatex(1 - rMargin, 1 - tMargin + lumiTextOffset * tMargin, lumiText.c_str());

	//TLegend*leg = new TLegend(0.50, 0.20, 0.88, 0.45, sEffName+" efficiency");
	//TLegend*leg = new TLegend(0.58, 0.18, 0.88, 0.4, "");
	TLegend*leg = new TLegend(0.20, 0.18, 0.58, 0.32, "");
	leg->SetFillColor(kWhite);
	leg->SetBorderSize(0);
	leg->SetTextFont(42);
	leg->SetTextSize(0.05);

	leg->AddEntry(gAS_Result_polarized, " #splitline{6.5<p_{T}<30 GeV}{J_{z}(#chi_{c1})=0, J_{z}(#chi_{c2})=0}", "p");
	//leg->AddEntry(gAS_Result_polarized, "Polarized   #splitline{#lambda_{#theta}(#chi_{c1})  = 0.55}{#lambda_{#theta}(#chi_{c2}) =-0.39}", "l");
	//leg->AddEntry(gAS_Result, "|y|<1.0, 6.5<p_{T}<30 GeV/c", "p");

	//leg->AddEntry(gAS_Result, "Midrapidity: |y|<1.0", "p");
	//leg->AddEntry(gAS_Result2, "Forward: 1.6<y<2.4", "p");
	//leg->AddEntry(gAS_Result3, "Backward: -2.4<y<-1.6", "p");

	//leg->AddEntry(gAS_Result2, "Forward:      1.0<y_{CMS}<2.0", "p");
	//leg->AddEntry(gAS_Result,  "Midrapidity: -1.0<y_{CMS}<1.0", "p");
	//leg->AddEntry(gAS_Result3, "Backward:   -2.0<y_{CMS}<-1.0", "p");

	//leg->AddEntry(gAS_Result, "|y|<2.4", "p");
	//leg->AddEntry(gAS_Result2, "|y|<1.0", "p");
	//leg->AddEntry(gAS_Result3, "1.0<|y|<2.4", "p");
	leg->Draw("same");

	//TBox* box_mid = new TBox(30, 50, 50, 80);
	//box_mid->SetFillStyle(3002);
	//box_mid->Draw("same");

	TLine* yCMS = new TLine(0.465, 0.31, 0.465, 0.45);
	yCMS->SetLineStyle(7);
	yCMS->SetLineWidth(4);
	yCMS->SetLineColor(kOrange+4);
	yCMS->Draw();

	TLine* yCMS2 = new TLine(0.465, 0.0, 0.465, 0.12);
	yCMS2->SetLineStyle(7);
	yCMS2->SetLineWidth(4);
	yCMS2->SetLineColor(kOrange + 4);
	yCMS2->Draw();

	TPaveText* pText1 = new TPaveText(0.66, 0.7, 0.88, 0.78, "NDC NB");
	pText1->AddText("p-going");
	pText1->SetTextSize(0.05);
	pText1->SetFillColor(0);
	pText1->Draw("");

	TPaveText* pText2 = new TPaveText(0.41, 0.7, 0.63, 0.78, "NDC NB");
	pText2->AddText("Pb-going");
	pText2->SetTextSize(0.05);
	pText2->SetFillColor(0);
	pText2->Draw("");

	// Add the paves displayng the ranges for CM fits
	TPave* pBackward = new TPave(-1.535, 0.13, -0.535, 0.30, 0, "NB");
	pBackward->SetFillColor(kGreen+3);
	pBackward->SetFillStyle(3006);
	pBackward->Draw();

	TPave* pMid = new TPave(-0.535, 0.13, 1.465, 0.30, 0, "NB");
	pMid->SetFillColor(kOrange + 1);
	pMid->SetFillStyle(3007);
	pMid->Draw();

	TPave* pForward = new TPave(1.465, 0.13, 2.4, 0.30, 0, "NB");
	pForward->SetFillColor(kBlue);
	pForward->SetFillStyle(3006);
	pForward->Draw();


	cankres1->SaveAs("NominalResultDCB_" + sEffName + sNameTag + ".root");
	cankres1->SaveAs("NominalResultDCB_" + sEffName + sNameTag + ".pdf");
	cankres1->SaveAs("NominalResultDCB_" + sEffName + sNameTag + ".png");

	cout << "Printing polarized table" << endl;
	PrintOutTable(gAS_Result_polarized, gAS_Result_polarized_Syst);

	//cankres1->SaveAs("NominalResultDCB_" + sEffName + sNameTag + ".root");
	//cankres1->SaveAs("NominalResultDCB_" + sEffName + sNameTag + ".pdf");
	//cankres1->SaveAs("NominalResultDCB_" + sEffName + sNameTag + ".png");

	return 0;
}

