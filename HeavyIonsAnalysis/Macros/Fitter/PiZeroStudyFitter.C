
// Macro to plot simple distributions and similar stuff, to be run on eos


#include <iostream>
#include <string.h>

#include "TSystem.h"
#include "TTree.h"
#include "TKey.h"
#include "TH1.h"
#include "TH2.h"
#include "TPave.h"
#include "TText.h"

#include "TROOT.h"
#include "TFile.h"
#include "TGraphAsymmErrors.h"
#include "TCanvas.h"
#include "TLegend.h"
#include "TF1.h"

#include "TStyle.h"
#include "TLatex.h"
#include "TDirectory.h"
#include "TCollection.h"
#include "TPostScript.h"
#include "TMath.h"
#include "TLorentzVector.h"

#include "../tdrstyle.C"
#include "../CMS_lumi.C"
#include "../ChiTreeInit.C"
#include "../ChiFitterInit.h"

void PiZeroStudyFitter()
{
	
	setTDRStyle();
	gStyle->SetOptStat(0);
	gStyle->SetOptFit(0);

	TFile* myFile1 = new TFile("Chi_c_output_PiZeroStudy.root", "READ");

	TH1D* hpiZeroCand_m = (TH1D*)myFile1->Get("hpiZeroCand_m");
	TH1D* hpiZeroCand_m_loose = (TH1D*)myFile1->Get("hpiZeroCand_m_loose");
	TH1D* hpiZeroCand_m_medium = (TH1D*)myFile1->Get("hpiZeroCand_m_medium");



	//*/

	TCanvas* cankres1 = new TCanvas("cankres1", "Canvas with results1", 800, 640);
	cankres1->cd();

	hpiZeroCand_m->GetYaxis()->SetTitle("Counts");
	hpiZeroCand_m->GetYaxis()->SetTitleSize(0.05);
	hpiZeroCand_m->GetYaxis()->SetLabelSize(0.045);
	hpiZeroCand_m->GetYaxis()->SetTitleOffset(1.15);
	hpiZeroCand_m->GetYaxis()->SetRangeUser(0.0, 2500);

	hpiZeroCand_m->GetXaxis()->SetTitle("M_{inv} (#gamma#gamma) [GeV]");
	hpiZeroCand_m->GetXaxis()->SetRangeUser(0.03, 0.4);
	hpiZeroCand_m->GetXaxis()->SetTitleSize(0.05);
	hpiZeroCand_m->GetXaxis()->SetLabelSize(0.045);
	hpiZeroCand_m->GetXaxis()->SetTitleOffset(1.05);

	hpiZeroCand_m->SetLineWidth(2);
	hpiZeroCand_m->SetLineColor(kBlack);
	hpiZeroCand_m->SetMarkerColor(kBlack);

	hpiZeroCand_m_loose->SetLineWidth(2);
	hpiZeroCand_m_loose->SetLineColor(kBlue);
	hpiZeroCand_m_loose->SetMarkerColor(kBlue);

	hpiZeroCand_m_medium->SetLineWidth(2);
	hpiZeroCand_m_medium->SetLineColor(kGreen+2);
	hpiZeroCand_m_medium->SetMarkerColor(kGreen+2);

	hpiZeroCand_m->Draw();
	hpiZeroCand_m_loose->Draw("SAME");
	hpiZeroCand_m_medium->Draw("SAME");

	double fitEdgeLow = 0.05;
	double fitEdgeHigh = 0.35;


	//TF1* fFit1 = new TF1("fFit1", "gaus(0)+pol3(3)+[7]*exp([8]*(x-[9]))", 0.04, 0.40);
	//fFit1->SetLineWidth(2);
	//fFit1->SetParameter(0, 2000); // signal
	//fFit1->SetParLimits(0, 0, 20000); // signal
	//fFit1->SetParameter(1, 0.13); // mean
	//fFit1->SetParLimits(1, 0.10, 0.16); // mean
	//fFit1->SetParameter(2, 0.02); // width
	//fFit1->SetParLimits(2, 0.01, 0.03); // width

	//fFit1->SetParameter(7, 1);
	//fFit1->SetParLimits(8, -200, 0); //expo slope
	//fFit1->SetParameter(8, -10);
	//fFit1->SetParameter(9, 0);

	TF1* fFit1 = new TF1("fFit1", "gaus(0)+pol4(3)+[8]*exp([9]*(x-[10]))", fitEdgeLow, fitEdgeHigh);
	fFit1->SetLineColor(kGray);
	fFit1->SetLineWidth(2);
	fFit1->SetParameter(0, 2000); // signal
	fFit1->SetParLimits(0, 0, 20000); // signal
	fFit1->SetParameter(1, 0.13); // mean
	fFit1->SetParLimits(1, 0.10, 0.16); // mean
	fFit1->SetParameter(2, 0.02); // width
	fFit1->SetParLimits(2, 0.01, 0.03); // width

	fFit1->SetParameter(8, 1);
	fFit1->SetParLimits(9, -200, 0); //expo slope
	fFit1->SetParameter(9, -10);
	fFit1->SetParameter(10, 0);

	hpiZeroCand_m->Fit(fFit1, "RE");


	TF1* fFit1_bkg = (TF1*) fFit1->Clone();
	fFit1_bkg->SetParameter(0, 0);
	fFit1_bkg->SetLineWidth(2);
	fFit1_bkg->SetLineStyle(2);
	fFit1_bkg->Draw("same");


	//TF1* fFit2 = new TF1("fFit2", "gaus(0)+pol4(3)+[8]*exp([9]*(x-[10]))", fitEdgeLow, fitEdgeHigh);
	//fFit2->SetLineWidth(2);
	//fFit2->SetLineColor(kBlue);
	//fFit2->SetParameter(0, 2000); // signal
	//fFit2->SetParLimits(0, 0, 20000); // signal
	//fFit2->SetParameter(1, 0.13); // mean
	//fFit2->SetParLimits(1, 0.10, 0.16); // mean
	//fFit2->SetParameter(2, 0.02); // width
	//fFit2->SetParLimits(2, 0.01, 0.03); // width

	//fFit2->SetParameter(8, 1);
	//fFit2->SetParLimits(9, -200, 0); //expo slope
	//fFit2->SetParameter(9, -10);
	//fFit2->SetParameter(10, 0);

	TF1* fFit2 = (TF1*) fFit1->Clone();
	fFit2->SetLineColor(kBlue);

	hpiZeroCand_m_loose->Fit(fFit2, "RE");


	TF1* fFit2_bkg = (TF1*)fFit2->Clone();
	fFit2_bkg->SetParameter(0, 0);
	fFit2_bkg->SetLineWidth(2);
	fFit2_bkg->SetLineStyle(2);
	fFit2_bkg->Draw("same");


	TF1* fFit3 = (TF1*)fFit1->Clone();
	fFit3->SetLineColor(kGreen + 2);

	//TF1* fFit3 = new TF1("fFit3", "gaus(0)+pol4(3)+[8]*exp([9]*(x-[10]))", fitEdgeLow, fitEdgeHigh);
	//fFit3->SetLineWidth(2);
	//fFit3->SetLineColor(kGreen+2);
	//fFit3->SetParameter(0, 2000); // signal
	//fFit3->SetParLimits(0, 0, 20000); // signal
	//fFit3->SetParameter(1, 0.13); // mean
	//fFit3->SetParLimits(1, 0.10, 0.16); // mean
	//fFit3->SetParameter(2, 0.02); // width
	//fFit3->SetParLimits(2, 0.01, 0.03); // width

	//fFit3->SetParameter(8, 1);
	//fFit3->SetParLimits(9, -200, 0); //expo slope
	//fFit3->SetParameter(9, -10);
	//fFit3->SetParameter(10, 0);

	hpiZeroCand_m_medium->Fit(fFit3, "RE");


	TF1* fFit3_bkg = (TF1*)fFit3->Clone();
	fFit3_bkg->SetParameter(0, 0);
	fFit3_bkg->SetLineWidth(2);
	fFit3_bkg->SetLineStyle(2);
	fFit3_bkg->Draw("same");


	cout << "The bin width was 0.001. If this changed, the following won't add up" << endl;
	cout << "Crosschecking total yield from fit " << fFit1->Integral(fitEdgeLow, fitEdgeHigh)*1000 << " and from bins: " << hpiZeroCand_m->Integral(50, 350) << endl;
	
	cout << "N and sigma for all probes: " << fFit1->GetParameter(0) << "  " << fFit1->GetParameter(2) <<  endl;
	double yield1 = fFit1->GetParameter(0)*fFit1->GetParameter(2)*2.5066 * 1000;
	cout << "Due to definition of gaussian by root, the full yield is N*sigma*sqrt(2pi)/bin width, that is: " << yield1 << endl;
	cout << "Crosschecked by numerical integration: " << (fFit1->Integral(fitEdgeLow, fitEdgeHigh) - fFit1_bkg->Integral(fitEdgeLow, fitEdgeHigh)) * 1000 << endl << endl;

	cout << "N and sigma for loose probes: " << fFit2->GetParameter(0) << "  " << fFit2->GetParameter(2) << endl;
	double yield2 = fFit2->GetParameter(0)*fFit2->GetParameter(2)*2.5066 * 1000;
	cout << "Due to definition of gaussian by root, the full yield is N*sigma*sqrt(2pi)/bin width, that is: " << yield2 << endl;
	cout << "Crosschecked by numerical integration: " << (fFit2->Integral(fitEdgeLow, fitEdgeHigh) - fFit2_bkg->Integral(fitEdgeLow, fitEdgeHigh)) * 1000 << endl << endl;

	cout << "N and sigma for all probes: " << fFit3->GetParameter(0) << "  " << fFit3->GetParameter(2) << endl;
	double yield3 = fFit3->GetParameter(0)*fFit3->GetParameter(2)*2.5066 * 1000;
	cout << "Due to definition of gaussian by root, the full yield is N*sigma*sqrt(2pi)/bin width, that is: " << yield3 << endl;
	cout << "Crosschecked by numerical integration: " << (fFit3->Integral(fitEdgeLow, fitEdgeHigh) - fFit3_bkg->Integral(fitEdgeLow, fitEdgeHigh)) * 1000 << endl << endl;


	TLegend*leg = new TLegend(0.48, 0.62, 0.9, 0.9, "");
	leg->SetFillColor(kWhite);
	leg->SetBorderSize(0);
	leg->SetTextFont(42);
	leg->SetTextSize(0.045);

	leg->AddEntry(hpiZeroCand_m, "All probes", "l");
	leg->AddEntry((TObject*)0, TString::Format("Yield in fit: %.0f", yield1), "");
	leg->AddEntry(hpiZeroCand_m_loose, "'Loose' probes", "l");
	leg->AddEntry((TObject*)0, TString::Format("Yield in fit: %.0f", yield2), "");
	leg->AddEntry(hpiZeroCand_m_medium, "'Medium' probes", "l");
	leg->AddEntry((TObject*)0, TString::Format("Yield in fit: %.0f", yield3), "");

	leg->Draw("same");

	TPaveText* pText1 = new TPaveText(0.58, 0.4, 0.9, 0.58, "NDC NB");
	pText1->AddText("Efficiency [%]:");
	pText1->AddText(TString::Format("Loose: %.0f", (yield2/ yield1*100)));
	((TText*)pText1->GetListOfLines()->Last())->SetTextColor(kBlue);
	pText1->AddText(TString::Format("Medium: %.0f", (yield3 / yield1 * 100)));
	((TText*)pText1->GetListOfLines()->Last())->SetTextColor(kGreen+2);
	pText1->SetTextSize(0.045);
	pText1->SetFillColor(0);
	pText1->Draw("");



	// create the output structure, in case it doesn't exist yet
	string cmd = string("mkdir PiZeroStudy/");
	system(cmd.c_str());

	cankres1->SaveAs((TString)"PiZeroStudy/PiZeroFit" + ".root");
	cankres1->SaveAs((TString)"PiZeroStudy/PiZeroFit" + ".pdf");
	cankres1->SaveAs((TString)"PiZeroStudy/PiZeroFit" + ".png");


}