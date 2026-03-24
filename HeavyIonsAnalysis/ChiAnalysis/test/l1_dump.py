# l1_menu_dump.py
import FWCore.ParameterSet.Config as cms
from Configuration.Eras.Era_Run3_2023_cff import Run3_2023
process = cms.Process("L1MENU", Run3_2023)

process.maxEvents = cms.untracked.PSet(input=cms.untracked.int32(-1))
process.source = cms.Source("PoolSource",
    fileNames=cms.untracked.vstring(
        "file:/eos/cms/store/hidata/HIRun2023A/HIPhysicsRawPrime0/RAW/v1/000/375/820/00000/fc422bf0-3e97-4e12-b377-b496586f6cae.root"
    )
)


process.load("Configuration.StandardSequences.FrontierConditions_GlobalTag_cff")
from Configuration.AlCa.GlobalTag import GlobalTag
process.GlobalTag = GlobalTag(process.GlobalTag, "132X_dataRun3_Prompt_v4", "")


process.load("Configuration.StandardSequences.RawToDigi_DataMapper_cff")

process.gtStage2Digis.InputLabel     = cms.InputTag("rawDataMapperByLabel")
process.caloStage2Digis.InputLabel   = cms.InputTag("rawDataMapperByLabel")
process.gmtStage2Digis.InputLabel    = cms.InputTag("rawDataMapperByLabel")


process.l1tGlobalSummary = cms.EDAnalyzer("L1TGlobalSummary",
    AlgInputTag           = cms.InputTag("gtStage2Digis"),
    ExtInputTag           = cms.InputTag("gtStage2Digis"),
    DumpTrigResults       = cms.bool(False),   # 이벤트별 테이블이 필요하면 True
    DumpRecord            = cms.bool(False),
    DumpTrigSummary       = cms.bool(True),    # 요약(알고리즘 이름+PS 등) 출력
    ReadPrescalesFromFile = cms.bool(False),
    MinBx                 = cms.int32(-2),
    MaxBx                 = cms.int32(2)
)


process.MessageLogger = cms.Service("MessageLogger",
    destinations = cms.untracked.vstring("cout"),
    categories   = cms.untracked.vstring("L1TGlobalSummary"),
    cout = cms.untracked.PSet(
        threshold = cms.untracked.string("INFO"),
        L1TGlobalSummary = cms.untracked.PSet(limit=cms.untracked.int32(1000000)),
        default = cms.untracked.PSet(limit=cms.untracked.int32(0))
    )
)

process.p  = cms.Path(process.RawToDigi)
process.ep = cms.EndPath(process.l1tGlobalSummary)
