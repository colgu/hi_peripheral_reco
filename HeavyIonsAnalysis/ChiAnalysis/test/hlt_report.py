import FWCore.ParameterSet.Config as cms
process = cms.Process("REPORT")

process.maxEvents = cms.untracked.PSet(input=cms.untracked.int32(-1)) 
process.source = cms.Source("PoolSource",
    fileNames=cms.untracked.vstring(
        "file:/eos/cms/store/hidata/HIRun2023A/HIPhysicsRawPrime0/RAW/v1/000/375/820/00000/fc422bf0-3e97-4e12-b377-b496586f6cae.root"
        # "file:/eos/cms/store/group/phys_heavyions/jeongho/CMSSW_13_2_4/src/reco_RAW2DIGI_L1Reco_RECO_PAT3.root"
    )
)

process.load("FWCore.MessageService.MessageLogger_cfi")
process.MessageLogger = cms.Service("MessageLogger",
    destinations = cms.untracked.vstring("cout","cerr"),
    # 표를 많이 찍어야 하니 limit 크게
    cout = cms.untracked.PSet(
        threshold = cms.untracked.string("INFO"),
        default   = cms.untracked.PSet(limit = cms.untracked.int32(0)),
        HLTrigReport = cms.untracked.PSet(limit = cms.untracked.int32(1000000)),
    ),
    cerr = cms.untracked.PSet(
        threshold = cms.untracked.string("INFO"),
        default   = cms.untracked.PSet(limit = cms.untracked.int32(0)),
        HLTrigReport = cms.untracked.PSet(limit = cms.untracked.int32(1000000)),
    ),
    categories = cms.untracked.vstring("HLTrigReport","FwkReport")
)

process.hltReport = cms.EDAnalyzer("HLTrigReport",
    HLTriggerResults = cms.InputTag("TriggerResults","","RECO") 
)


process.p = cms.EndPath(process.l1tGlobalSummary)
# process.p = cms.Path(process.hltReport)