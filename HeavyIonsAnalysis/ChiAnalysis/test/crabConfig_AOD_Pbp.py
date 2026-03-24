from CRABClient.UserUtilities import config

config = config()

config.section_("General")
config.General.requestName = 'Chi_c_PbPb536TeV_AOD_UPC'
config.General.workArea = 'crab_projects'
config.General.transferOutputs = True
config.General.transferLogs = False

config.section_("JobType")
# config.JobType.allowUndistributedCMSSW = True #Allow SLC7
config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'runChiWithAOD_cfg.py'
config.JobType.maxMemoryMB = 2500
config.JobType.maxJobRuntimeMin = 800
config.JobType.inputFiles = ['/eos/cms/store/group/phys_heavyions/okukral/Chi_c/NtrackCorrectionFile/Hijing_8TeV_dataBS_NtrackCorrection.root'] # Ntrack correction file
config.JobType.outputFiles = ['Chi_c_PbPb516TeV.root']

config.section_("Data")
config.Data.inputDataset = '/HIForward*/HIRun2023A-16Jan2024-v1/AOD'
config.Data.inputDBS = 'global'
config.Data.splitting = 'LumiBased'
config.Data.unitsPerJob = 60
config.Data.lumiMask = '/eos/user/c/cmsdqm/www/CAF/certification/Collisions23HI/Cert_Collisions2023HI_374288_375823_Muon.json'
config.Data.runRange = '374288-375823'
#config.Data.runRange = '285718-285832'
config.Data.outLFNDirBase = '/store/group/phys_heavyions/jeongho/%s' % (config.General.requestName)
config.Data.publication = False

config.section_("Site")
config.Site.storageSite = 'T2_CH_CERN'