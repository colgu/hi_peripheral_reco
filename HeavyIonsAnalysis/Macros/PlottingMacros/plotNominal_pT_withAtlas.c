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
#include "../ChiFitterInit.h"
#include "plottingHelper.C"

const TString sEffName= "Nominal";
const float cLowX = 0, cHighX = 30;
const TString sNameTag = "_pT_pol_Atlas";
double systErrorWidth = 0.5;
double pointXShift = -0.2;
//const float cLowX = -2.4, cHighX = 2.4;
//const TString sNameTag = "_y";
//const float cLowX = 0.0, cHighX = 250;
//const TString sNameTag = "_nTrk";

const float _markerSize = 2.4;



int plotNominal_pT_withAtlas()
{
	
	gStyle->SetOptStat(0);
	setTDRStyle();
	gStyle->SetOptFit(0000);
	gStyle->SetEndErrorSize(8);
	gStyle->SetPadRightMargin(0.03);
	gStyle->SetLabelSize(0.047, "XYZ"); //default 0.05 too big for these plots

	//TCanvas* cankres1 = new TCanvas("cankres1", "Canvas with results1", 640, 480);
	TCanvas* cankres1 = new TCanvas("cankres1", "Canvas with results1", 800, 600);
	cankres1->SetLeftMargin(0.18);
	cankres1->SetBottomMargin(0.145);
	TH1F* hframe = new TH1F("hframe", "", 1, cLowX, cHighX);
	hframe->Draw();
	hframe->GetYaxis()->SetRangeUser(0.0, 0.45);
	hframe->GetXaxis()->SetTitle("p_{T} (J/#psi) [GeV]");
	//hframe->GetXaxis()->SetTitle("y (J/#psi)");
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

	//TGraphAsymmErrors* gAS_Result = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT");

	TGraphAsymmErrors* gAS_Result = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT_midCMS");

	//TGraphAsymmErrors* gAS_Result2 = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT_fwdCMS");
	//TGraphAsymmErrors* gAS_Result3 = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT_bkwCMS");

	//TGraphAsymmErrors* gAS_Result = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_y");
	//TGraphAsymmErrors* gAS_Result = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_nTrk");
	//TGraphAsymmErrors* gAS_Result2 = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_nTrk_all");



	/////////// SYSTEMATICS

	TFile* myFile2 = new TFile("TotalSyst_vDissertation.root", "READ");

	TGraph* g_Systematics = (TGraph*)myFile2->Get("gSystOutputArrayTotal_pt_midCMS");
	//TGraph* g_Systematics2 = (TGraph*)myFile2->Get("gSystOutputArrayTotal_pt_fwdCMS");
	//TGraph* g_Systematics3 = (TGraph*)myFile2->Get("gSystOutputArrayTotal_pt_bkwCMS");

	TGraphAsymmErrors* gAS_Result_Syst = (TGraphAsymmErrors*)gAS_Result->Clone();
	//TGraphAsymmErrors* gAS_Result_Syst2 = (TGraphAsymmErrors*)gAS_Result2->Clone();
	//TGraphAsymmErrors* gAS_Result_Syst3 = (TGraphAsymmErrors*)gAS_Result3->Clone();

	PrepareSystPlotting(gAS_Result_Syst, gAS_Result, g_Systematics, systErrorWidth);
	//PrepareSystPlotting(gAS_Result_Syst2, gAS_Result2, g_Systematics2, systErrorWidth);
	//PrepareSystPlotting(gAS_Result_Syst3, gAS_Result3, g_Systematics3, systErrorWidth);



	TFile* myFile_pp = new TFile("HEPData-ins1107645-v1-root.root", "READ");
	//TCanvas* c1 = (TCanvas*)myFile1->Get("tpTreeTrk/Trk_ntracksdep/fit_eff_plots/tag_hiBin_PLOT_TrackCuts_true"); //Get canvas with the plot
	//TGraphAsymmErrors* gAS_PbPb= (TGraphAsymmErrors*)c1->GetListOfPrimitives()->FindObject("hxy_fit_eff");

	//TGraphAsymmErrors* gAS_Result = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT");
	//TGraphAsymmErrors* gAS_Result2 = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT_mid");
	//TGraphAsymmErrors* gAS_Result3 = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT_fwd");

	//TGraphAsymmErrors* gAS_Result = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT_midCMS");
	//TGraphAsymmErrors* gAS_Result2 = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT_fwdCMS");
	//TGraphAsymmErrors* gAS_Result3 = (TGraphAsymmErrors*)myFile1->Get("gAsRatio_pT_bkwCMS");

	TH1F* h_Result_pp = (TH1F*)myFile_pp->Get("Table 1/Hist1D_y1");
	TH1F* h_Result_ppStatUp = (TH1F*)myFile_pp->Get("Table 1/Hist1D_y1_e1plus");
	TH1F* h_Result_ppStatDown = (TH1F*)myFile_pp->Get("Table 1/Hist1D_y1_e1minus");
	TH1F* h_Result_ppSystUp = (TH1F*)myFile_pp->Get("Table 1/Hist1D_y1_e2plus");
	TH1F* h_Result_ppSystDown = (TH1F*)myFile_pp->Get("Table 1/Hist1D_y1_e2minus");



	TFile* myFile_ppAtlas_old = new TFile("HEPData-ins1292798-v1-Table_9.root", "READ");

	TH1F* h_Result_ppAtlas = (TH1F*)myFile_ppAtlas_old->Get("Table 9/Hist1D_y1");
	TH1F* h_Result_ppAtlasStatUp = (TH1F*)myFile_ppAtlas_old->Get("Table 9/Hist1D_y1_e1"); //symmetric
	TH1F* h_Result_ppAtlasStatDown = (TH1F*)myFile_ppAtlas_old->Get("Table 9/Hist1D_y1_e1");
	TH1F* h_Result_ppAtlasSystUp = (TH1F*)myFile_ppAtlas_old->Get("Table 9/Hist1D_y1_e2"); //symmetric
	TH1F* h_Result_ppAtlasSystDown = (TH1F*)myFile_ppAtlas_old->Get("Table 9/Hist1D_y1_e2");


	// now we can load instead
	TFile* myFile_ppAtlas = new TFile("PolarizationFiles/OtherResultsRecalculated.root", "READ");

	TGraphAsymmErrors* gAS_Result_ppAtlas = (TGraphAsymmErrors*)myFile_ppAtlas->Get("Jz0_Jz0_pp7TeV/chic_over_JPsi_ATLASpp7TeV_statUnc"); // load from Tongguang's file
	TGraphAsymmErrors* gAS_Result_ppAtlas_Syst = (TGraphAsymmErrors*)myFile_ppAtlas->Get("Jz0_Jz0_pp7TeV/chic_over_JPsi_ATLASpp7TeV_systUnc"); // load from Tongguang's file
	if (gAS_Result_ppAtlas != NULL && gAS_Result_ppAtlas_Syst !=NULL)
	{
		cout << "Opened" << endl;
	}
	else {
		cout << "Problem loading pp, will crash" << endl;
	}

	for (int i = 0; i < gAS_Result_ppAtlas->GetN(); i++) 
	{
		gAS_Result_ppAtlas_Syst->SetPointEXhigh(i, systErrorWidth);
		gAS_Result_ppAtlas_Syst->SetPointEXlow(i, systErrorWidth);
	}
	RemoveXError(gAS_Result_ppAtlas);


	//if (h_Result_pp == 0) cout << "Problem with loading" << endl;







	cout << "Loading done" << endl;



	//Setup

	////kill x errors
	//RemoveXError(gAS_pp);
	//RemoveXError(gAS_pPb);
	//RemoveXError(gAS_PbPb);

	//ShiftXPosition(gAS_Result2, -pointXShift);
	//ShiftXPosition(gAS_Result3, pointXShift);
	//ShiftXPosition(gAS_Result_Syst2, -pointXShift);
	//ShiftXPosition(gAS_Result_Syst3, pointXShift);

	//gAS_Result_Syst->SetLineWidth(2);
	//gAS_Result_Syst->SetLineColor(kRed);
	//gAS_Result_Syst->SetMarkerSize(_markerSize);
	//gAS_Result_Syst->SetFillColor(kRed);
	////gAS_Result_Syst->SetFillStyle(3002);//3002 looks good as png, but poor in pdf
	//gAS_Result_Syst->SetFillStyle(3013);



	//gAS_Result_Syst->SetLineWidth(2);
	//gAS_Result_Syst->SetLineColor(kOrange + 1);
	//gAS_Result_Syst->SetMarkerSize(_markerSize);
	//gAS_Result_Syst->SetFillColor(kOrange + 1);
	//gAS_Result_Syst->SetFillStyle(3013);

	gAS_Result->SetMarkerSize(0.9*_markerSize);
	gAS_Result->SetMarkerColor(kGreen + 1);
	gAS_Result->SetMarkerStyle(20);
	gAS_Result->SetLineColor(kGreen + 1);
	gAS_Result->SetLineStyle(7);
	gAS_Result->SetLineWidth(3);



	//gAS_Result->SetMarkerSize(0.9*_markerSize);
	//gAS_Result->SetMarkerColor(kOrange + 1);
	//gAS_Result->SetMarkerStyle(71); //71
	//gAS_Result->SetLineColor(kOrange + 1);
	//gAS_Result->SetLineWidth(2);







	cankres1->cd();
	//cankres1->SetLogx();
	//one->Draw("Same");



	/////////////////
	// Cook and plot pp
	//////////////////
	


	//	// cook them
	//TGraphAsymmErrors* gAS_Result_ppAtlas = new TGraphAsymmErrors(h_Result_ppAtlas); // create ppAtlas results and set points
	//TGraphAsymmErrors* gAS_Result_ppAtlas_Syst = new TGraphAsymmErrors(h_Result_ppAtlas); // create ppAtlas systematics - set points

	//for (int i = 0; i < gAS_Result_ppAtlas->GetN(); i++)
	//{
	//	gAS_Result_ppAtlas->SetPointEYhigh(i, h_Result_ppAtlasStatUp->GetBinContent(i + 1));
	//	gAS_Result_ppAtlas->SetPointEYlow(i, h_Result_ppAtlasStatDown->GetBinContent(i + 1));
	//	gAS_Result_ppAtlas_Syst->SetPointEYhigh(i, h_Result_ppAtlasSystUp->GetBinContent(i + 1));
	//	gAS_Result_ppAtlas_Syst->SetPointEYlow(i, h_Result_ppAtlasSystDown->GetBinContent(i + 1));
	//	gAS_Result_ppAtlas_Syst->SetPointEXhigh(i, systErrorWidth);
	//	gAS_Result_ppAtlas_Syst->SetPointEXlow(i, systErrorWidth);
	//}
	//RemoveXError(gAS_Result_ppAtlas);

	// plot them

	gAS_Result_ppAtlas_Syst->SetLineWidth(2);
	gAS_Result_ppAtlas_Syst->SetLineColor(kBlack);
	gAS_Result_ppAtlas_Syst->SetMarkerSize(_markerSize);
	gAS_Result_ppAtlas_Syst->SetFillColor(kBlack);
	gAS_Result_ppAtlas_Syst->SetFillStyle(3013);

	gAS_Result_ppAtlas->SetMarkerSize(0.9*_markerSize);
	gAS_Result_ppAtlas->SetMarkerColor(kBlack);
	gAS_Result_ppAtlas->SetMarkerStyle(25);
	gAS_Result_ppAtlas->SetLineColor(kBlack);
	gAS_Result_ppAtlas->SetLineWidth(2);


	ShiftXPosition(gAS_Result_ppAtlas_Syst, pointXShift);
	ShiftXPosition(gAS_Result_ppAtlas, pointXShift);

	gAS_Result_ppAtlas_Syst->Draw("2");
	gAS_Result_ppAtlas->Draw("ZPE");

	// Polarization

	TGraphAsymmErrors* gAS_Result_polarized = new TGraphAsymmErrors(gAS_Result->GetN());
	ApplyPolarization(gAS_Result_polarized, gAS_Result, "gPolarOverUnpolar_chiTotalCorrection1D_pt_midCMS");


	TGraphAsymmErrors* gAS_Result_polarized_Syst = (TGraphAsymmErrors*)gAS_Result_Syst->Clone(); //copy and scale systematics
	ApplyPolarization(gAS_Result_polarized_Syst, gAS_Result_Syst, "gPolarOverUnpolar_chiTotalCorrection1D_pt_midCMS");

	//plot the polarized results as the main ones
	gAS_Result_polarized_Syst->SetLineWidth(2);
	gAS_Result_polarized_Syst->SetLineColor(kOrange + 1);
	gAS_Result_polarized_Syst->SetMarkerSize(_markerSize);
	gAS_Result_polarized_Syst->SetFillColor(kOrange + 1);
	gAS_Result_polarized_Syst->SetFillStyle(3013);

	gAS_Result_polarized->SetMarkerSize(0.9*_markerSize);
	gAS_Result_polarized->SetMarkerColor(kOrange + 1);
	gAS_Result_polarized->SetMarkerStyle(71);
	gAS_Result_polarized->SetLineColor(kOrange + 1);
	gAS_Result_polarized->SetLineWidth(2);


	////////////////
	/// PLOT OUR DATA
	///////////////


	//gAS_Result_Syst->Draw("[]");
	//gAS_Result_Syst2->Draw("[]");
	//gAS_Result_Syst3->Draw("[]");

	//gAS_Result->Draw("ZPE");
	//gAS_Result2->Draw("ZPE");
	//gAS_Result3->Draw("ZPE");

	//gAS_Result_Syst->Draw("2");
	//gAS_Result_Syst2->Draw("2");
	//gAS_Result_Syst3->Draw("2");

	//gAS_Result->Draw("XL");

	gAS_Result_polarized_Syst->Draw("2");
	gAS_Result_ppAtlas->Draw("ZPE");
	gAS_Result_polarized->Draw("ZPE");

	//gAS_Result2->Draw("ZPE");
	//gAS_Result3->Draw("ZPE");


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
	TLegend*leg = new TLegend(0.53, 0.16, 0.88, 0.46, "");
	leg->SetFillColor(kWhite);
	leg->SetBorderSize(0);
	leg->SetTextFont(42);
	leg->SetTextSize(0.047);

	//leg->AddEntry(gAS_Result, "6.5<p_{T}<30 GeV/c", "p");
	//leg->AddEntry(gAS_Result, "|y|<1.0, 6.5<p_{T}<30 GeV/c", "p");
	//leg->AddEntry(gAS_Result2, "|y|<2.4, 6.5<p_{T}<30 GeV/c", "p");

	//leg->AddEntry(gAS_Result, "Midrapidity: |y|<1.0", "p");
	//leg->AddEntry(gAS_Result2, "Forward: 1.6<y<2.4", "p");
	//leg->AddEntry(gAS_Result3, "Backward: -2.4<y<-1.6", "p");

	//leg->AddEntry(gAS_Result3, "Backward:   -2.0<y_{CMS}<-1.0", "p");
	//leg->AddEntry(gAS_Result,  "Midrapidity: -1.0<y_{CMS}<1.0", "p");
	//leg->AddEntry(gAS_Result2, "Forward:      1.0<y_{CMS}<2.0", "p");
	//leg->AddEntry((TObject*)NULL, "J_{z}(#chi_{c1})=0, J_{z}(#chi_{c2})=0", "");
	leg->AddEntry(gAS_Result_polarized, " #splitline{pPb #sqrt{s_{NN}}=8.16 TeV}{-1.0 < y_{CM} < 1.0}", "p");

	//leg->AddEntry(gAS_Result, "#splitline{pPb #sqrt{s_{NN}}=8.16 TeV}{-1.0 < y_{CM} < 1.0}", "p");
	leg->AddEntry(gAS_Result_ppAtlas, "#splitline{pp  #sqrt{s}=7 TeV, ATLAS}{|y_{CM}| < 0.75}", "p");
	//leg->AddEntry(gAS_Result3, "1.0<|y|<2.4", "p");
	leg->Draw("same");

	TPaveText* pText1 = new TPaveText(0.22, 0.2, 0.48, 0.28, "NDC NB");
	pText1->AddText("J_{z}(#chi_{c1})=0, J_{z}(#chi_{c2})=0");
	pText1->SetTextSize(0.05);
	pText1->SetFillColor(0);
	pText1->Draw("");


	cankres1->SaveAs("NominalResultDCB_" + sEffName + sNameTag + ".root");
	cankres1->SaveAs("NominalResultDCB_" + sEffName + sNameTag + ".pdf");
	cankres1->SaveAs("NominalResultDCB_" + sEffName + sNameTag + ".png");

	return 0;
}
