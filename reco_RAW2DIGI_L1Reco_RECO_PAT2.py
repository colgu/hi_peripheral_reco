# Auto generated configuration file
# using: 
# Revision: 1.19 
# Source: /local/reps/CMSSW/CMSSW/Configuration/Applications/python/ConfigBuilder.py,v 
# with command line options: reco --conditions 132X_dataRun3_Prompt_v4 -s RAW2DIGI,L1Reco,RECO,PAT --datatier RECO,MINIAOD --eventcontent AOD,MINIAOD --data --process RECO --scenario pp --customise Configuration/DataProcessing/RecoTLR.customisePostEra_Run3 --no_exec --era Run3_2023 --repacked
import FWCore.ParameterSet.Config as cms

from Configuration.Eras.Era_Run3_2023_cff import Run3_2023

process = cms.Process('RECO',Run3_2023)

# import of standard configurations
process.load('Configuration.StandardSequences.Services_cff')
process.load('SimGeneral.HepPDTESSource.pythiapdt_cfi')
process.load('FWCore.MessageService.MessageLogger_cfi')
process.load('Configuration.EventContent.EventContent_cff')
process.load('Configuration.StandardSequences.GeometryRecoDB_cff')
process.load('Configuration.StandardSequences.MagneticField_cff')
process.load('Configuration.StandardSequences.RawToDigi_DataMapper_cff')
process.load('Configuration.StandardSequences.L1Reco_cff')
process.load('Configuration.StandardSequences.Reconstruction_Data_cff')
process.load('PhysicsTools.PatAlgos.slimming.metFilterPaths_cff')
process.load('Configuration.StandardSequences.PAT_cff')
process.load('Configuration.StandardSequences.EndOfProcess_cff')
process.load('Configuration.StandardSequences.FrontierConditions_GlobalTag_cff')
process.load('RecoHI.HiCentralityAlgos.HiCentrality_cfi')
process.load('RecoHI.HiCentralityAlgos.CentralityBin_cfi')
process.load('RecoHI.HiCentralityAlgos.CentralityFilter_cfi')
process.load('RecoLocalCalo.Configuration.hcalLocalReco_cff')  
process.load('RecoJets.Configuration.CaloTowersRec_cff')  
process.load('RecoTracker.Configuration.RecoTracker_cff')
process.load('RecoVertex.Configuration.RecoVertex_cff')
process.load('RecoVertex.BeamSpotProducer.BeamSpot_cfi')
from Configuration.DataProcessing.RecoTLR import customisePostEra_Run3
process = customisePostEra_Run3(process)


process.maxEvents = cms.untracked.PSet(
    input = cms.untracked.int32(-1),
    output = cms.optional.untracked.allowed(cms.int32,cms.PSet)
)
process.options = cms.untracked.PSet(
    FailPath = cms.untracked.vstring(),
    IgnoreCompletely = cms.untracked.vstring(),
    Rethrow = cms.untracked.vstring(),
    SkipEvent = cms.untracked.vstring(),
    accelerators = cms.untracked.vstring('*'),
    allowUnscheduled = cms.obsolete.untracked.bool,
    canDeleteEarly = cms.untracked.vstring(),
    deleteNonConsumedUnscheduledModules = cms.untracked.bool(True),
    dumpOptions = cms.untracked.bool(False),
    emptyRunLumiMode = cms.obsolete.untracked.string,
    eventSetup = cms.untracked.PSet(
        forceNumberOfConcurrentIOVs = cms.untracked.PSet(
            allowAnyLabel_=cms.required.untracked.uint32
        ),
        numberOfConcurrentIOVs = cms.untracked.uint32(0)
    ),
    fileMode = cms.untracked.string('FULLMERGE'),
    forceEventSetupCacheClearOnNewRun = cms.untracked.bool(False),
    holdsReferencesToDeleteEarly = cms.untracked.VPSet(),
    makeTriggerResults = cms.obsolete.untracked.bool,
    modulesToIgnoreForDeleteEarly = cms.untracked.vstring(),
    numberOfConcurrentLuminosityBlocks = cms.untracked.uint32(0),
    numberOfConcurrentRuns = cms.untracked.uint32(1),
    numberOfStreams = cms.untracked.uint32(8),
    numberOfThreads = cms.untracked.uint32(8),
    printDependencies = cms.untracked.bool(False),
    sizeOfStackForThreadsInKB = cms.optional.untracked.uint32,
    throwIfIllegalParameter = cms.untracked.bool(True),
    wantSummary = cms.untracked.bool(True)
)
process.MessageLogger.cerr.FwkReport.reportEvery = 1000

process.source = cms.Source("PoolSource",
    fileNames = cms.untracked.vstring(
        'root://cms-xrdr.sdfarm.kr:1094//xrd/store/hidata/HIRun2023A/HIPhysicsRawPrime0/RAW/v1/000/375/245/00000/0f141c80-6bb9-4c10-8650-ac5b2c131d7b.root',
        'root://cms-xrdr.sdfarm.kr:1094//xrd/store/hidata/HIRun2023A/HIPhysicsRawPrime0/RAW/v1/000/375/245/00000/1967f391-8df4-406a-84f3-87349fe5b44d.root',
        'root://cms-xrdr.sdfarm.kr:1094//xrd/store/hidata/HIRun2023A/HIPhysicsRawPrime0/RAW/v1/000/375/245/00000/1cf115dd-0b79-459e-ac57-16f2c00a945b.root',
        'root://cms-xrdr.sdfarm.kr:1094//xrd/store/hidata/HIRun2023A/HIPhysicsRawPrime0/RAW/v1/000/375/245/00000/2a5ba71e-e858-4374-974c-5bafa4131d86.root',
        'root://cms-xrdr.sdfarm.kr:1094//xrd/store/hidata/HIRun2023A/HIPhysicsRawPrime0/RAW/v1/000/375/245/00000/2cc8447b-8c77-4c97-9109-274c094c2f7a.root',
        'root://cms-xrdr.sdfarm.kr:1094//xrd/store/hidata/HIRun2023A/HIPhysicsRawPrime0/RAW/v1/000/375/245/00000/2ce7357b-969f-4d11-ab62-bdb2a40de438.root',
        'root://cms-xrdr.sdfarm.kr:1094//xrd/store/hidata/HIRun2023A/HIPhysicsRawPrime0/RAW/v1/000/375/245/00000/3490e93f-6abf-4b80-bc23-9457d9de1acb.root',
        'root://cms-xrdr.sdfarm.kr:1094//xrd/store/hidata/HIRun2023A/HIPhysicsRawPrime0/RAW/v1/000/375/245/00000/367472d1-9322-4ee6-811c-96ecd625a1c4.root',
        'root://cms-xrdr.sdfarm.kr:1094//xrd/store/hidata/HIRun2023A/HIPhysicsRawPrime0/RAW/v1/000/375/245/00000/43064400-5118-409c-a60e-dfb3d7add922.root',
        'root://cms-xrdr.sdfarm.kr:1094//xrd/store/hidata/HIRun2023A/HIPhysicsRawPrime0/RAW/v1/000/375/245/00000/438b0642-a36b-4af8-81ee-3e55a4640f66.root'
    ),
    secondaryFileNames = cms.untracked.vstring()
)

from Configuration.AlCa.GlobalTag import GlobalTag
process.GlobalTag = GlobalTag(process.GlobalTag, "132X_dataRun3_Prompt_v4", "")

from HLTrigger.HLTfilters.hltHighLevel_cfi import hltHighLevel

process.hltDoubleMuFilter = hltHighLevel.clone(
    TriggerResultsTag = cms.InputTag("TriggerResults","","HLT"),
    HLTPaths = cms.vstring(
        "HLT_HIL2DoubleMu*_v*",
        "HLT_HIL3DoubleMu*_v*"
    ),
    andOr = cms.bool(True),
    throw = cms.bool(False)
)

process.hiCentralityForFilter = process.hiCentrality.clone(
    produceHFhits      = cms.bool(True),
    produceEcalhits    = cms.bool(False),
    produceHFtowers    = cms.bool(False),
    producePixelTracks = cms.bool(False),
    producePixelhits   = cms.bool(False),
    produceTracks      = cms.bool(False),
    produceZDChits     = cms.bool(False),
    srcHFhits          = cms.InputTag("hfreco")
)

process.centralityBinForFilter = process.centralityBin.clone(
    Centrality = cms.InputTag("hiCentralityForFilter"),
    centralityVariable = cms.string("HFhits")
)

process.centralityFilter = process.centralityFilter.clone(
    selectedBins = cms.vint32(*range(28, 40)),   # 70-100%
    BinLabel = cms.InputTag("centralityBinForFilter", "HFhits")
)

process.hiCentralityFull = process.hiCentrality.clone(
    produceHFhits      = cms.bool(True),
    produceEcalhits    = cms.bool(True),
    produceHFtowers    = cms.bool(True),
    producePixelTracks = cms.bool(False),
    producePixelhits   = cms.bool(True),
    produceTracks      = cms.bool(True),
    produceZDChits     = cms.bool(True),
    srcHFhits          = cms.InputTag("hfreco"),

    srcTracks          = cms.InputTag("generalTracks"),
    srcVertex          = cms.InputTag("offlinePrimaryVertices"),
    srcPixelhits       = cms.InputTag("siPixelRecHits"),
    srcTowers          = cms.InputTag("towerMaker"),
    srcZDChits         = cms.InputTag("zdcreco"),
    srcEBhits          = cms.InputTag("ecalRecHit", "EcalRecHitsEB"),
    srcEEhits          = cms.InputTag("ecalRecHit", "EcalRecHitsEE")
)




process.caloRecoForCentrality = cms.Sequence(
    process.hbhereco +
    process.hfreco +
    process.horeco +
    process.caloTowersRec
)

def _safe_remove(seq, mod):
    try:
        seq.remove(mod)
    except Exception:
        pass

for _m in (
    process.hbhereco,
    process.hfreco,
    process.horeco,
    process.caloTowersRec,
):
    _safe_remove(process.reconstruction, _m)
print(process.siStripDigis.dumpPython())
process.rawDataMapperByLabel.rawCollectionList = cms.VInputTag(
    cms.InputTag("rawDataCollector", "", "@skipCurrentProcess"),
    cms.InputTag("rawDataRepacker", "", "HLT"),
    cms.InputTag("rawPrimeDataRepacker", "", "HLT"),
    cms.InputTag("rawDataReducedFormat", "", "HLT"),
)

from Configuration.Applications.ConfigBuilder import MassReplaceInputTag
MassReplaceInputTag(process, old="rawDataCollector", new="rawDataMapperByLabel")

if hasattr(process, "hcalDigis"):
    process.hcalDigis.InputLabel = cms.InputTag("rawDataMapperByLabel")

if hasattr(process, "ecalDigis") and hasattr(process.ecalDigis, "cpu"):
    process.ecalDigis.cpu.InputLabel = cms.InputTag("rawDataMapperByLabel")

if hasattr(process, "siPixelDigis") and hasattr(process.siPixelDigis, "cpu"):
    process.siPixelDigis.cpu.InputLabel = cms.InputTag("rawDataMapperByLabel")

if hasattr(process, "siStripDigis") and hasattr(process.siStripDigis, "ProductLabel"):
    process.siStripDigis.ProductLabel = cms.InputTag("rawDataMapperByLabel")

process.AODoutput = cms.OutputModule(
    "PoolOutputModule",
    fileName = cms.untracked.string("reco_peripheral_dimuon_AOD.root"),
    compressionAlgorithm = cms.untracked.string("LZMA"),
    compressionLevel = cms.untracked.int32(4),
    dataset = cms.untracked.PSet(
        dataTier = cms.untracked.string("RECO"),
        filterName = cms.untracked.string("")
    ),
    outputCommands = process.AODEventContent.outputCommands,
    SelectEvents = cms.untracked.PSet(
        SelectEvents = cms.vstring("reco_gated_step")
    )
)
process.AODoutput.outputCommands.extend([
    "keep *_hiCentralityFull_*_*",
])

process.raw2digi_step = cms.Path(process.RawToDigi)
process.L1Reco_step = cms.Path(process.L1Reco)
process.reco_gated_step = cms.Path(
    process.hltDoubleMuFilter *
    process.caloRecoForCentrality *
    process.hiCentralityForFilter *
    process.centralityBinForFilter *
    process.centralityFilter *
    process.reconstruction *
    process.hiCentralityFull 
)
process.endjob_step = cms.EndPath(process.endOfProcess)
process.AODoutput_step = cms.EndPath(process.AODoutput)

process.schedule = cms.Schedule(
    process.raw2digi_step,
    process.L1Reco_step,
    process.reco_gated_step,
    process.endjob_step,
    process.AODoutput_step
)