enum PlotVariable{
	ETA,
	CENT_EB,
	CENT_EE,
};
enum PlotObject{
	ELE,
	PHO,
	SC
};
bool resetDir=true;
void plot(const std::string& era, const bool& dcbFit, const PlotVariable& plotVar, const PlotObject& plotObj, const bool);

void Plotter_OFFICIAL(const std::string& era="Run3_2024_PbPb", const int o=0, const bool isMiniAOD=false)
{
  gSystem->Exec("gmake RegressionTrainerExe -j 8");
  gSystem->Exec("gmake RegressionApplierExe -j 8");
  gROOT->ProcessLine("gROOT->SetBatch(true)");
  gROOT->ProcessLine(".x rootScripts/setupResPlotter.c");
  gROOT->ProcessLine("ResPlotter res");

  // list of physics objects to plot
  const std::vector<PlotObject> plotObj = { PHO , ELE , SC };

  // list of variables to plot
  const std::vector<PlotVariable> plotVar = { ETA, CENT_EB, CENT_EE };

  // perform plots
  for(const auto& var : plotVar)
    plot(era, true, var, plotObj.at(o), isMiniAOD);
}

void plot(const std::string& era, const bool& dcbFit, const PlotVariable& plotVar, const PlotObject& plotObj, const bool isMiniAOD)
{
  const std::string flaM = isMiniAOD ? "true" : "false";
  const std::string dirM = isMiniAOD ? "MAOD" : "RECO";
  const std::string fitType = dcbFit ? "DCB" : "CRUIJF";
  if(dcbFit)
    gROOT->ProcessLine("res.setFitType(ResFitter::FitType::DCB)");
  else
    gROOT->ProcessLine("res.setFitType(ResFitter::FitType::Cruijff)");

  std::string saveLoc,fitsArg;
  std::string baseCuts = "mc.energy>0 && ssFrac.sigmaIEtaIEta>0 && ssFrac.sigmaIPhiIPhi>0";
  gROOT->ProcessLine(("auto dir1 = ntupleDirectory(\""+era+"\");").c_str());
  if(plotObj == ELE){
    gROOT->ProcessLine(("auto dir2 = resultsDirectory(\""+era+"\",\"Ele\",\"V1\","+flaM+",\"OFFICIAL\");").c_str());
    gROOT->ProcessLine(("auto file2 = dir2+\"/\"+step3Name_Ele(\""+era+"\");").c_str());
    gROOT->ProcessLine("auto file1 = file2;");
    baseCuts += " && ele.et>0";
    saveLoc = "/Electron/Ele";
    fitsArg = "1,2";
  }
  else if(plotObj == PHO){
    gROOT->ProcessLine(("auto dir2 = resultsDirectory(\""+era+"\",\"Pho\",\"V1\","+flaM+",\"OFFICIAL\");").c_str());
    gROOT->ProcessLine(("auto file2 = dir2+\"/\"+step3Name_Pho(\""+era+"\");").c_str());
    gROOT->ProcessLine("auto file1 = file2;");
    baseCuts += " && pho.et>0";
    saveLoc = "/Photon/Pho";
    fitsArg = "4,5";
  }
  else if(plotObj == SC){
    gROOT->ProcessLine(("auto dir2 = resultsDirectory(\""+era+"\",\"SC\",\"V1\","+flaM+",\"OFFICIAL\");").c_str());
    gROOT->ProcessLine(("auto file2 = dir2+\"/\"+step3Name_SC(\""+era+"\");").c_str());
    gROOT->ProcessLine("auto file1 = file2;");
    saveLoc = "/SuperCluster/SC";
    fitsArg = "7,8";
  }
  gROOT->ProcessLine("auto tree = getTree(file1,file2);");

  // Variable settings
  const bool isUPC = era.find("UPC")!=std::string::npos;
  std::string var1,var2,binning1,binning2,saveTag;
  if(plotVar==ETA){
    var1     = "mc.pt";
    binning1 = "etBinsOFF";
    var2 	 = "abs(sc.seedEta)";
    binning2 = "etaBinsOFF";
    saveTag  = "Eta";
  }
  else if(plotVar==CENT_EB){
    var1     = "mc.pt";
    binning1 = "etBinsOFF";
    var2 	 = "hi.centrality";
    binning2 = "centBinsOFF";
    saveTag  = "CENT_EB";
    baseCuts += " && abs(sc.seedEta)<1.442";
    if(isUPC) return;
  }
  else if(plotVar==CENT_EE){
    var1     = "mc.pt";
    binning1 = "etBinsOFF";
    var2 	 = "hi.centrality";
    binning2 = "centBinsOFF";
    saveTag  = "CENT_EE";
    baseCuts += " && abs(sc.seedEta)>1.566";
    if(isUPC) return;
  }
  else{
    std::cout << "PLOTTING ERROR: plotVar not correctly chosen" << std::endl;
    return;
  }

  const std::string outdir = "/eos/user/a/anstahll/www/EGammaRegression/OFFICIAL/"+era+"/"+dirM;
  const auto a = outdir+saveLoc;
  if (resetDir) {
    gROOT->ProcessLine(("gSystem->Exec(\"rm -rf "+a.substr(0,a.rfind("/"))+"\");").c_str());
    gROOT->ProcessLine(("gSystem->mkdir(\""+a.substr(0,a.rfind("/"))+"\",kTRUE);").c_str());
    resetDir = false;
  }
  const auto printFits = "res.printFits({"+fitsArg+"},\""+outdir+saveLoc+"_"+fitType+"_"+saveTag+"_\")";
  const auto makeHists = "res.makeHists({tree,nullptr},\"\",\""+baseCuts+"\",\""+var1+"\",\""+var2+"\","+binning1+","+binning2+")";
  gROOT->ProcessLine(makeHists.c_str());
  gROOT->ProcessLine(printFits.c_str());
}
