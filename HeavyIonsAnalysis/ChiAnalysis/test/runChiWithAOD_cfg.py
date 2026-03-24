# To be run on AOD, done by Ota Kukral
#
outFileName = 'Chi_c_PbPb_516TeV_Testv2.root'
#inFileNames = 'file:/afs/cern.ch/user/o/okukral/Work/ChicData/0249A3C5-A2B1-E611-8E3E-FA163ED701FA.root' # /store/hidata/PARun2016C/PADoubleMuon/AOD/PromptReco-v1/000/285/549/00000/0249A3C5-A2B1-E611-8E3E-FA163ED701FA.root
inFileNames = 'file:/eos/cms/store/group/phys_heavyions/jeongho/CMSSW_13_2_4/src/reco_test.root' # /store/hidata/PARun2016C/PADoubleMuon/AOD/PromptReco-v1/000/285/505/00000/02B86BE8-5EAF-E611-A122-02163E012762.root
# inFileNames = 'file:/eos/cms/store/group/phys_heavyions/jeongho/CMSSW_13_2_4/src/reco_RAW2DIGI_L1Reco_RECO_PAT_v3.root' # /store/hidata/PARun2016C/PADoubleMuon/AOD/PromptReco-v1/000/285/505/00000/02B86BE8-5EAF-E611-A122-02163E012762.root
#inFileNames = 'file:/afs/cern.ch/user/o/okukral/Work/ChicData/ChiCJpsiMuMu_Pythia8_8p16TeV_TuneCUETP8M1_RECO_3.root' #v6 MC
#inFileNames = 'file:/afs/cern.ch/user/o/okukral/Work/ChicData/ChiCJpsiMuMu_Pythia8_8p16TeV_TuneCUETP8M1_RECO_3.root' #v6 MC
import FWCore.ParameterSet.Config as cms
import FWCore.PythonUtilities.LumiList as LumiList
from Configuration.Eras.Era_Run3_2023_cff import Run3_2023
process = cms.Process("ChiAnalysis",Run3_2023)

process.load("FWCore.MessageLogger.MessageLogger_cfi")
process.load('Configuration.StandardSequences.GeometryRecoDB_cff')
process.load('Configuration.StandardSequences.MagneticField_38T_cff')
process.load('Configuration.StandardSequences.ReconstructionHeavyIons_cff')
# process.load('Configuration.StandardSequences.FrontierConditions_GlobalTag_condDBv2_cff')
process.load('Configuration.StandardSequences.FrontierConditions_GlobalTag_cff')
process.load('RecoLocalCalo.Configuration.RecoLocalCalo_cff') 
process.load('TrackingTools.Configuration.TrackingTools_cff')


# from Configuration.AlCa.GlobalTag_condDBv2 import GlobalTag
from Configuration.AlCa.GlobalTag import GlobalTag
process.GlobalTag = GlobalTag(process.GlobalTag, '132X_dataRun3_Prompt_v4', '')#132X_dataRun3_Prompt_v4


process.MessageLogger.cerr.FwkReport.reportEvery = 1000
process.maxEvents = cms.untracked.PSet(input = cms.untracked.int32(-1))

process.source = cms.Source("PoolSource",fileNames = cms.untracked.vstring(inFileNames))
process.TFileService = cms.Service("TFileService",fileName = cms.string(outFileName))
process.options   = cms.untracked.PSet(wantSummary = cms.untracked.bool(True), numberOfThreads = cms.untracked.uint32(1), numberOfStreams = cms.untracked.uint32(0))



## ==== Filters ====  from T&P
### pPb Event Selection
process.load('HeavyIonsAnalysis.Configuration.hfCoincFilter_cff')
process.primaryVertexFilterPA = cms.EDFilter("VertexSelector",
    src = cms.InputTag("offlinePrimaryVertices"),
    cut = cms.string("!isFake && abs(z) <= 25 && position.Rho <= 2 && tracksSize >= 2"),
    filter = cms.bool(True),
)
process.noScraping = cms.EDFilter("FilterOutScraping",
    applyfilter = cms.untracked.bool(True),
    debugOn = cms.untracked.bool(False), ## Or 'True' to get some per-event info
    numtrack = cms.untracked.uint32(10),
    thresh = cms.untracked.double(0.25)
)

### Trigger selection
process.load("HLTrigger.HLTfilters.triggerResultsFilter_cfi")
process.triggerResultsFilter.triggerConditions = cms.vstring(
    'HLT_HIL2DoubleMu*_v*',    
    'HLT_HIL3DoubleMu*_v*'     
)
process.triggerResultsFilter.hltResults = cms.InputTag("TriggerResults","","HLT")
process.triggerResultsFilter.l1tResults = cms.InputTag("gtStage2Digis") #O: needs to be this
process.triggerResultsFilter.throw = False
### Filter sequence
process.fastFilter = cms.Sequence(
  # process.hfCoincFilter + 
  process.primaryVertexFilterPA + 
#   process.noScraping 
  process.triggerResultsFilter
)


## ==== Trigger matching
process.load("MuonAnalysis.MuonAssociators.patMuonsWithTrigger_cff")
from MuonAnalysis.MuonAssociators.patMuonsWithTrigger_cff import *
## with some customization  O: values copied over from the HI onia trees (or T&P - same)
process.muonL1Info.useStation2 = cms.bool(True)
process.muonL1Info.cosmicPropagationHypothesis = cms.bool(False)
process.muonL1Info.fallbackToME1 = cms.bool(True)
process.muonL1Info.useMB2InOverlap = cms.bool(True)
process.muonL1Info.maxDeltaR = cms.double(0.3)
process.muonL1Info.maxDeltaEta = cms.double(0.2)
process.muonL1Info.propagatorAlong    = cms.ESInputTag('', 'SteppingHelixPropagatorAlong')
process.muonL1Info.propagatorOpposite = cms.ESInputTag('', 'SteppingHelixPropagatorOpposite')
process.muonL1Info.propagatorAny      = cms.ESInputTag('', 'SteppingHelixPropagatorAny')

process.muonMatchHLTL1.useStation2 = cms.bool(True)
process.muonMatchHLTL1.cosmicPropagationHypothesis = cms.bool(False)
process.muonMatchHLTL1.fallbackToME1 = cms.bool(True)
process.muonMatchHLTL1.useMB2InOverlap = cms.bool(True)
process.muonMatchHLTL1.maxDeltaR = cms.double(0.3)
process.muonMatchHLTL1.maxDeltaEta = cms.double(0.2)
process.muonMatchHLTL1.propagatorAlong    = cms.ESInputTag('', 'SteppingHelixPropagatorAlong')
process.muonMatchHLTL1.propagatorOpposite = cms.ESInputTag('', 'SteppingHelixPropagatorOpposite')
process.muonMatchHLTL1.propagatorAny      = cms.ESInputTag('', 'SteppingHelixPropagatorAny')
# HLT L2/L3 matching window
process.muonMatchHLTL2.maxDeltaR = cms.double(0.3)
process.muonMatchHLTL2.maxDPtRel = cms.double(10.0)
process.muonMatchHLTL3.maxDeltaR = cms.double(0.1)
process.muonMatchHLTL3.maxDPtRel = cms.double(10.0)
## For trigger muons
#switchOffAmbiguityResolution(process) # Switch off ambiguity resolution: allow multiple reco muons to match to the same trigger muon

## For L1 muons
addHLTL1Passthrough(process)
useL1Stage2Candidates(process)
process.muonL1Info.firstBX = cms.int32(0)
process.muonL1Info.lastBX  = cms.int32(0)
process.patTrigger.collections.remove("hltL1extraParticles")
process.patTrigger.collections.append("hltGmtStage2Digis:Muon")
process.muonMatchHLTL1.matchedCuts = cms.string('coll("hltGmtStage2Digis:Muon")')
process.muonMatchHLTL1.useStage2L1 = cms.bool(True)
process.muonMatchHLTL1.useMB2InOverlap = cms.bool(True)
process.muonMatchHLTL1.preselection = cms.string("")
# appendL1MatchingAlgo(process)



# cuts on muons
process.ChiSelectedMuons = cms.EDFilter('PATMuonSelector',
   src = cms.InputTag('patMuonsWithTrigger'),
   cut = cms.string(''
                #     'muonID(\"TMOneStationTight\")'
                #    ' && abs(innerTrack.dxy) < 0.3'
                #    ' && abs(innerTrack.dz)  < 20.'
                #    ' && innerTrack.hitPattern.trackerLayersWithMeasurement > 5'
                #    ' && innerTrack.hitPattern.pixelLayersWithMeasurement > 0'
                #    ' && innerTrack.quality(\"highPurity\")'
                #    ' && ((abs(eta) <= 0.9 && pt > 2.5) || (0.9 < abs(eta) <= 2.4 && pt > 1.0))'
   ),
   filter = cms.bool(False)
)

#DIMUONS 

# process.load("HeavyIonsAnalysis.HiOnia2MuMu.HiOnia2MuMuPAT_cfi")
process.load("HiSkim.HiOnia2MuMu.onia2MuMuPAT_cfi")
# process.HiOnia2MuMuPAT.muons=cms.InputTag('ChiSelectedMuons')
# process.HiOnia2MuMuPAT.primaryVertexTag=cms.InputTag('offlinePrimaryVertices')
# #process.HiOnia2MuMuPAT.higherPuritySelection = cms.string("isGlobalMuon") #O "isGlobalMuon"
# #process.HiOnia2MuMuPAT.lowerPuritySelection = cms.string("isTrackerMuon") #O "isGlobalMuon"
# process.HiOnia2MuMuPAT.higherPuritySelection = cms.string("isTrackerMuon") 
# process.HiOnia2MuMuPAT.lowerPuritySelection = cms.string("isTrackerMuon") 
# process.HiOnia2MuMuPAT.beamSpotTag=cms.InputTag('offlineBeamSpot')
# process.HiOnia2MuMuPAT.dimuonSelection=cms.string("2.0 < mass && abs(daughter('muon1').innerTrack.dz - daughter('muon2').innerTrack.dz) < 25 && pt>5.0")
# process.HiOnia2MuMuPAT.addMCTruth = cms.bool(False)
# process.HiOnia2MuMuPAT.addCommonVertex = cms.bool(True)
# process.HiOnia2MuMuPAT.addMuonlessPrimaryVertex = cms.bool(False)
# process.HiOnia2MuMuPAT.resolvePileUpAmbiguity = cms.bool(True)

process.onia2MuMuPAT.muons=cms.InputTag('ChiSelectedMuons')
process.onia2MuMuPAT.primaryVertexTag=cms.InputTag('offlinePrimaryVertices')
#process.HiOnia2MuMuPAT.higherPuritySelection = cms.string("isGlobalMuon") #O "isGlobalMuon"
#process.HiOnia2MuMuPAT.lowerPuritySelection = cms.string("isTrackerMuon") #O "isGlobalMuon"
process.onia2MuMuPAT.higherPuritySelection = cms.string("isTrackerMuon") 
process.onia2MuMuPAT.lowerPuritySelection = cms.string("isTrackerMuon") 
process.onia2MuMuPAT.beamSpotTag=cms.InputTag('offlineBeamSpot')
process.onia2MuMuPAT.dimuonSelection=cms.string("2.0 < mass && abs(daughter('muon1').innerTrack.dz - daughter('muon2').innerTrack.dz) < 25 && pt>5.0")
process.onia2MuMuPAT.addMCTruth = cms.bool(False)
process.onia2MuMuPAT.addCommonVertex = cms.bool(True)
process.onia2MuMuPAT.addMuonlessPrimaryVertex = cms.bool(False)
process.onia2MuMuPAT.resolvePileUpAmbiguity = cms.bool(True)

# PHOTONS

#mc matching done by hand in rootupler - because it doesn't work well with OniaPhotonConversionProducer

# The low energy photons are reconstructed here.
# import HeavyFlavorAnalysis.Onia2MuMu.OniaPhotonConversionProducer_cfi
# process.PhotonCandidates = HeavyFlavorAnalysis.Onia2MuMu.OniaPhotonConversionProducer_cfi.PhotonCandidates.clone(
#    conversions = 'allConversions',
#    convAlgo    = 'undefined',
#    convQuality = ['','generalTracksOnly'], #O: Changed ['highPurity','generalTracksOnly']
#    primaryVertexTag = 'offlinePrimaryVertices',
#    convSelection = 'conversionVertex.position.rho>1.5', #O: Changed 1.5
#    wantTkVtxCompatibility = False,
#    sigmaTkVtxComp = 5, #O: Changed 50
#    wantCompatibleInnerHits = True,
#    pfcandidates = 'particleFlow',
#    pi0OnlineSwitch = False,
#    TkMinNumOfDOF = 3, #O: Changed 30ß
#    wantHighpurity = False,
#    #test
#    vertexChi2ProbCut = 0.0000,
#    trackchi2Cut = 1000,
#    minDistanceOfApproachMinCut = -100.25,
#    minDistanceOfApproachMaxCut = 100.00,
#    #O: Original
#    vertexChi2ProbCut = 0.0005,
#    trackchi2Cut = 10,
#    minDistanceOfApproachMinCut = -0.25,
#    minDistanceOfApproachMaxCut = 1.00,
# )


# Chi parts
process.load('HeavyIonsAnalysis.ChiAnalysis.ChiAnalyzer_cfi')
process.ChiRootuple.muon_cand=cms.InputTag('ChiSelectedMuons')

# process.edmOut = cms.OutputModule(
#     "PoolOutputModule",
#     fileName = cms.untracked.string("ChiEDM_onlyThisProcess.root"),
#     outputCommands = cms.untracked.vstring(
#         'drop *',
#         'keep *_*_*_ChiAnalysis'
#     ),
#     SelectEvents = cms.untracked.PSet( SelectEvents = cms.vstring('analysisPath') )
# )

# process.outpath = cms.EndPath(process.edmOut)



process.analysisPath = cms.Path(
            # process.caloTowersRec *
            process.fastFilter *
            process.patMuonsWithTriggerSequence *
            process.ChiSelectedMuons * 
            # process.HiOnia2MuMuPAT *
            process.onia2MuMuPAT *
            # process.PhotonCandidates *
            process.ChiSequence
)
