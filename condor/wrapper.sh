#!/bin/bash

cmsswdir=$1
script=$2
era=$3
outdir=$4

echo "cmsswdir=${cmsswdir} outdir=${outdir}"
echo "era=${era}"
echo "script=${script}"

#configure cmssw
workdir=/tmp/anstahll/WORK_${RANDOM}
mkdir -p ${workdir}
source /cvmfs/cms.cern.ch/cmsset_default.sh
cd ${cmsswdir}
eval $(scram r -sh)

#export
export PATH=$PATH:./bin/$SCRAM_ARCH #add the binary location to path
export PYTHONPATH=$PYTHONPATH:python
export ROOT_INCLUDE_PATH=$ROOT_INCLUDE_PATH:$PWD/include

#run script
./scripts/HIN/${script} --era ${era} --output_dir ${workdir}

cp -rf ${workdir}/* ${outdir}/
rm -rf ${workdir}

cd -
