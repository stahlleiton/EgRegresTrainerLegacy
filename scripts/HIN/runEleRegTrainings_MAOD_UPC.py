#!/usr/bin/env python3

import subprocess
import os
from HIN.regtools_UPC import RegArgs
import argparse

def main():
    parser = argparse.ArgumentParser(description='runs the SC regression trainings')
    parser.add_argument('--era',required=True,help='year to produce for, 2023, 2024, 2025 PbPb UPC are the options')
    parser.add_argument('--input_dir','-i',default='/mercury/data1/harper/EgRegsNtups',help='input directory with the ntuples')
    parser.add_argument('--output_dir','-o',default="results",help='output dir')
    args = parser.parse_args()

    #step 1, run calo only regression on the ideal IC to get the mean
    #step 2, apply the mean to the real IC sample and save the result in a tree
    #step 3, retrain the resolution for the real IC on the corrected energy
    #step 4, run trk-calo regression using the real IC corrections as inputs 

    #event split: ECAL Ideal IC train = eventnr%10=0
    #             ECAL Real IC train = eventnr%10=1
    #             ECAL ECAL-Trk IC train = eventnr%10=2
    run_step1 = True
    run_step2 = True
    run_step3 = True
    run_step4 = True
    
    base_ele_cuts = "(mc.energy>0 && ssFrac.sigmaIEtaIEta>0 && ssFrac.sigmaIPhiIPhi>0 && ele.et>0 && {extra_cuts})"

    if args.era=='Run3_2023_UPC':
        era_name = "Run3_2023_UPC"
        input_ideal_ic  = "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2023/NTUple/EGTree/OFFICIAL_FIXED/EGTree_FIXED_DoubleElectron_FlatPt0p5To50_IdealEcalIC_fwRec_Official_MiniAOD_MC_HIRun2023_2024_09_29.root"
        input_real_ic = "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2023/NTUple/EGTree/OFFICIAL_FIXED/EGTree_FIXED_DoubleElectron_FlatPt0p5To50_RealEcalIC_fwRec_Official_MiniAOD_MC_HIRun2023_2024_09_29.root"
        ideal_eventnr_cut = "evt.eventnr%3==0"  #5million electrons
        real_eventnr_cut = "evt.eventnr%3==1" #5million electrons
        ep_eventnr_cut = "evt.eventnr%3==2" #5million electrons
    elif args.era=='Run3_2023_UPC_LowPtGsdEle':
        era_name = "Run3_2023_UPC_LowPtGsdEle"
        input_ideal_ic  = "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2023/NTUple/EGTree/OFFICIAL_FIXED/EGTree_FIXED_LowPtGsfEle_DE_FlatPt0p5To50_IdealEcalIC_fwRec_Official_MiniAOD_MC_HIRun2023_2024_09_29.root"
        input_real_ic = "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2023/NTUple/EGTree/OFFICIAL_FIXED/EGTree_FIXED_LowPtGsfEle_DE_FlatPt0p5To50_RealEcalIC_fwRec_Official_MiniAOD_MC_HIRun2023_2024_09_29.root"
        ideal_eventnr_cut = "evt.eventnr%3==0"  #5million electrons
        real_eventnr_cut = "evt.eventnr%3==1" #5million electrons
        ep_eventnr_cut = "evt.eventnr%3==2" #5million electrons
    elif args.era=='Run3_2024_UPC':
        era_name = "Run3_2024_UPC"
        input_ideal_ic  = "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2024/NTUple/EGTree/"
        input_real_ic = "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2024/NTUple/EGTree/"
        ideal_eventnr_cut = "evt.eventnr%3==0"  #5million electrons
        real_eventnr_cut = "evt.eventnr%3==1" #5million electrons
        ep_eventnr_cut = "evt.eventnr%3==2" #5million electrons
    elif args.era=='Run3_2024_UPC_LowPtGsdEle':
        era_name = "Run3_2024_UPC_LowPtGsdEle"
        input_ideal_ic  = "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2024/NTUple/EGTree/"
        input_real_ic = "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2024/NTUple/EGTree/"
        ideal_eventnr_cut = "evt.eventnr%3==0"  #5million electrons
        real_eventnr_cut = "evt.eventnr%3==1" #5million electrons
        ep_eventnr_cut = "evt.eventnr%3==2" #5million electrons
    elif args.era=='Run3_2025_UPC':
        era_name = "Run3_2025_UPC"
        input_ideal_ic  = "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2025/NTUple/EGTree/"
        input_real_ic = "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2025/NTUple/EGTree/"
        ideal_eventnr_cut = "evt.eventnr%3==0"  #5million electrons
        real_eventnr_cut = "evt.eventnr%3==1" #5million electrons
        ep_eventnr_cut = "evt.eventnr%3==2" #5million electrons
    elif args.era=='Run3_2025_UPC_LowPtGsdEle':
        era_name = "Run3_2025_UPC_LowPtGsdEle"
        input_ideal_ic  = "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2025/NTUple/EGTree/"
        input_real_ic = "/eos/cms/store/group/phys_heavyions/anstahll/CERN/PbPb2025/NTUple/EGTree/"
        ideal_eventnr_cut = "evt.eventnr%3==0"  #5million electrons
        real_eventnr_cut = "evt.eventnr%3==1" #5million electrons
        ep_eventnr_cut = "evt.eventnr%3==2" #5million electrons
    else:
        raise ValueError("era {} is invalid, options are 2023, 2024, 2025 PbPb UPC".format(era))


    
    
    
    #step1 train the calo only regression using IDEAL intercalibration constants
    print("starting step1")
    regArgs = RegArgs()
    regArgs.input_training = str(input_ideal_ic)
    regArgs.input_testing = str(input_ideal_ic)  
    regArgs.set_ecal_default()
    regArgs.cuts_base = base_ele_cuts.format(extra_cuts = ideal_eventnr_cut)
    regArgs.cuts_name = "stdCuts"
    regArgs.cfg_dir = "configs"
    regArgs.out_dir = args.output_dir+"/resultsEleV1_MAOD_"+era_name
    regArgs.ntrees = 1500  
    regArgs.base_name = "regEleEcal{era_name}_IdealIC_IdealTraining".format(era_name=era_name)
    if run_step1: regArgs.run_eb_and_ee()
    
    #step2 now we run over the REAL intercalibration constant data and make a rew tree with this regression included
    print("starting step2")
    regArgs.do_eb = True
    forest_eb_file = regArgs.output_name()
    regArgs.do_eb = False
    forest_ee_file = regArgs.output_name()

    regArgs.base_name = "regEleEcal{era_name}_RealIC_IdealTraining".format(era_name=era_name)
    input_for_res_training = str(regArgs.applied_name()) #save the output name before we change it

    # Set scram arch
    arch = "el8_amd64_gcc12"

    if run_step2: subprocess.Popen(["bin/"+arch+"/RegressionApplierExe",input_real_ic,input_for_res_training,"--gbrForestFileEE",forest_ee_file,"--gbrForestFileEB",forest_eb_file,"--nrThreads","8","--treeName",regArgs.tree_name,"--writeFullTree","1","--regOutTag","Ideal"]).communicate()
    
    #step3 we now run over re-train with the REAL sample for the sigma, changing the target to have the correction applied 
    print("starting step3")
    regArgs.base_name = "regEleEcal{era_name}_RealIC_RealTraining".format(era_name=era_name)
    regArgs.input_training = input_for_res_training
    regArgs.input_testing = input_for_res_training
    regArgs.target = "mc.energy/((eleSC.rawEnergy+eleSC.rawESEnergy)*regIdealMean)"
    regArgs.fix_mean = True
    regArgs.write_full_tree = "1"
    regArgs.reg_out_tag = "Real"
    regArgs.cuts_base = base_ele_cuts.format(extra_cuts = real_eventnr_cut)
    if run_step3: regArgs.run_eb_and_ee()

    
    #step4 do the E/p low combination
    #remember we use the Ideal Mean but Real Sigma (real mean is 1 by construction)
    print("starting step4")
    input_for_comb = str(regArgs.applied_name())

    regArgs.base_name = "regEleEcalTrk{era_name}_RealIC".format(era_name=era_name)
    regArgs.var_eb =":".join(["(eleSC.rawEnergy+eleSC.rawESEnergy)*regIdealMean","regRealSigma/regIdealMean","ele.trkPModeErr/ele.trkPMode","(eleSC.rawEnergy+eleSC.rawESEnergy)*regIdealMean/ele.trkPMode","ele.ecalDrivenSeed","eleSSFull.e3x3/eleSC.rawEnergy","ele.fbrem","ele.trkEtaMode","ele.trkPhiMode"])
    regArgs.var_ee =":".join(["(eleSC.rawEnergy+eleSC.rawESEnergy)*regIdealMean","regRealSigma/regIdealMean","ele.trkPModeErr/ele.trkPMode","(eleSC.rawEnergy+eleSC.rawESEnergy)*regIdealMean/ele.trkPMode","ele.ecalDrivenSeed","eleSSFull.e3x3/eleSC.rawEnergy","ele.fbrem","ele.trkEtaMode","ele.trkPhiMode"])
    regArgs.target = "(mc.energy * (ele.trkPModeErr*ele.trkPModeErr + (eleSC.rawEnergy+eleSC.rawESEnergy)*(eleSC.rawEnergy+eleSC.rawESEnergy)*regRealSigma*regRealSigma) / ( (eleSC.rawEnergy+eleSC.rawESEnergy)*regIdealMean*ele.trkPModeErr*ele.trkPModeErr + ele.trkPMode*(eleSC.rawEnergy+eleSC.rawESEnergy)*(eleSC.rawEnergy+eleSC.rawESEnergy)*regRealSigma*regRealSigma ))"
    regArgs.input_training = input_for_comb
    regArgs.input_testing = input_for_comb
    regArgs.write_full_tree = "1"
    regArgs.fix_mean = False
    regArgs.reg_out_tag = "EcalTrk"
    regArgs.cuts_base = base_ele_cuts.format(extra_cuts = ep_eventnr_cut)
    if run_step4: 
        regArgs.run_eb_and_ee()
    
if __name__ =='__main__':
    main()


