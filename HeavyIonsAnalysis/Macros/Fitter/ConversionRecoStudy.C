/////////////////////////////////////////////////
/// Code to study different polarization scenarios 
///////////////////////////////////////////////

/// Based on AcceptanceEfficiency, but removing constraints on muons - requiring only J/psi acceptance in the denominators

//// dealing with the prefilter that is present in the official MC: a new private MC with the same setting as the official, used to correct muon acceptance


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

#include "../../Macros/tdrstyle.C"
#include "../../Macros/CMS_lumi.C"
#include "../../Macros/ChiTreeInit.C"
#include "../../Macros/ChiFitterInit.h"


using namespace std;

//const int PythCode_chic0 = 10441; //Pythia codes
//const int PythCode_chic1 = 20443;
//const int PythCode_chic2 = 445;

double bins_pT_conv[] = {0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 5.0, 10.0};
int  nbins_pT_conv = sizeof(bins_pT_conv) / sizeof(double) - 1;

double bins_eta[] = { -2.4, -1.6, -1.0, 0.0 , 1.0, 1.6, 2.4 };
int  nbins_eta = sizeof(bins_eta) / sizeof(double) - 1;

int weird_decay_counter = 0;

int ConversionRecoStudy(double lambdaTheta1 = 0.00, double lambdaTheta2 = 0.00, const char* fileOut = "Chic_ConversionRecoStudy_vTest-bothDir", int PhotSystIdx = 0, const char* fileInMC = "/eos/cms/store/group/phys_heavyions/okukral/Chi_c/Chi_c_pPb8TeV_MC-Official_v3-bothDir.root", const char* fileMCWeight = "MCWeight_v2.root"){
	//int PhotSystIdx = 0;
	
	gStyle->SetOptStat(1111);
	gROOT->ProcessLine("#include <vector>");

	// load the MC weights
	TH1D* h_weightPVtrk;
	TFile* fMCWeight = new TFile(fileMCWeight, "READ");
	h_weightPVtrk= (TH1D*)fMCWeight->Get("h_weightPVtrk");
	h_weightPVtrk->SetDirectory(0);

	fMCWeight->Close();

	/////////////////////////////
	//  Major Part of  CORRECTION  //////
	///////////////////////////

	TH1D* pT_conv_den = new TH1D("pT_conv_den", "pT_conv_den; p_{T}", nbins_pT_conv, bins_pT_conv);
	TH1D* pT_conv_num = new TH1D("pT_conv_num", "pT_conv_num; p_{T}", nbins_pT_conv, bins_pT_conv);
        TH1D* pT_conv_num_highPurity = new TH1D("pT_conv_num_highPurity", "pT_conv_num_highPurity; p_{T}", nbins_pT_conv, bins_pT_conv);
        TH1D* pT_conv_num_veryLoose = new TH1D("pT_conv_num_veryLoose", "pT_conv_num_veryLoose; p_{T}", nbins_pT_conv, bins_pT_conv);
        TH1D* pT_conv_num_Loose = new TH1D("pT_conv_num_Loose", "pT_conv_num_Loose; p_{T}", nbins_pT_conv, bins_pT_conv);
        TH1D* pT_conv_num_Medium = new TH1D("pT_conv_num_Medium", "pT_conv_num_Medium; p_{T}", nbins_pT_conv, bins_pT_conv);
        TH1D* pT_conv_num_Tight = new TH1D("pT_conv_num_Tight", "pT_conv_num_Tight; p_{T}", nbins_pT_conv, bins_pT_conv);

	TH1D* eta_conv_den = new TH1D("eta_conv_den", "eta_conv_den; #eta", nbins_y, bins_y);
	TH1D* eta_conv_num = new TH1D("eta_conv_num", "eta_conv_num; #eta", nbins_y, bins_y);
        TH1D* eta_conv_num_highPurity = new TH1D("eta_conv_num_highPurity", "eta_conv_num; #eta", nbins_y, bins_y);
        TH1D* eta_conv_num_veryLoose = new TH1D("eta_conv_num_veryLoose", "eta_conv_num_veryLoose; #eta", nbins_y, bins_y);
        TH1D* eta_conv_num_Loose = new TH1D("eta_conv_num_Loose", "eta_conv_num_Loose; #eta", nbins_y, bins_y);
        TH1D* eta_conv_num_Medium = new TH1D("eta_conv_num_Medium", "eta_conv_num_Medium; #eta", nbins_y, bins_y);
        TH1D* eta_conv_num_Tight = new TH1D("eta_conv_num_Tight", "eta_conv_num_Tight; #eta", nbins_y, bins_y);

        TH2D* conv_den = new TH2D("conv_den", "conv_den; p_{T}; #eta", nbins_pT_conv, bins_pT_conv, nbins_y, bins_y);
	TH2D* conv_num = new TH2D("conv_num", "conv_num; p_{T}; #eta", nbins_pT_conv, bins_pT_conv, nbins_y, bins_y);
	TH2D* conv_num_highPurity = new TH2D("conv_num_highPurity", "conv_num_highPurity; p_{T}; #eta", nbins_pT_conv, bins_pT_conv, nbins_y, bins_y);	
        TH2D* conv_num_veryLoose = new TH2D("conv_num_veryLoose", "conv_num_veryLoose; p_{T}; #eta", nbins_pT_conv, bins_pT_conv, nbins_y, bins_y);
        TH2D* conv_num_Loose = new TH2D("conv_num_Loose", "conv_num_Loose; p_{T}; #eta", nbins_pT_conv, bins_pT_conv, nbins_y, bins_y);
        TH2D* conv_num_Medium = new TH2D("conv_num_Medium", "conv_num_Medium; p_{T}; #eta", nbins_pT_conv, bins_pT_conv, nbins_y, bins_y);
        TH2D* conv_num_Tight = new TH2D("conv_num_Tight", "conv_num_Tight; p_{T}; #eta", nbins_pT_conv, bins_pT_conv, nbins_y, bins_y);

	pT_conv_den->Sumw2();
	eta_conv_den->Sumw2();

	pT_conv_num->Sumw2();
	eta_conv_num->Sumw2();
	pT_conv_num_highPurity->Sumw2();
	eta_conv_num_highPurity->Sumw2();
	pT_conv_num_veryLoose->Sumw2();
	eta_conv_num_veryLoose->Sumw2();
        pT_conv_num_Loose->Sumw2();
	eta_conv_num_Loose->Sumw2();
        pT_conv_num_Medium->Sumw2();
	eta_conv_num_Medium->Sumw2();
        pT_conv_num_Tight->Sumw2();
	eta_conv_num_Tight->Sumw2();	

	conv_num->Sumw2();
	conv_num_highPurity->Sumw2();
	conv_num_veryLoose->Sumw2();
        conv_num_Loose->Sumw2();
        conv_num_Medium->Sumw2();
        conv_num_Tight->Sumw2();

	/////////////////HISTOGRAM OF CHIC1////////////////////////

	TH1D* chic1_pT_conv_den = new TH1D("chic1_pT_conv_den", "chic1_pT_conv_den; p_{T}", nbins_pT_conv, bins_pT_conv);
	TH1D* chic1_pT_conv_num = new TH1D("chic1_pT_conv_num", "chic1_pT_conv_num; p_{T}", nbins_pT_conv, bins_pT_conv);

	TH1D* chic1_eta_conv_den = new TH1D("chic1_eta_conv_den", "chic1_eta_conv_den; eta", nbins_y, bins_y);
	TH1D* chic1_eta_conv_num = new TH1D("chic1_eta_conv_num", "chic1_eta_conv_num; eta", nbins_y, bins_y);


	chic1_pT_conv_den->Sumw2();
	chic1_eta_conv_den->Sumw2();

	chic1_pT_conv_num->Sumw2();
	chic1_eta_conv_num->Sumw2();


	/////////////////HISTOGRAM OF CHIC2//////////////////////// 

	TH1D* chic2_conv_den = new TH1D("chic2_conv_den", "chic2_conv_den; p_{T}", nbins_pT_conv, bins_pT_conv);
	TH1D* chic2_conv_num = new TH1D("chic2_conv_num", "chic2_conv_num; p_{T}", nbins_pT_conv, bins_pT_conv);

	TH1D* chic2_eta_conv_den = new TH1D("chic2_eta_den", "chic2_eta_den; eta", nbins_y, bins_y);
	TH1D* chic2_eta_conv_num = new TH1D("chic2_eta_num", "chic2_eta_num; eta", nbins_y, bins_y);

	chic2_conv_den->Sumw2();
	chic2_eta_conv_den->Sumw2();

	chic2_conv_num->Sumw2();
	chic2_eta_conv_num->Sumw2();

	///////////////////////////////////////////////////////
	////  M A I N   M C   /////////////////////////////
	/////////////////////////////////////////////////////

	// Here we correct for polarization effects for everything else - "MAJOR PART"


	TFile* fMC = new TFile(fileInMC, "READ");


	TTree* event_tree = (TTree*)fMC->Get("ChiRootuple/event_tree");
	if (!event_tree) { 
		cout << "Problem with event Tree";
		return 1;
	}

	LoadChiBranches(event_tree, true);

	
	Long64_t nentries = event_tree->GetEntries();
	cout << "n entries: "<<nentries << endl;
	//if (nentries > 50000) { nentries = 100000; cout << "running on test sample" << endl; }


	for (Long64_t i = 0; i < nentries; i++) 
        {

		event_tree->GetEntry(i);

		if (i % 10000 == 0) { cout << "event: " << i << " done: " << 100 * i / nentries << "%" << endl; }

		//in the latest MC, a few chic decay weirdly (no phot, or no J/psi) - skip those
		if (gen_Jpsi_pt->size() != 1 || gen_muon_pt->size() != 2 || gen_phot_pt->size() != 1 || gen_isGoodChicDecay->at(0) == false )
		{
			weird_decay_counter++;
			continue;
		}

                // conversion
		double pt_conv =  gen_phot_pt->at(0);//convGen_pt->at(0);
                double eta_conv = gen_phot_eta->at(0);

                // muons from J/Psi
		double eta1 = gen_muon_eta->at(0);
		double pt1 = gen_muon_pt->at(0);
		double eta2 = gen_muon_eta->at(1);
		double pt2 = gen_muon_pt->at(1);
		double eta_phot = gen_phot_eta->at(0);
		double pt_phot = gen_phot_pt->at(0);

		double eta_Jpsi = gen_Jpsi_eta->at(0);
		double pt_Jpsi = gen_Jpsi_pt->at(0);
		TLorentzVector* LVJpsi = (TLorentzVector*)gen_Jpsi_p4->At(0);
		double rap_Jpsi = LVJpsi->Rapidity();
		int muonPos1 = MuonMCMatched(0);
		int muonPos2 = MuonMCMatched(1);
		int JpsiPos = DimuonPassAllCutsMC(0);
		int matchJpsiPos = DimuonMCMatched(0); //includes those that don't pass the cuts, but reco exists
		int matchPositionConv = PhotMCMatched(0);

		int chicPos = ChiPassAllCutsExceptConversionIDMC(0);//ChiPassAllCutsMC(0);
		TLorentzVector* LVmuon1 = (TLorentzVector*)gen_muon_p4->At(0);

		bool JpsiInAcceptance = DimuonAcceptance(rap_Jpsi, pt_Jpsi);  
		bool muon1InAcceptance = MuonAcceptance(eta1, pt1);
		bool muon2InAcceptance = MuonAcceptance(eta2, pt2);

		if (JpsiInAcceptance==true && muon1InAcceptance==true && muon2InAcceptance == true) // J/psi has to be in acceptance and muon also in acceptance (we fixed that in previous step)
		{
			double nTrack_inPV = ntracks_inEvent; //here use total ntrack, since unless there is reconstructed J/psi, we don't know what vertex to chose (total is the greatest PV)
			double MCweight = h_weightPVtrk->GetBinContent(h_weightPVtrk->FindBin(nTrack_inPV));
			double rap_Jpsi_corrections = rap_Jpsi; // rap_Jpsi not flipped, corrections yes
			if (ispPb == true) { //direction dependent stuff
				MCweight = 1.28*MCweight*WeightForMC_pTpart(pt_Jpsi)*WeightPhotonAcceptanceSystematic(pt_phot, PhotSystIdx);
			}
			else
			{
				MCweight = 0.72*MCweight*WeightForMC_pTpart(pt_Jpsi)*WeightPhotonAcceptanceSystematic(pt_phot, PhotSystIdx);
				rap_Jpsi_corrections = -rap_Jpsi_corrections;
			}

			///////////////////////////////////////
			// polarization reweighting based on MC
			///////////////////////////////////////
			double polarizedWeight = 1.0;

			// check pdgId : whether chic_1 or chic_2
			int pdgId = gen_pdgId->at(0);
			// get LorentzVector of positive charged muon from J/Psi decays
			TLorentzVector* LVmuonPositive = new TLorentzVector();
			double charge1 = gen_muon_charge->at(0);
			double charge2 = gen_muon_charge->at(1);
			if (charge1 > 0) {
				LVmuonPositive = (TLorentzVector*)gen_muon_p4->At(0);
			}
			else {
				LVmuonPositive = (TLorentzVector*)gen_muon_p4->At(1);
			}
			// get the polarization reweighting based on lambdaTheta for chic_1 or chic_2
			if (pdgId == PythCode_chic1) {
				//polarizedWeight = PolarizationWeight(LVJpsi, LVmuonPositive, lambdaTheta1);
				//cout << "chic1 weight " << polarizedWeight << endl;
				polarizedWeight = PolarizationWeight_ChicStateWeighted(LVJpsi, LVmuonPositive, pdgId, lambdaTheta1);
				//cout << "chic1 weight with direction " << polarizedWeight << endl;
			}
			if (pdgId == PythCode_chic2) {
				//polarizedWeight = PolarizationWeight(LVJpsi, LVmuonPositive, lambdaTheta2);
				//cout << "chic2 weight " << polarizedWeight << endl;
				polarizedWeight = PolarizationWeight_ChicStateWeighted(LVJpsi, LVmuonPositive, pdgId, lambdaTheta2);
				//cout << "chic2 weight with direction " << polarizedWeight << endl;
			}
			double MCweightPol = MCweight * polarizedWeight;

		        ///////////////////////////////////////
		        // most of the correction for chic/Jpsi ratio
		        ///////////////////////////////////////

			// histogram for conversion acceptance study  
                        pT_conv_den->Fill(pt_conv, MCweightPol);
                        eta_conv_den->Fill(eta_conv, MCweightPol);
                        conv_den->Fill(pt_conv, eta_conv, MCweightPol);

	
			if (chicPos > -1) //found chic -> numerator and conversion in acceptance but no ID requirements
			{
                            // fill reconstructed conversion variables
                            int convPos = chi_daughterConv_position->at(chicPos);
                            pt_conv = conv_pt->at(convPos);
                            eta_conv = conv_eta->at(convPos);

                            pT_conv_num->Fill(pt_conv, MCweightPol);
			    eta_conv_num->Fill(eta_conv, MCweightPol);
			    conv_num->Fill(pt_conv, eta_conv, MCweightPol);

                            if (convQuality_isHighPurity->at(convPos) == 1){ // high purity track

				pT_conv_num_highPurity->Fill(pt_conv, MCweightPol);
			        eta_conv_num_highPurity->Fill(eta_conv, MCweightPol);
			        conv_num_highPurity->Fill(pt_conv, eta_conv, MCweightPol);

		            }


                            if(PhotSelectionPassVeryLoose(convPos)){
                                 pT_conv_num_veryLoose->Fill(pt_conv, MCweightPol);
				 eta_conv_num_veryLoose->Fill(eta_conv, MCweightPol);
			         conv_num_veryLoose->Fill(pt_conv, eta_conv, MCweightPol);
		            }
                            if(PhotSelectionPassLoose(convPos)){
                                 pT_conv_num_Loose->Fill(pt_conv, MCweightPol);
				 eta_conv_num_Loose->Fill(eta_conv, MCweightPol);
			         conv_num_Loose->Fill(pt_conv, eta_conv, MCweightPol);
		            }
                            if(PhotSelectionPassMedium(convPos)){
                                 pT_conv_num_Medium->Fill(pt_conv, MCweightPol);
				 eta_conv_num_Medium->Fill(eta_conv, MCweightPol);
			         conv_num_Medium->Fill(pt_conv, eta_conv, MCweightPol);
			    }
                            if(PhotSelectionPassTight(convPos)){
                                 pT_conv_num_Tight->Fill(pt_conv, MCweightPol);
				 eta_conv_num_Tight->Fill(eta_conv, MCweightPol);
			         conv_num_Tight->Fill(pt_conv, eta_conv, MCweightPol);
			    }			

			    //////////////////////////////////
			    // Chic1 to Chic2 ratio 
			    ///////////////////////////////////
			    // Chic1 
			    if (gen_pdgId->at(0) == PythCode_chic1) {

				chic1_pT_conv_den->Fill(pt_conv, MCweightPol);
				chic1_eta_conv_den->Fill(eta_conv, MCweightPol);

				if (chicPos > -1) {
				    chic1_pT_conv_num->Fill(pt_conv, MCweightPol);
				    chic1_eta_conv_num->Fill(eta_conv, MCweightPol);
                                } 

			   }  
			   // Chic2
			   if (gen_pdgId->at(0) == PythCode_chic2) {

				chic2_conv_den->Fill(pt_conv, MCweightPol);
				chic2_eta_conv_den->Fill(eta_conv, MCweightPol);

				if (chicPos > -1) {
				    chic2_conv_num->Fill(pt_conv, MCweightPol);
				    chic2_eta_conv_num->Fill(eta_conv, MCweightPol);
				} 
			   }
		
                  } // found chic

		} // J/Psi in the acceptance

		

	} //end of event loop

	cout << "weird decays: " << weird_decay_counter << "  out of  " << nentries << endl;

	//////////////////////////////////////////////////////////////
	// WRITE IN THE FILE
	//////////////////////////////////////////////////////////////

        std::string slambda1 = std::to_string(lambdaTheta1).substr(0,4);
        if(lambdaTheta1<0) {slambda1 = std::to_string(lambdaTheta1).substr(0,5);}
        std::string slambda2 = std::to_string(lambdaTheta2).substr(0,4);
        if(lambdaTheta2<0) {slambda2 = std::to_string(lambdaTheta2).substr(0,5);}

        TFile* fout = new TFile(TString(fileOut)+"_lambdaTheta1_"+TString(slambda1)+"_lambdaTheta2_"+slambda2+".root", "RECREATE");

	//// write the major part of the corrections
	pT_conv_den->Write();
	eta_conv_den->Write();

	pT_conv_num->Write();
	eta_conv_num->Write();
	pT_conv_num_highPurity->Write();
	eta_conv_num_highPurity->Write();
	pT_conv_num_veryLoose->Write();
	eta_conv_num_veryLoose->Write();
	pT_conv_num_Loose->Write();
	eta_conv_num_Loose->Write();
	pT_conv_num_Medium->Write();
	eta_conv_num_Medium->Write();
	pT_conv_num_Tight->Write();
	eta_conv_num_Tight->Write();

        conv_den->Write();

	conv_num->Write();
	conv_num_highPurity->Write();	
	conv_num_veryLoose->Write();
	conv_num_Loose->Write();
	conv_num_Medium->Write();
	conv_num_Tight->Write();

	chic1_pT_conv_den->Write();
	chic1_eta_conv_den->Write();
	chic1_pT_conv_num->Write();
	chic1_eta_conv_num->Write();

	chic2_conv_den->Write();
	chic2_eta_conv_den->Write();
	chic2_conv_num->Write();
	chic2_eta_conv_num->Write();

	fout->Close();
	fMC->Close();
	cout << "END" << endl;
	return 0;

}
