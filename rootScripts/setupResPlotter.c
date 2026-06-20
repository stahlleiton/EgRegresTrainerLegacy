{
  //binning
  const std::vector<double> centBins = {0,10,20,30,40,50,60,70,80,100};
  const std::vector<double> etaBinsUPC = {0,0.5,1.0,1.4442,1.566,2.0,2.5,3.0};
  const std::vector<double> etaBinsPbPb = {0,1.4442,1.566,2.5};
  const std::vector<double> etOneBinPbPb = {0,500};
  const std::vector<double> etOneLowBinPbPb = {10,30};
  const std::vector<double> etBinsUPC = {0.5,2,4,6,8,50};
  const std::vector<double> etBinsEle = {1,5,10,20,40,80,120,160,200,250,300,350,400,450,500};
  const std::vector<double> etBinsPho = {5,10,20,40,80,120,160,200,250,300,350,400,450,500};
  const std::vector<double> etBinsPbPb = {10,20,40,80,120,160,200,250,300,350,400,450,500};

  // official binning
  const std::vector<double> centBinsOFF = {0,5,10,15,20,25,30,35,40,45,50,60,70,80,100};
  const std::vector<double> etaBinsOFF = {0,0.5,1.0,1.4442,1.566,2.0,2.5,3.0};
  const std::vector<double> etBinsOFF = {0,50,200,500};
  
  //suppressing noisy fits
  RooMsgService::instance().setGlobalKillBelow(RooFit::FATAL); 
  RooMsgService::instance().setSilentMode(true);
  gErrorIgnoreLevel = kError;
  
  //Directories for making trees
  const std::map<std::string, std::string> baseDirectory = {
    { "Run3_2023_PbPb", "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2023" },
    { "Run3_2024_PbPb", "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2024" },
    { "Run3_2025_PbPb", "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2025" },
    { "Run3_2023_UPC", "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2023" },
    { "Run3_2024_UPC", "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2024" },
    { "Run3_2025_UPC", "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2025" },
    { "Run3_2023_UPC_LowPtGsdEle", "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2023" },
    { "Run3_2024_UPC_LowPtGsdEle", "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2024" },
    { "Run3_2025_UPC_LowPtGsdEle", "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2025" },
    { "Run3_2025_OO", "/eos/cms/store/group/phys_heavyions/anstahll/CERN/OO2025" },
    { "Run3_2025_NeNe", "/eos/cms/store/group/phys_heavyions/anstahll/CERN/NeNe2025" }
  };
  auto ntupleDirectory = [&](const std::string& era) {
    return baseDirectory.at(era)+"/NTUple/EGTree";
  };
  auto resultsDirectory = [&](const std::string& era, const std::string& obj="Pho", const std::string& v="V1", const bool isMiniAOD=false, const std::string& sdir=".") {
    return baseDirectory.at(era)+"/Regression/"+sdir+"/results"+obj+v+"_"+(isMiniAOD?"MAOD":"RECO")+"_"+era;
  };

  // Photons
  const std::map<std::string, std::string> ntupleRealIC_RECO_Pho = {
    { "Run3_2023_PbPb", "EGTree_DoublePhoton_FlatPt10To500_RealEcalIC_Hydjet_MC_HIRun2023_2026_06_11.root" },
    { "Run3_2024_PbPb", "EGTree_DoublePhoton_FlatPt10To500_RealEcalIC_Hydjet_MC_HIRun2024_2026_06_05.root" },
    { "Run3_2025_PbPb", "EGTree_DoublePhoton_FlatPt10To500_RealEcalIC_Hydjet_MC_HIRun2025_2026_06_11.root" },
    { "Run3_2024_UPC", "EGTree_DoublePhoton_FlatPt0p5To50_RealEcalIC_UPC_MC_HIRun2024_2026_06_11.root" },
    { "Run3_2025_UPC", "EGTree_DoublePhoton_FlatPt0p5To50_RealEcalIC_UPC_MC_HIRun2025_2026_06_11.root" },
    { "Run3_2025_OO", "EGTree_DoublePhoton_FlatPt10To500_RealEcalIC_Hijing_MC_OORun2025_2026_06_11.root" },
    { "Run3_2025_NeNe", "EGTree_DoublePhoton_FlatPt10To500_RealEcalIC_Hijing_MC_NeNeRun2025_2026_06_11.root" },
  };
  const std::map<std::string, std::string> ntupleRealIC_MAOD_Pho = {
    { "Run3_2023_PbPb", "EGTree_DoublePhoton_FlatPt10To500_RealEcalIC_Hydjet_MiniAOD_MC_HIRun2023_2026_06_11.root" },
    { "Run3_2024_PbPb", "EGTree_DoublePhoton_FlatPt10To500_RealEcalIC_Hydjet_MiniAOD_MC_HIRun2024_2026_06_05.root" },
    { "Run3_2025_PbPb", "EGTree_DoublePhoton_FlatPt10To500_RealEcalIC_Hydjet_MiniAOD_MC_HIRun2025_2026_06_11.root" },
    { "Run3_2024_UPC", "EGTree_DoublePhoton_FlatPt0p5To50_RealEcalIC_UPC_MiniAOD_MC_HIRun2024_2026_06_11.root" },
    { "Run3_2025_UPC", "EGTree_DoublePhoton_FlatPt0p5To50_RealEcalIC_UPC_MiniAOD_MC_HIRun2025_2026_06_11.root" },
    { "Run3_2025_OO", "EGTree_DoublePhoton_FlatPt10To500_RealEcalIC_Hijing_MiniAOD_MC_OORun2025_2026_06_11.root" },
    { "Run3_2025_NeNe", "EGTree_DoublePhoton_FlatPt10To500_RealEcalIC_Hijing_MiniAOD_MC_NeNeRun2025_2026_06_11.root" },
  };
  auto step3Name_Pho = [](const std::string& era) {
    return "regPhoEcal"+era+"_RealIC_RealTraining_stdVar_stdCuts_ntrees1500_applied.root";
  };

  // Electrons
  const std::map<std::string, std::string> ntupleRealIC_RECO_Ele = {
    { "Run3_2023_PbPb", "EGTree_DoubleElectron_FlatPt1To500_RealEcalIC_Hydjet_MC_HIRun2023_2026_06_11.root" },
    { "Run3_2024_PbPb", "EGTree_DoubleElectron_FlatPt1To500_RealEcalIC_Hydjet_MC_HIRun2024_2026_06_11.root" },
    { "Run3_2025_PbPb", "EGTree_DoubleElectron_FlatPt1To500_RealEcalIC_Hydjet_MC_HIRun2025_2026_06_11.root" },
    { "Run3_2024_UPC", "EGTree_DoubleElectron_FlatPt0p5To50_RealEcalIC_UPC_MC_HIRun2024_2026_06_11.root" },
    { "Run3_2025_UPC", "EGTree_DoubleElectron_FlatPt0p5To50_RealEcalIC_UPC_MC_HIRun2025_2026_06_11.root" },
    { "Run3_2024_UPC_LowPtGsdEle", "" },
    { "Run3_2025_UPC_LowPtGsdEle", "" },
    { "Run3_2025_OO", "EGTree_DoubleElectron_FlatPt1To500_RealEcalIC_Hijing_MC_OORun2025_2026_06_11.root" },
    { "Run3_2025_NeNe", "EGTree_DoubleElectron_FlatPt1To500_RealEcalIC_Hijing_MC_NeNeRun2025_2026_06_11.root" },
  };
  const std::map<std::string, std::string> ntupleRealIC_MAOD_Ele = {
    { "Run3_2023_PbPb", "EGTree_DoubleElectron_FlatPt1To500_RealEcalIC_Hydjet_MiniAOD_MC_HIRun2023_2026_06_11.root" },
    { "Run3_2024_PbPb", "EGTree_DoubleElectron_FlatPt1To500_RealEcalIC_Hydjet_MiniAOD_MC_HIRun2024_2026_06_11.root" },
    { "Run3_2025_PbPb", "EGTree_DoubleElectron_FlatPt1To500_RealEcalIC_Hydjet_MiniAOD_MC_HIRun2025_2026_06_11.root" },
    { "Run3_2024_UPC", "EGTree_DoubleElectron_FlatPt0p5To50_RealEcalIC_UPC_MiniAOD_MC_HIRun2024_2026_06_11.root" },
    { "Run3_2025_UPC", "EGTree_DoubleElectron_FlatPt0p5To50_RealEcalIC_UPC_MiniAOD_MC_HIRun2025_2026_06_11.root" },
    { "Run3_2024_UPC_LowPtGsdEle", "" },
    { "Run3_2025_UPC_LowPtGsdEle", "" },
    { "Run3_2025_OO", "EGTree_DoubleElectron_FlatPt1To500_RealEcalIC_Hijing_MiniAOD_MC_OORun2025_2026_06_11.root" },
    { "Run3_2025_NeNe", "EGTree_DoubleElectron_FlatPt1To500_RealEcalIC_Hijing_MiniAOD_MC_NeNeRun2025_2026_06_11.root" },
  };
  auto step3Name_Ele = [](const std::string& era) {
    return "regEleEcalTrk"+era+"_RealIC_stdVar_stdCuts_ntrees1500_applied.root";
  };

  // SuperClusters
  auto step3Name_SC = [](const std::string& era) {
    return era+"_RealIC_RealTraining_stdVar_stdCuts_ntrees1500_applied.root";
  };

  auto getTree = [](const std::string& file1, const std::string& file2) {
    auto tree1 = HistFuncs::makeChain("egRegTree",file1.c_str(),1,1,1);
    auto tree2 = HistFuncs::makeChain("egRegTreeFriend",file2.c_str(),1,1,1);
    tree1->AddFriend(tree2);
    return tree1;
  };
}
