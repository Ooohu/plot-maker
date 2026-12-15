#include "utility/PlotHelper.h"

#include <iostream>
#include <fstream>
#include <sstream>

//#include "LoadSamples_sys.h"
#include "LoadSamples_Full.h"//for combined bkg files
//#include "LoadSamples_Raw.h"
#include "VarsList.C"
//#include "VarsList_TEMPLATE.C"

#include "CommonCut.C"

#include <TH1D.h>


void TTree2Multisim_TEMPLATE(){
	//Configure class Samples: name, input file, tree name, cut
	//DIR /pnfs/uboone/persistent/users/klin/MCC9/ntuples

	TString Label = "Sys_Multisim_TEMPLATE";
	std::vector< TString > tag={"MASSTAG"};
	//    std::vector< TString > tag={ "ma003", "ma0093", "ma011", "ma0146", "ma03", "ma04", "ma052", "ma068", "ma084"};
	//    std::stringstream text_buffer;

	Samples sampleCV    = LoadTEMPLATE (tag[0]);

	int NumUNIGenie = NGENIE;//600
	int NumUNIReInt = NREINT;//1000
	int NumUNIFlux = NFLUX;//600
	bool AreaNormalized = true;




	// PREPARE SAMPLES -----------------------------------------------------------------
	//    double PlotPOT = 2.37E20;//R1
	double PlotPOT = 2E21;

	// PRECUT --------------------------------------------------------------------------------
	TString Precut = GetCut();
	sampleCV.AddDefinition( Precut);

	// Configure class Var: varaibles, axis name, binnings  ----------------------------------
	std::vector< Vars> allVar = SetMultipleVars();

	//SO THIS IS GONNA BE DIFFERNT, only one file is needed, 
	// CV holds weight_cv*weight_spline*ppfx_cv_UBPPFXCV OR weightSplineTimesTune
	// Varaitions holds weight_cv*weight_spline*ppfx_ms_UBPPFX[i]

	//--> Draw Stacked Histograms
	ROOT::EnableImplicitMT();  // multithreading
	int Counter = 0;
	for(Vars & temp_var : allVar){

		std::cout << temp_var.GetAxisLabel() << std::endl;
		if(NumUNIGenie>0){//GenieVariatinos
			auto hists = makeHists_RDF(
					sampleCV, temp_var, 
					"ppfx_cv*weightSplineTimesTune", 
					"ppfx_cv*weightsGenie",
					NumUNIGenie);//CV weight & universe weights (added [k] iteration later on

			// --- Style and scale CV ---
			TH1D* cv = hists.cv.GetPtr();

			double scale = (AreaNormalized)? 1.0/cv->Integral():sampleCV.GetScale() * PlotPOT / sampleCV.GetPOT();
			cv->SetDirectory(0);//Not solving the problem, so may not work;
			MakeBeautiHistCV(cv);
			cv->Scale(scale);
			std::cout << sampleCV.GetSampleName() << "\n Genie CV integral: " << cv->Integral() << std::endl;

			// --- Style and scale universes ---
			int lightColor = TColor::GetColorTransparent(kAzure+7, 0.6);
			std::vector<TH1D*> universes;
			for (auto& u : hists.univ) {
				TH1D* hu = u.GetPtr();
				hu->SetDirectory(0);
				MakeBeautiHistVariations(hu, lightColor);
				hu->Scale(scale);
				universes.push_back(hu);//Fill vector<TH1D*>
			}
			std::cout<<std::endl;

			// --- Legend ---
			TLegend* leg = LoadLegend();
			leg->SetTextSize(0.15);
			leg->AddEntry(cv, sampleCV.GetSampleName(), "fl");
			leg->AddEntry(hists.univ[0].GetPtr(), Form("#splitline{%d Variations:}{Genie XSec.}", NumUNIGenie), "fl");

			// --- Draw everything ---
			draw_variations_v3(
					cv, universes, leg,
					MakeSafeName(Label + "_GenieVariations_" + temp_var.GetAxisLabel()) + "__" + MakeSuffix(Precut),
					temp_var.GetAxisLabel(),
					(AreaNormalized)? "Event Rate (Area-Normalized to CV)":Form("Event Rate in %gPOT", PlotPOT),
					temp_var.GetIsLog()
					);

			std::cout<<"Summary of Genie universes"<<std::endl;
			std::cout<<PrintSysError(cv, universes);

		}


		Counter = 0;//Reset
		if(NumUNIReInt>0){//ReIntVariatinos
			auto hists = makeHists_RDF(
					sampleCV, temp_var, 
					"ppfx_cv*weightSplineTimesTune", 
					"ppfx_cv*weightSplineTimesTune*weightsReint",
					NumUNIReInt);//CV weight & universe weights (added [k] iteration later on


			// --- Style and scale CV ---
			TH1D* cv = hists.cv.GetPtr();
			double scale = (AreaNormalized)? 1.0/cv->Integral():sampleCV.GetScale() * PlotPOT / sampleCV.GetPOT();
			cv->SetDirectory(0);
			MakeBeautiHistCV(cv);
			cv->Scale(scale);
			std::cout << sampleCV.GetSampleName() << " ReInt CV integral: " << cv->Integral() << std::endl;

			// --- Style and scale universes ---
			int lightColor = TColor::GetColorTransparent(kTeal-6, 0.6);
			std::vector<TH1D*> universes;
			for (auto& u : hists.univ) {
				TH1D* hu = u.GetPtr();
				hu->SetDirectory(0);
				MakeBeautiHistVariations(hu, lightColor);
				hu->Scale(scale);
				universes.push_back(hu);//Fill vector<TH1D*>
			}
			std::cout<<std::endl;


			// --- Legend ---
			TLegend* leg = LoadLegend();
			leg->SetTextSize(0.15);
			leg->AddEntry(cv, sampleCV.GetSampleName(), "fl");
			leg->AddEntry(hists.univ[0].GetPtr(), Form("#splitline{%d Variations:}{ReInt}", NumUNIReInt), "fl");

			// --- Draw everything ---
			draw_variations_v3(
					cv, universes, leg,
					MakeSafeName(Label + "_ReIntVariations_" + temp_var.GetAxisLabel()) + "__" + MakeSuffix(Precut),
					temp_var.GetAxisLabel(),
					(AreaNormalized)? "Event Rate (Area-Normalized to CV)":Form("Event Rate in %gPOT", PlotPOT),
					temp_var.GetIsLog()
					);

			std::cout<<"Summary of Reint universes"<<std::endl;
			std::cout<<PrintSysError(cv, universes);
		}


		Counter = 0;//Reset
		if(NumUNIFlux>0){//FluxVariatinos
			auto hists = makeHists_RDF(
					sampleCV, temp_var, 
					"ppfx_cv*weightSplineTimesTune", 
					"weightSplineTimesTune*weightsFlux",
					NumUNIFlux);//CV weight & universe weights (added [k] iteration later on

			// --- Style and scale CV ---
			TH1D* cv = hists.cv.GetPtr();
			double scale = (AreaNormalized)? 1.0/cv->Integral():sampleCV.GetScale() * PlotPOT / sampleCV.GetPOT();
			cv->SetDirectory(0);
			MakeBeautiHistCV(cv);
			cv->Scale(scale);
			std::cout << sampleCV.GetSampleName() << " Flux CV integral: " << cv->Integral() << std::endl;

			// --- Style and scale universes ---
			int lightColor = TColor::GetColorTransparent(kOrange+7, 0.6);
			std::vector<TH1D*> universes;
			for (auto& u : hists.univ) {
				TH1D* hu = u.GetPtr();
				hu->SetDirectory(0);
				MakeBeautiHistVariations(hu, lightColor);
				hu->Scale(scale);
				universes.push_back(hu);//Fill vector<TH1D*>
			}
			std::cout<<std::endl;

			// --- Legend ---
			TLegend* leg = LoadLegend();
			leg->SetTextSize(0.15);
			leg->AddEntry(cv, sampleCV.GetSampleName(), "fl");
			leg->AddEntry(hists.univ[0].GetPtr(), Form("#splitline{%d Variations:}{Flux}", NumUNIFlux), "fl");

			// --- Draw everything ---
			draw_variations_v3(
					cv, universes, leg,
					MakeSafeName(Label + "_FluxVariations_" + temp_var.GetAxisLabel()) + "__" + MakeSuffix(Precut),
					temp_var.GetAxisLabel(),
					(AreaNormalized)? "Event Rate (Area-Normalized to CV)":Form("Event Rate in %gPOT", PlotPOT),
					temp_var.GetIsLog()
					);

			std::cout<<"Summary of Flux universes"<<std::endl;
			std::cout<<PrintSysError(cv, universes);

		}

	}//Next variable
}
