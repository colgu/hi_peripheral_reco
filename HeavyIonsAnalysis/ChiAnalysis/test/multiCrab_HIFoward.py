#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import os
from CRABAPI.RawCommand import crabCommand
from CRABClient.UserUtilities import config

# 공통 설정 불러오기
config = config()

config.General.workArea = 'crab_projects_HIForward'
config.General.transferOutputs = True
config.General.transferLogs = False

config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'runChiWithAOD_cfg.py'
config.JobType.maxMemoryMB = 2500
config.JobType.maxJobRuntimeMin = 800
config.JobType.inputFiles = [
    '/eos/cms/store/group/phys_heavyions/okukral/Chi_c/NtrackCorrectionFile/Hijing_8TeV_dataBS_NtrackCorrection.root'
]
config.JobType.outputFiles = ['Chi_c_PbPb516TeV.root']

config.Data.inputDBS = 'global'
config.Data.splitting = 'LumiBased'
config.Data.unitsPerJob = 60
config.Data.lumiMask = '/eos/user/c/cmsdqm/www/CAF/certification/Collisions23HI/Cert_Collisions2023HI_374288_375823_Muon.json'
config.Data.runRange = '374288-375823'
config.Data.publication = False

config.Site.storageSite = 'T2_CH_CERN'

# 여러 dataset 반복 제출
for i in range(20):
    dataset = f'/HIForward{i}/HIRun2023A-16Jan2024-v1/AOD'
    requestName = f'Chi_c_PbPb536TeV_AOD_UPC_HIForward{i}'
    outputDir = f'/store/group/phys_heavyions/jeongho/{requestName}'

    config.General.requestName = requestName
    config.Data.inputDataset = dataset
    config.Data.outLFNDirBase = outputDir

    print(f'\n=== Submitting {requestName} ===')
    try:
        crabCommand('submit', config=config)
    except Exception as e:
        print(f'❌ Error submitting {requestName}: {e}')