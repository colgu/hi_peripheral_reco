from CRABClient.UserUtilities import config
config = config()

config.General.requestName = 'ChicPbPb'
config.General.workArea = 'crab_projects'
config.General.transferOutputs = True
config.General.transferLogs = True
config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'runChiWithAOD_cfg.py'
config.JobType.numCores=4
config.JobType.maxMemoryMB=5000
config.JobType.psetName = 'runChiWithAOD_cfg.py'
config.JobType.maxJobRuntimeMin = 8000
# config.JobType.inputFiles = ['/eos/cms/store/group/phys_heavyions/okukral/Chi_c/NtrackCorrectionFile/Hijing_8TeV_dataBS_NtrackCorrection.root'] # Ntrack correction file
config.JobType.outputFiles = ['Chi_c_PbPb5.16TeV.root']

config.Data.inputDBS = 'phys03'
config.Data.userInputFiles = ['root://eoscms.cern.ch//eos/cms/store/group/phys_heavyions/jeongho/CMSSW_13_2_4/src/reco_RAW2DIGI_L1Reco_RECO_PAT.root']
config.Site.whitelist = ['T2_CH_CERN']
config.Data.splitting = 'FileBased'
config.Data.unitsPerJob = 1
config.Data.totalUnits = -1

config.Data.outLFNDirBase = '/store/group/phys_heavyions/jeongho/'
config.Data.publication = False

config.Site.storageSite = 'T2_CH_CERN'