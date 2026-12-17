// Aeostara
// Copyright (c) 2026 James Daley, Raven Forge Software.
// SPDX-License-Identifier: Apache-2.0
#include "CppUnitTest.h"
#include "AeostaraCore/BaseContracts.h"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace Aeostara;
using namespace Aeostara::BaseContracts;
namespace AeostaraCoreTests {
TEST_CLASS(BaseContractsTests) {
    static void check(ContractKind kind, const Json& input, bool expectedValid) {
        try {
            validate_contract(kind, input);
            Assert::IsTrue(expectedValid);
        } catch (const ContractError& e) {
            Assert::IsTrue(!expectedValid && e.kind() == kind);
        }
    }
    static void requiredFields(ContractKind kind, const Json& sample, std::initializer_list<std::string_view> keys) {
        for (const auto key : keys) {
            Json changed = sample;
            changed.erase(key);
            check(kind, changed, false);
        }
    }
    static void invalidField(ContractKind kind, Json changed, std::string_view key, Json bad) {
        changed[key] = std::move(bad);
        check(kind, changed, false);
    }
    static void invalidItem(ContractKind kind, Json changed, std::string_view key) {
        auto& list = changed.at(key);
        if (list.empty()) list.push_back(false);
        else list.at(0) = false;
        check(kind, changed, false);
    }
    static void tooManyItems(ContractKind kind, Json changed, std::string_view key) {
        changed.at(key).push_back(changed.at(key).at(0));
        check(kind, changed, false);
    }
// BEGIN generated tests
    // Test-only cases derived from flynn33/aeostara 22cf8e5d15f8738ac39abfed1b0337fd135dd12a.
    static Json example(ContractKind kind) {
        switch (kind) {
        case ContractKind::AdmissibilityResult: return Json::parse(R"AE({"resultID":"admissibilityresult-resultid","stateReference":"000000000","status":"WELL_FORMED_REALM","orbitReference":"APS-ORBIT-00","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]},"inputStatus":"WELL_FORMED"})AE");
        case ContractKind::ArtifactEmissionPlan: return Json::parse(R"AE({"emissionPlanID":"artifactemissionplan-emissionplanid","generationPlanID":"artifactemissionplan-generationplanid","artifacts":[{}],"traceability":[{}]})AE");
        case ContractKind::AshSemanticState: return Json::parse(R"AE({"ashSemanticStateID":"ashsemanticstate-ashsemanticstateid","ashState":{"stateID":"APS-REALM-000","coordinates":[0,0,0,0,0,0,0,0,0],"sourceReference":"specs/ash_baseline/ash_state_space_binding.md","canonicalHash":"2ec39b8e5281419b8e38ee0825032600b5f9708a1c3289347a7e3507991facae"},"admissibilityResult":{"resultID":"admissibilityresult-resultid","stateReference":"000000000","status":"WELL_FORMED_REALM","orbitReference":"APS-ORBIT-00","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]},"inputStatus":"WELL_FORMED"},"realmIdentity":{"realmID":"APS-REALM-000","stateReference":"000000000","encoding":"F2^9-binary-vector","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::AshState: return Json::parse(R"AE({"stateID":"APS-REALM-000","coordinates":[0,0,0,0,0,0,0,0,0],"sourceReference":"specs/ash_baseline/ash_state_space_binding.md","canonicalHash":"2ec39b8e5281419b8e38ee0825032600b5f9708a1c3289347a7e3507991facae"})AE");
        case ContractKind::AuditChain: return Json::parse(R"AE({"auditChainID":"audit-chain-state-validity","diagnosticChainReference":"diagnostic-chain-state-validity","events":[{"auditEventID":"audit-event-observe-001","eventSequence":1,"eventType":"OBSERVE","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]},"occurredAt":"2026-06-22T00:00:00Z","details":{"phase":"observe"}}]})AE");
        case ContractKind::AuditEvent: return Json::parse(R"AE({"auditEventID":"audit-event-observe-001","eventSequence":1,"eventType":"OBSERVE","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]},"occurredAt":"2026-06-22T00:00:00Z","details":{"phase":"observe"}})AE");
        case ContractKind::AxiomDiagnostic: return Json::parse(R"AE({"axiomID":"axiomdiagnostic-axiomid","diagnosticEnvelope":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","parentDiagnosticID":null,"diagnosticKind":"STATE_VALIDITY","severity":"INFO","message":"Deterministic state-validity diagnostic for Aeostara schema examples.","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}],"sourceReferences":["specs/ash_baseline/state_validity_diagnostic_binding.md"],"evidence":{"exampleSet":"schema_examples"}},"evaluationResult":"PASS","evidence":{}})AE");
        case ContractKind::BackupRecord: return Json::parse(R"AE({"backupRecordID":"backuprecord-backuprecordid","sourceDocument":{"documentID":"jsondocumentreference-documentid","role":"OBSERVED","canonicalHash":"88ec836bdd8a66d5402a4f3caf21b0e555a7061346896d38503c4650ff055c83","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md"},"sourceHash":"5ac75cd9b7ffbd93f549162c8313a6f871e362b6d93cea69f28ee20f14b873fa","storageReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::BackupResult: return Json::parse(R"AE({"backupResultID":"backupresult-backupresultid","status":"SUCCEEDED","backupRecord":{"backupRecordID":"backuprecord-backuprecordid","sourceDocument":{"documentID":"jsondocumentreference-documentid","role":"OBSERVED","canonicalHash":"88ec836bdd8a66d5402a4f3caf21b0e555a7061346896d38503c4650ff055c83","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md"},"sourceHash":"5ac75cd9b7ffbd93f549162c8313a6f871e362b6d93cea69f28ee20f14b873fa","storageReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::CanonicalCodewordSet: return Json::parse(R"AE({"codewordSetID":"ash-model-1.1.0-aps-2.0.0-dev.1","codewords":[[0,0,0,0,0,0,0,0,0],[0,0,0,0,1,1,1,0,1],[0,0,1,1,0,0,1,0,1],[0,0,1,1,1,1,0,0,0],[0,1,0,1,0,1,0,0,1],[0,1,0,1,1,0,1,0,0],[0,1,1,0,0,1,1,0,0],[0,1,1,0,1,0,0,0,1],[1,0,0,1,0,1,1,0,0],[1,0,0,1,1,0,0,0,1],[1,0,1,0,0,1,0,0,1],[1,0,1,0,1,0,1,0,0],[1,1,0,0,0,0,1,0,1],[1,1,0,0,1,1,0,0,0],[1,1,1,1,0,0,0,0,0],[1,1,1,1,1,1,1,0,1]],"sourceReference":"specs/ash_baseline/canonical_codeword_set_binding.md","canonicalHash":"75e5d01a2a6909c36295a08733c2a89feb6dfd76944a75e3ec70fdbd20c6de65"})AE");
        case ContractKind::CodewordTransformation: return Json::parse(R"AE({"transformationID":"transform-000-cw-09","inputState":{"stateID":"APS-REALM-000","coordinates":[0,0,0,0,0,0,0,0,0],"sourceReference":"specs/ash_baseline/ash_state_space_binding.md","canonicalHash":"2ec39b8e5281419b8e38ee0825032600b5f9708a1c3289347a7e3507991facae"},"codeword":[1,0,0,1,1,0,0,0,1],"outputState":{"stateID":"APS-REALM-305","coordinates":[1,0,0,1,1,0,0,0,1],"sourceReference":"specs/ash_baseline/ash_state_space_binding.md","canonicalHash":"3119a289165ab6fb958fd2cca39d64982b13e90db2666a7de117250d3a892a5d"},"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::ContainmentDecision: return Json::parse(R"AE({"containmentDecisionID":"containmentdecision-containmentdecisionid","boundary":{},"allowedOperations":[],"restrictedOperations":["containmentdecision-restrictedoperations"],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::DesiredState: return Json::parse(R"AE({"desiredStateID":"desiredstate-desiredstateid","desiredSystemIntent":{"desiredSystemIntentID":"desiredsystemintent-desiredsystemintentid","documentReference":{"documentID":"jsondocumentreference-documentid","role":"OBSERVED","canonicalHash":"88ec836bdd8a66d5402a4f3caf21b0e555a7061346896d38503c4650ff055c83","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md"},"partialIntent":true,"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},"evidenceOnly":true})AE");
        case ContractKind::DesiredSystemIntent: return Json::parse(R"AE({"desiredSystemIntentID":"desiredsystemintent-desiredsystemintentid","documentReference":{"documentID":"jsondocumentreference-documentid","role":"OBSERVED","canonicalHash":"88ec836bdd8a66d5402a4f3caf21b0e555a7061346896d38503c4650ff055c83","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md"},"partialIntent":true,"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::DiagnosticChain: return Json::parse(R"AE({"chainID":"diagnostic-chain-state-validity","rootDiagnosticID":"diagnostic-state-validity-root","diagnostics":[{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","parentDiagnosticID":null,"diagnosticKind":"STATE_VALIDITY","severity":"INFO","message":"Deterministic state-validity diagnostic for Aeostara schema examples.","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}],"sourceReferences":["specs/ash_baseline/state_validity_diagnostic_binding.md"],"evidence":{"exampleSet":"schema_examples"}}]})AE");
        case ContractKind::DiagnosticEnvelope: return Json::parse(R"AE({"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","parentDiagnosticID":null,"diagnosticKind":"STATE_VALIDITY","severity":"INFO","message":"Deterministic state-validity diagnostic for Aeostara schema examples.","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}],"sourceReferences":["specs/ash_baseline/state_validity_diagnostic_binding.md"],"evidence":{"exampleSet":"schema_examples"}})AE");
        case ContractKind::DiagnosticReference: return Json::parse(R"AE({"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]})AE");
        case ContractKind::DriftEvent: return Json::parse(R"AE({"driftEventID":"driftevent-drifteventid","surfaceDifferences":[{"differenceID":"surfacedifference-differenceid","path":{"pointer":"/system/state","tokens":["system","state"],"pointsToMissing":false,"pointsToNull":false},"differenceKind":"MISSING","observedDocument":{"documentID":"jsondocumentreference-documentid","role":"OBSERVED","canonicalHash":"88ec836bdd8a66d5402a4f3caf21b0e555a7061346896d38503c4650ff055c83","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md"},"desiredDocument":{"documentID":"jsondocumentreference-documentid","role":"OBSERVED","canonicalHash":"88ec836bdd8a66d5402a4f3caf21b0e555a7061346896d38503c4650ff055c83","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md"},"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}}],"evidenceOnly":true,"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::DryRunResult: return Json::parse(R"AE({"dryRunResultID":"dry-run-no-action","wouldMutate":false,"recoveryPlan":{"recoveryPlanID":"recovery-plan-no-action","planDisposition":"NO_ACTION","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"RECOVERY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]},"stateClass":"STABLE","recoveryCategory":"NO_ACTION","requiresPolicyGate":false,"requiresBackup":false,"recoverySteps":[],"planHash":"cd5cec80216001f656e70816173b2475c5f642e7c112b93066a74d0f132d3262","createdAt":"2026-06-22T00:00:00Z"},"verificationPlan":{"verificationPlanID":"verificationplan-verificationplanid","checks":[{}],"expectedSemanticState":{"stateID":"APS-REALM-000","coordinates":[0,0,0,0,0,0,0,0,0],"sourceReference":"specs/ash_baseline/ash_state_space_binding.md","canonicalHash":"2ec39b8e5281419b8e38ee0825032600b5f9708a1c3289347a7e3507991facae"},"generatedBeforeMutation":true,"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},"diagnosticChain":{"chainID":"diagnostic-chain-state-validity","rootDiagnosticID":"diagnostic-state-validity-root","diagnostics":[{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","parentDiagnosticID":null,"diagnosticKind":"STATE_VALIDITY","severity":"INFO","message":"Deterministic state-validity diagnostic for Aeostara schema examples.","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}],"sourceReferences":["specs/ash_baseline/state_validity_diagnostic_binding.md"],"evidence":{"exampleSet":"schema_examples"}}]}})AE");
        case ContractKind::EncodedState: return Json::parse(R"AE({"encodedStateID":"encodedstate-encodedstateid","encoding":"F2^9-binary-vector","ashState":{"stateID":"APS-REALM-000","coordinates":[0,0,0,0,0,0,0,0,0],"sourceReference":"specs/ash_baseline/ash_state_space_binding.md","canonicalHash":"2ec39b8e5281419b8e38ee0825032600b5f9708a1c3289347a7e3507991facae"},"evidenceOnly":true})AE");
        case ContractKind::EscalationDecision: return Json::parse(R"AE({"decisionID":"escalationdecision-decisionid","fromCategory":"NO_ACTION","toCategory":"NO_ACTION","reason":"escalationdecision-reason","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::ExecutionContext: return Json::parse(R"AE({"executionContextID":"executioncontext-executioncontextid","recoveryPlanID":"executioncontext-recoveryplanid","policyDecision":{"policyDecisionID":"policydecision-policydecisionid","decision":"ALLOW","policyBundleID":"policydecision-policybundleid","reasons":["policydecision-reasons"],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},"backupResult":{"backupResultID":"backupresult-backupresultid","status":"SUCCEEDED","backupRecord":{"backupRecordID":"backuprecord-backuprecordid","sourceDocument":{"documentID":"jsondocumentreference-documentid","role":"OBSERVED","canonicalHash":"88ec836bdd8a66d5402a4f3caf21b0e555a7061346896d38503c4650ff055c83","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md"},"sourceHash":"5ac75cd9b7ffbd93f549162c8313a6f871e362b6d93cea69f28ee20f14b873fa","storageReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},"verificationPlan":{"verificationPlanID":"verificationplan-verificationplanid","checks":[{}],"expectedSemanticState":{"stateID":"APS-REALM-000","coordinates":[0,0,0,0,0,0,0,0,0],"sourceReference":"specs/ash_baseline/ash_state_space_binding.md","canonicalHash":"2ec39b8e5281419b8e38ee0825032600b5f9708a1c3289347a7e3507991facae"},"generatedBeforeMutation":true,"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::ExecutionStepResult: return Json::parse(R"AE({"executionStepResultID":"executionstepresult-executionstepresultid","stepID":"executionstepresult-stepid","status":"SUCCEEDED","observedHashAfterStep":"0c40793d3f6a8b03e0f3979b3dce47f25ce4ad1eba16fa7161a3504c1e8807de","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::FallbackDecision: return Json::parse(R"AE({"fallbackDecisionID":"fallbackdecision-fallbackdecisionid","registryReference":"FALLBACK-STATE-001","selectedCandidateID":"APS-REALM-000","status":"RECOVERED_VIA_FALLBACK_REPLACEMENT","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"FALLBACK","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]},"reassessment":"STABLE"})AE");
        case ContractKind::GenerationPlan: return Json::parse(R"AE({"planID":"generationplan-planid","planElements":[{}],"semanticInputs":{},"diagnosticReferences":[{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}],"planHash":"c8ad42ad10d0b59e354b1a7bf66322a902a770a2b2ce9429f47f9e6e6d21f26a"})AE");
        case ContractKind::HealResult: return Json::parse(R"AE({"healResultID":"heal-result-no-action","status":"NO_ACTION","recoveryPlan":{"recoveryPlanID":"recovery-plan-no-action","planDisposition":"NO_ACTION","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"RECOVERY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]},"stateClass":"STABLE","recoveryCategory":"NO_ACTION","requiresPolicyGate":false,"requiresBackup":false,"recoverySteps":[],"planHash":"cd5cec80216001f656e70816173b2475c5f642e7c112b93066a74d0f132d3262","createdAt":"2026-06-22T00:00:00Z"},"auditChain":{"auditChainID":"audit-chain-state-validity","diagnosticChainReference":"diagnostic-chain-state-validity","events":[{"auditEventID":"audit-event-observe-001","eventSequence":1,"eventType":"OBSERVE","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]},"occurredAt":"2026-06-22T00:00:00Z","details":{"phase":"observe"}}]},"diagnosticChain":{"chainID":"diagnostic-chain-state-validity","rootDiagnosticID":"diagnostic-state-validity-root","diagnostics":[{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","parentDiagnosticID":null,"diagnosticKind":"STATE_VALIDITY","severity":"INFO","message":"Deterministic state-validity diagnostic for Aeostara schema examples.","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}],"sourceReferences":["specs/ash_baseline/state_validity_diagnostic_binding.md"],"evidence":{"exampleSet":"schema_examples"}}]}})AE");
        case ContractKind::Invariant: return Json::parse(R"AE({"invariantID":"invariant-invariantid","conformanceCategory":"invariant-conformancecategory","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","diagnosticRule":{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}})AE");
        case ContractKind::JsonCanonicalizationRule: return Json::parse(R"AE({"ruleID":"ASH-STATE-VALIDITY-001","objectKeyOrdering":"LEXICOGRAPHIC_UTF8","arrayOrdering":"PRESERVE_INPUT_ORDER","numberEncoding":"JSON_NUMBER_CANONICAL","hashAlgorithm":"SHA-256"})AE");
        case ContractKind::JsonDocumentReference: return Json::parse(R"AE({"documentID":"jsondocumentreference-documentid","role":"OBSERVED","canonicalHash":"88ec836bdd8a66d5402a4f3caf21b0e555a7061346896d38503c4650ff055c83","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md"})AE");
        case ContractKind::JsonMutationOperation: return Json::parse(R"AE({"operationID":"jsonmutationoperation-operationid","op":"test","path":{"pointer":"/system/state","tokens":["system","state"],"pointsToMissing":false,"pointsToNull":false},"preconditionHash":"9be9cf3f1f55d044e1250e92e3f483b70ad941530cfe07024d54526f5f663d5c","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::JsonPointer: return Json::parse(R"AE({"pointer":"/system/state","tokens":["system","state"],"pointsToMissing":false,"pointsToNull":false})AE");
        case ContractKind::MappingAmbiguity: return Json::parse(R"AE({"ambiguityID":"mappingambiguity-ambiguityid","dimensionID":"b0","candidateValues":[0,0],"evidence":[{}],"blockingRule":{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"},"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::MappingResult: return Json::parse(R"AE({"mappingResultID":"mapping-result-b0-b8-stable","status":"MAPPED","projectedState":{"stateID":"APS-REALM-000","coordinates":[0,0,0,0,0,0,0,0,0],"sourceReference":"specs/ash_baseline/ash_state_space_binding.md","canonicalHash":"2ec39b8e5281419b8e38ee0825032600b5f9708a1c3289347a7e3507991facae"},"dimensionBindings":[{"dimensionID":"b0","sourcePointers":[{"pointer":"/semantic/b0","tokens":["semantic","b0"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b0-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b0","value":0}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b1","sourcePointers":[{"pointer":"/semantic/b1","tokens":["semantic","b1"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b1-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b1","value":1}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b2","sourcePointers":[{"pointer":"/semantic/b2","tokens":["semantic","b2"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b2-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b2","value":0}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b3","sourcePointers":[{"pointer":"/semantic/b3","tokens":["semantic","b3"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b3-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b3","value":1}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b4","sourcePointers":[{"pointer":"/semantic/b4","tokens":["semantic","b4"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b4-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b4","value":0}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b5","sourcePointers":[{"pointer":"/semantic/b5","tokens":["semantic","b5"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b5-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b5","value":1}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b6","sourcePointers":[{"pointer":"/semantic/b6","tokens":["semantic","b6"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b6-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b6","value":0}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b7","sourcePointers":[{"pointer":"/semantic/b7","tokens":["semantic","b7"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b7-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b7","value":1}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b8","sourcePointers":[{"pointer":"/semantic/b8","tokens":["semantic","b8"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b8-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b8","value":0}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}}],"ambiguities":[],"diagnosticReferences":[{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}]})AE");
        case ContractKind::ModuleManifest: return Json::parse(R"AE({"moduleManifestID":"modulemanifest-modulemanifestid","aeostaraVersion":"1.0.0","modules":[{}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::ObservedState: return Json::parse(R"AE({"observedStateID":"observedstate-observedstateid","observedSystemState":{"observedSystemStateID":"observedsystemstate-observedsystemstateid","documentReference":{"documentID":"jsondocumentreference-documentid","role":"OBSERVED","canonicalHash":"88ec836bdd8a66d5402a4f3caf21b0e555a7061346896d38503c4650ff055c83","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md"},"surfaceDifferences":[],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},"evidenceOnly":true})AE");
        case ContractKind::ObservedSystemState: return Json::parse(R"AE({"observedSystemStateID":"observedsystemstate-observedsystemstateid","documentReference":{"documentID":"jsondocumentreference-documentid","role":"OBSERVED","canonicalHash":"88ec836bdd8a66d5402a4f3caf21b0e555a7061346896d38503c4650ff055c83","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md"},"surfaceDifferences":[],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::PolicyBundle: return Json::parse(R"AE({"policyBundleID":"policybundle-policybundleid","sourceReferences":["specs/ash_baseline/state_validity_diagnostic_binding.md"],"rules":[{}],"bundleHash":"7f4af41d032921c054172b06036276c7d01a306c7fb1f692e7050dd2631db491"})AE");
        case ContractKind::PolicyDecision: return Json::parse(R"AE({"policyDecisionID":"policydecision-policydecisionid","decision":"ALLOW","policyBundleID":"policydecision-policybundleid","reasons":["policydecision-reasons"],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::RealmIdentity: return Json::parse(R"AE({"realmID":"APS-REALM-305","stateReference":"100110001","encoding":"F2^9-binary-vector","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::RecoveryCategory: return Json::parse(R"AE("NO_ACTION")AE");
        case ContractKind::RecoveryOutcome: return Json::parse(R"AE({"outcomeID":"recoveryoutcome-outcomeid","status":"SUCCEEDED","recoveryCategory":"NO_ACTION","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::RecoveryPlan: return Json::parse(R"AE({"recoveryPlanID":"recovery-plan-no-action","planDisposition":"NO_ACTION","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"RECOVERY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]},"stateClass":"STABLE","recoveryCategory":"NO_ACTION","requiresPolicyGate":false,"requiresBackup":false,"recoverySteps":[],"planHash":"cd5cec80216001f656e70816173b2475c5f642e7c112b93066a74d0f132d3262","createdAt":"2026-06-22T00:00:00Z"})AE");
        case ContractKind::RecoveryStep: return Json::parse(R"AE({"stepID":"recoverystep-stepid","stepType":"VERIFY","description":"Verify the selected state against the permitted stable set.","jsonMutationOperations":[],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::RepairAction: return Json::parse(R"AE({"repairActionID":"repairaction-repairactionid","recoveryStep":{"stepID":"recoverystep-stepid","stepType":"VERIFY","description":"Verify the selected state against the permitted stable set.","jsonMutationOperations":[],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},"actuatorParameters":{}})AE");
        case ContractKind::RepairPlan: return Json::parse(R"AE({"repairPlanID":"repairplan-repairplanid","recoveryPlan":{"recoveryPlanID":"recovery-plan-no-action","planDisposition":"NO_ACTION","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"RECOVERY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]},"stateClass":"STABLE","recoveryCategory":"NO_ACTION","requiresPolicyGate":false,"requiresBackup":false,"recoverySteps":[],"planHash":"cd5cec80216001f656e70816173b2475c5f642e7c112b93066a74d0f132d3262","createdAt":"2026-06-22T00:00:00Z"},"repairActions":[]})AE");
        case ContractKind::RollbackPlan: return Json::parse(R"AE({"rollbackPlanID":"rollbackplan-rollbackplanid","backupRecordID":"rollbackplan-backuprecordid","triggerVerificationResultID":"rollbackplan-triggerverificationresultid","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::RollbackResult: return Json::parse(R"AE({"rollbackResultID":"rollbackresult-rollbackresultid","status":"SUCCEEDED","backupRecordID":"rollbackresult-backuprecordid","restoredHash":"deef581e9178d142e4d7ad2bdac31cd04c2ff3c6f0e2538d2319edc95882c9c4","diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::RuleReference: return Json::parse(R"AE({"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"})AE");
        case ContractKind::SafeHaltDecision: return Json::parse(R"AE({"safeHaltDecisionID":"safehaltdecision-safehaltdecisionid","terminal":true,"blockedTransitions":["safehaltdecision-blockedtransitions"],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::SemanticDimensionBinding: return Json::parse(R"AE({"dimensionID":"b0","sourcePointers":[{"pointer":"/semantic/b0","tokens":["semantic","b0"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b0-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b0","value":0}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::SemanticProjectionSpec: return Json::parse(R"AE({"projectionSpecID":"semantic-projection-spec-b0-b8","dimensions":[{"dimensionID":"b0","sourcePointers":[{"pointer":"/semantic/b0","tokens":["semantic","b0"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b0-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b0","value":0}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b1","sourcePointers":[{"pointer":"/semantic/b1","tokens":["semantic","b1"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b1-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b1","value":1}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b2","sourcePointers":[{"pointer":"/semantic/b2","tokens":["semantic","b2"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b2-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b2","value":0}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b3","sourcePointers":[{"pointer":"/semantic/b3","tokens":["semantic","b3"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b3-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b3","value":1}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b4","sourcePointers":[{"pointer":"/semantic/b4","tokens":["semantic","b4"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b4-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b4","value":0}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b5","sourcePointers":[{"pointer":"/semantic/b5","tokens":["semantic","b5"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b5-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b5","value":1}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b6","sourcePointers":[{"pointer":"/semantic/b6","tokens":["semantic","b6"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b6-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b6","value":0}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b7","sourcePointers":[{"pointer":"/semantic/b7","tokens":["semantic","b7"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b7-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b7","value":1}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}},{"dimensionID":"b8","sourcePointers":[{"pointer":"/semantic/b8","tokens":["semantic","b8"],"pointsToMissing":false,"pointsToNull":false}],"mappingRule":"map-b8-from-semantic-evidence","evidence":[{"source":"fixtures/conformance/semantic_projection_vectors.json#b8","value":0}],"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"MAPPING","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}}],"version":"1.0.0","sourceReferences":["specs/algorithms/semantic_projection.pseudo.md"]})AE");
        case ContractKind::StateValidityDiagnostic: return Json::parse(R"AE({"stateValidityDiagnosticID":"statevaliditydiagnostic-statevaliditydiagnosticid","diagnosticEnvelope":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","parentDiagnosticID":null,"diagnosticKind":"STATE_VALIDITY","severity":"INFO","message":"Deterministic state-validity diagnostic for Aeostara schema examples.","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}],"sourceReferences":["specs/ash_baseline/state_validity_diagnostic_binding.md"],"evidence":{"exampleSet":"schema_examples"}},"admissibilityStatus":"WELL_FORMED_REALM","rawCandidateReference":"fixture-state-zero","inputStatus":"WELL_FORMED","stateReference":"000000000","orbitReference":"APS-ORBIT-00"})AE");
        case ContractKind::SurfaceDifference: return Json::parse(R"AE({"differenceID":"surfacedifference-differenceid","path":{"pointer":"/system/state","tokens":["system","state"],"pointsToMissing":false,"pointsToNull":false},"differenceKind":"MISSING","observedDocument":{"documentID":"jsondocumentreference-documentid","role":"OBSERVED","canonicalHash":"88ec836bdd8a66d5402a4f3caf21b0e555a7061346896d38503c4650ff055c83","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md"},"desiredDocument":{"documentID":"jsondocumentreference-documentid","role":"OBSERVED","canonicalHash":"88ec836bdd8a66d5402a4f3caf21b0e555a7061346896d38503c4650ff055c83","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md"},"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::SystemStateClass: return Json::parse(R"AE("STABLE")AE");
        case ContractKind::TopologyPlan: return Json::parse(R"AE({"topologyID":"aps-structural-2.0/APS-REALM-305/1","rootState":{"stateID":"APS-REALM-305","coordinates":[1,0,0,1,1,0,0,0,1],"sourceReference":"specs/ash_baseline/ash_state_space_binding.md","canonicalHash":"3119a289165ab6fb958fd2cca39d64982b13e90db2666a7de117250d3a892a5d"},"nodes":[{"path":"R","node_id":"APS-NODE-R","parent_path":null,"depth":0,"generation_ordinal":0,"global_ordinal":0,"is_leaf":false},{"path":"R/C","node_id":"APS-NODE-R.C","parent_path":"R","depth":1,"generation_ordinal":0,"global_ordinal":1,"is_leaf":true},{"path":"R/P","node_id":"APS-NODE-R.P","parent_path":"R","depth":1,"generation_ordinal":1,"global_ordinal":2,"is_leaf":true},{"path":"R/N","node_id":"APS-NODE-R.N","parent_path":"R","depth":1,"generation_ordinal":2,"global_ordinal":3,"is_leaf":true}],"edges":[{"from":"R","to":"R/C"},{"from":"R","to":"R/P"},{"from":"R","to":"R/N"}],"lineage":{"depth":1,"profile":"aps-structural-2.0","leafCount":3,"totalNodes":4,"leaves":["R/C","R/P","R/N"]},"diagnosticReferences":[{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}]})AE");
        case ContractKind::TransitionDefinition: return Json::parse(R"AE({"transitionID":"APS-TRANSITION-CW-09","codewordReference":"APS-CW-09","preconditions":["Input is a full nine-bit state. The mask is a canonical member."],"diagnosticRules":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]})AE");
        case ContractKind::TransitionResult: return Json::parse(R"AE({"resultID":"result-000-cw-09","transitionID":"APS-TRANSITION-CW-09","inputState":{"stateID":"APS-REALM-000","coordinates":[0,0,0,0,0,0,0,0,0],"sourceReference":"specs/ash_baseline/ash_state_space_binding.md","canonicalHash":"2ec39b8e5281419b8e38ee0825032600b5f9708a1c3289347a7e3507991facae"},"outputState":{"stateID":"APS-REALM-305","coordinates":[1,0,0,1,1,0,0,0,1],"sourceReference":"specs/ash_baseline/ash_state_space_binding.md","canonicalHash":"3119a289165ab6fb958fd2cca39d64982b13e90db2666a7de117250d3a892a5d"},"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::VerificationPlan: return Json::parse(R"AE({"verificationPlanID":"verificationplan-verificationplanid","checks":[{}],"expectedSemanticState":{"stateID":"APS-REALM-000","coordinates":[0,0,0,0,0,0,0,0,0],"sourceReference":"specs/ash_baseline/ash_state_space_binding.md","canonicalHash":"2ec39b8e5281419b8e38ee0825032600b5f9708a1c3289347a7e3507991facae"},"generatedBeforeMutation":true,"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::VerificationResult: return Json::parse(R"AE({"verificationResultID":"verificationresult-verificationresultid","verificationPlanID":"verificationresult-verificationplanid","status":"PASSED","expectedSemanticState":{"stateID":"APS-REALM-000","coordinates":[0,0,0,0,0,0,0,0,0],"sourceReference":"specs/ash_baseline/ash_state_space_binding.md","canonicalHash":"2ec39b8e5281419b8e38ee0825032600b5f9708a1c3289347a7e3507991facae"},"actualSemanticState":{"stateID":"APS-REALM-000","coordinates":[0,0,0,0,0,0,0,0,0],"sourceReference":"specs/ash_baseline/ash_state_space_binding.md","canonicalHash":"2ec39b8e5281419b8e38ee0825032600b5f9708a1c3289347a7e3507991facae"},"diagnosticReference":{"diagnosticID":"diagnostic-state-validity-root","chainRootReference":"diagnostic-state-validity-root","diagnosticKind":"STATE_VALIDITY","ruleReferences":[{"ruleID":"ASH-STATE-VALIDITY-001","sourceReference":"specs/ash_baseline/state_validity_diagnostic_binding.md","ruleFamily":"state-validity"}]}})AE");
        case ContractKind::OperationalContext: return Json::parse(R"AE({"context_version":"1","registry_versions":{"aps":"2.0"},"propagation_risk_policy":"block","containment_policy":"restrict","halt_policy":"terminal","context_id":"aeostara-fixture","allowed_stable_states":["000000000"],"preferred_state":null,"fallback_policy_instance":{"policy_id":"FALLBACK-STATE-999","candidates":[]}})AE");
        case ContractKind::StateAssessment: return Json::parse(R"AE({"input_status":"WELL_FORMED","status":"WELL_FORMED_REALM","state":{"bits":[1,0,0,1,1,0,0,0,1],"state_signature":"100110001","realm_index":305,"realm_id":"APS-REALM-305","orbit_id":"APS-ORBIT-00"},"assessment_blocked":false,"state_class":"CORRECTABLE","category":"APPLY_CORRECTION","operational_context_id":"aeostara-fixture","context_digest":"1d36c10701764f865c15ddcbea7cd243dec2eae5f994cd32a15f657b1df9c555","runtime_mode":"NORMAL","candidate_targets":["000000000"],"selected_target":"000000000","codeword_id":"APS-CW-09","delta":"100110001"})AE");
        default: throw std::invalid_argument("Unknown example");
        }
    }
public:
    TEST_METHOD(AdmissibilityResult_StructuralBoundary) {
        constexpr auto kind = ContractKind::AdmissibilityResult;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "AdmissibilityResult");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"resultID", "stateReference", "status", "orbitReference", "diagnosticReference", "inputStatus"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "resultID", false);
        invalidField(kind, sample, "stateReference", false);
        invalidField(kind, sample, "status", false);
        invalidField(kind, sample, "status", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "orbitReference", false);
        invalidField(kind, sample, "diagnosticReference", false);
        invalidField(kind, sample, "inputStatus", false);
        invalidField(kind, sample, "inputStatus", "UNRECOGNIZED_ENUM");
    }
    TEST_METHOD(ArtifactEmissionPlan_StructuralBoundary) {
        constexpr auto kind = ContractKind::ArtifactEmissionPlan;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "ArtifactEmissionPlan");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"emissionPlanID", "generationPlanID", "artifacts", "traceability"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "emissionPlanID", false);
        invalidField(kind, sample, "generationPlanID", false);
        invalidField(kind, sample, "artifacts", false);
        invalidField(kind, sample, "artifacts", Json::array());
        invalidItem(kind, sample, "artifacts");
        invalidField(kind, sample, "traceability", false);
        invalidField(kind, sample, "traceability", Json::array());
        invalidItem(kind, sample, "traceability");
    }
    TEST_METHOD(AshSemanticState_StructuralBoundary) {
        constexpr auto kind = ContractKind::AshSemanticState;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "AshSemanticState");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"ashSemanticStateID", "ashState", "admissibilityResult", "realmIdentity", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "ashSemanticStateID", false);
        invalidField(kind, sample, "ashState", false);
        invalidField(kind, sample, "admissibilityResult", false);
        invalidField(kind, sample, "realmIdentity", false);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(AshState_StructuralBoundary) {
        constexpr auto kind = ContractKind::AshState;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "AshState");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"stateID", "coordinates", "sourceReference", "canonicalHash"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "stateID", false);
        invalidField(kind, sample, "stateID", "invalid pattern");
        invalidField(kind, sample, "coordinates", false);
        invalidField(kind, sample, "coordinates", Json::array());
        tooManyItems(kind, sample, "coordinates");
        invalidItem(kind, sample, "coordinates");
        invalidField(kind, sample, "sourceReference", false);
        invalidField(kind, sample, "canonicalHash", false);
        invalidField(kind, sample, "canonicalHash", "invalid pattern");
    }
    TEST_METHOD(AuditChain_StructuralBoundary) {
        constexpr auto kind = ContractKind::AuditChain;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "AuditChain");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"auditChainID", "diagnosticChainReference", "events"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "auditChainID", false);
        invalidField(kind, sample, "diagnosticChainReference", false);
        invalidField(kind, sample, "events", false);
        invalidField(kind, sample, "events", Json::array());
        invalidItem(kind, sample, "events");
    }
    TEST_METHOD(AuditEvent_StructuralBoundary) {
        constexpr auto kind = ContractKind::AuditEvent;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "AuditEvent");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"auditEventID", "eventSequence", "eventType", "diagnosticReference", "occurredAt", "details"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "auditEventID", false);
        invalidField(kind, sample, "eventSequence", false);
        invalidField(kind, sample, "eventType", false);
        invalidField(kind, sample, "eventType", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "diagnosticReference", false);
        invalidField(kind, sample, "occurredAt", false);
        invalidField(kind, sample, "details", false);
    }
    TEST_METHOD(AxiomDiagnostic_StructuralBoundary) {
        constexpr auto kind = ContractKind::AxiomDiagnostic;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "AxiomDiagnostic");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"axiomID", "diagnosticEnvelope", "evaluationResult", "evidence"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "axiomID", false);
        invalidField(kind, sample, "diagnosticEnvelope", false);
        invalidField(kind, sample, "evaluationResult", false);
        invalidField(kind, sample, "evaluationResult", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "evidence", false);
    }
    TEST_METHOD(BackupRecord_StructuralBoundary) {
        constexpr auto kind = ContractKind::BackupRecord;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "BackupRecord");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"backupRecordID", "sourceDocument", "sourceHash", "storageReference", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "backupRecordID", false);
        invalidField(kind, sample, "sourceDocument", false);
        invalidField(kind, sample, "sourceHash", false);
        invalidField(kind, sample, "storageReference", false);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(BackupResult_StructuralBoundary) {
        constexpr auto kind = ContractKind::BackupResult;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "BackupResult");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"backupResultID", "status", "backupRecord", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "backupResultID", false);
        invalidField(kind, sample, "status", false);
        invalidField(kind, sample, "status", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "backupRecord", false);
        invalidField(kind, sample, "escalationDecision", false);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(CanonicalCodewordSet_StructuralBoundary) {
        constexpr auto kind = ContractKind::CanonicalCodewordSet;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "CanonicalCodewordSet");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"codewordSetID", "codewords", "sourceReference", "canonicalHash"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "codewordSetID", false);
        invalidField(kind, sample, "codewordSetID", "invalid constant");
        invalidField(kind, sample, "codewords", false);
        invalidField(kind, sample, "codewords", Json::array());
        tooManyItems(kind, sample, "codewords");
        invalidItem(kind, sample, "codewords");
        invalidField(kind, sample, "codewords", "invalid constant");
        invalidField(kind, sample, "sourceReference", false);
        invalidField(kind, sample, "sourceReference", "invalid constant");
        invalidField(kind, sample, "canonicalHash", false);
        invalidField(kind, sample, "canonicalHash", "invalid constant");
    }
    TEST_METHOD(CodewordTransformation_StructuralBoundary) {
        constexpr auto kind = ContractKind::CodewordTransformation;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "CodewordTransformation");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"transformationID", "inputState", "codeword", "outputState", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "transformationID", false);
        invalidField(kind, sample, "inputState", false);
        invalidField(kind, sample, "codeword", false);
        invalidField(kind, sample, "codeword", Json::array());
        tooManyItems(kind, sample, "codeword");
        invalidItem(kind, sample, "codeword");
        invalidField(kind, sample, "codeword", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "outputState", false);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(ContainmentDecision_StructuralBoundary) {
        constexpr auto kind = ContractKind::ContainmentDecision;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "ContainmentDecision");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"containmentDecisionID", "boundary", "allowedOperations", "restrictedOperations", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "containmentDecisionID", false);
        invalidField(kind, sample, "boundary", false);
        invalidField(kind, sample, "allowedOperations", false);
        invalidItem(kind, sample, "allowedOperations");
        invalidField(kind, sample, "restrictedOperations", false);
        invalidField(kind, sample, "restrictedOperations", Json::array());
        invalidItem(kind, sample, "restrictedOperations");
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(DesiredState_StructuralBoundary) {
        constexpr auto kind = ContractKind::DesiredState;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "DesiredState");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"desiredStateID", "desiredSystemIntent", "evidenceOnly"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "desiredStateID", false);
        invalidField(kind, sample, "desiredSystemIntent", false);
        invalidField(kind, sample, "evidenceOnly", 0);
    }
    TEST_METHOD(DesiredSystemIntent_StructuralBoundary) {
        constexpr auto kind = ContractKind::DesiredSystemIntent;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "DesiredSystemIntent");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"desiredSystemIntentID", "documentReference", "partialIntent", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "desiredSystemIntentID", false);
        invalidField(kind, sample, "documentReference", false);
        invalidField(kind, sample, "partialIntent", 0);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(DiagnosticChain_StructuralBoundary) {
        constexpr auto kind = ContractKind::DiagnosticChain;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "DiagnosticChain");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"chainID", "rootDiagnosticID", "diagnostics"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "chainID", false);
        invalidField(kind, sample, "rootDiagnosticID", false);
        invalidField(kind, sample, "diagnostics", false);
        invalidField(kind, sample, "diagnostics", Json::array());
        invalidItem(kind, sample, "diagnostics");
    }
    TEST_METHOD(DiagnosticEnvelope_StructuralBoundary) {
        constexpr auto kind = ContractKind::DiagnosticEnvelope;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "DiagnosticEnvelope");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"diagnosticID", "chainRootReference", "parentDiagnosticID", "diagnosticKind", "severity", "message", "ruleReferences", "sourceReferences", "evidence"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "diagnosticID", false);
        invalidField(kind, sample, "chainRootReference", false);
        invalidField(kind, sample, "parentDiagnosticID", false);
        invalidField(kind, sample, "diagnosticKind", false);
        invalidField(kind, sample, "diagnosticKind", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "severity", false);
        invalidField(kind, sample, "severity", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "message", false);
        invalidField(kind, sample, "ruleReferences", false);
        invalidField(kind, sample, "ruleReferences", Json::array());
        invalidItem(kind, sample, "ruleReferences");
        invalidField(kind, sample, "sourceReferences", false);
        invalidField(kind, sample, "sourceReferences", Json::array());
        invalidItem(kind, sample, "sourceReferences");
        invalidField(kind, sample, "evidence", false);
    }
    TEST_METHOD(DiagnosticReference_StructuralBoundary) {
        constexpr auto kind = ContractKind::DiagnosticReference;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "DiagnosticReference");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"diagnosticID", "chainRootReference", "diagnosticKind", "ruleReferences"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "diagnosticID", false);
        invalidField(kind, sample, "chainRootReference", false);
        invalidField(kind, sample, "diagnosticKind", false);
        invalidField(kind, sample, "diagnosticKind", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "ruleReferences", false);
        invalidField(kind, sample, "ruleReferences", Json::array());
        invalidItem(kind, sample, "ruleReferences");
    }
    TEST_METHOD(DriftEvent_StructuralBoundary) {
        constexpr auto kind = ContractKind::DriftEvent;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "DriftEvent");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"driftEventID", "surfaceDifferences", "evidenceOnly", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "driftEventID", false);
        invalidField(kind, sample, "surfaceDifferences", false);
        invalidField(kind, sample, "surfaceDifferences", Json::array());
        invalidItem(kind, sample, "surfaceDifferences");
        invalidField(kind, sample, "evidenceOnly", 0);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(DryRunResult_StructuralBoundary) {
        constexpr auto kind = ContractKind::DryRunResult;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "DryRunResult");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"dryRunResultID", "wouldMutate", "recoveryPlan", "verificationPlan", "diagnosticChain"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "dryRunResultID", false);
        invalidField(kind, sample, "wouldMutate", 0);
        invalidField(kind, sample, "recoveryPlan", false);
        invalidField(kind, sample, "verificationPlan", false);
        invalidField(kind, sample, "diagnosticChain", false);
    }
    TEST_METHOD(EncodedState_StructuralBoundary) {
        constexpr auto kind = ContractKind::EncodedState;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "EncodedState");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"encodedStateID", "encoding", "ashState", "evidenceOnly"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "encodedStateID", false);
        invalidField(kind, sample, "encoding", false);
        invalidField(kind, sample, "ashState", false);
        invalidField(kind, sample, "evidenceOnly", 0);
    }
    TEST_METHOD(EscalationDecision_StructuralBoundary) {
        constexpr auto kind = ContractKind::EscalationDecision;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "EscalationDecision");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"decisionID", "fromCategory", "toCategory", "reason", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "decisionID", false);
        invalidField(kind, sample, "fromCategory", false);
        invalidField(kind, sample, "fromCategory", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "toCategory", false);
        invalidField(kind, sample, "toCategory", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "reason", false);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(ExecutionContext_StructuralBoundary) {
        constexpr auto kind = ContractKind::ExecutionContext;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "ExecutionContext");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"executionContextID", "recoveryPlanID", "policyDecision", "backupResult", "verificationPlan", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "executionContextID", false);
        invalidField(kind, sample, "recoveryPlanID", false);
        invalidField(kind, sample, "policyDecision", false);
        invalidField(kind, sample, "backupResult", false);
        invalidField(kind, sample, "verificationPlan", false);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(ExecutionStepResult_StructuralBoundary) {
        constexpr auto kind = ContractKind::ExecutionStepResult;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "ExecutionStepResult");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"executionStepResultID", "stepID", "status", "observedHashAfterStep", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "executionStepResultID", false);
        invalidField(kind, sample, "stepID", false);
        invalidField(kind, sample, "status", false);
        invalidField(kind, sample, "status", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "observedHashAfterStep", false);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(FallbackDecision_StructuralBoundary) {
        constexpr auto kind = ContractKind::FallbackDecision;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "FallbackDecision");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"fallbackDecisionID", "registryReference", "selectedCandidateID", "status", "diagnosticReference", "reassessment"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "fallbackDecisionID", false);
        invalidField(kind, sample, "registryReference", false);
        invalidField(kind, sample, "registryReference", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "selectedCandidateID", false);
        invalidField(kind, sample, "status", false);
        invalidField(kind, sample, "status", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "diagnosticReference", false);
        invalidField(kind, sample, "reassessment", false);
        invalidField(kind, sample, "reassessment", "UNRECOGNIZED_ENUM");
    }
    TEST_METHOD(GenerationPlan_StructuralBoundary) {
        constexpr auto kind = ContractKind::GenerationPlan;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "GenerationPlan");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"planID", "planElements", "semanticInputs", "diagnosticReferences", "planHash"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "planID", false);
        invalidField(kind, sample, "planElements", false);
        invalidField(kind, sample, "planElements", Json::array());
        invalidItem(kind, sample, "planElements");
        invalidField(kind, sample, "semanticInputs", false);
        invalidField(kind, sample, "diagnosticReferences", false);
        invalidField(kind, sample, "diagnosticReferences", Json::array());
        invalidItem(kind, sample, "diagnosticReferences");
        invalidField(kind, sample, "planHash", false);
    }
    TEST_METHOD(HealResult_StructuralBoundary) {
        constexpr auto kind = ContractKind::HealResult;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "HealResult");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"healResultID", "status", "recoveryPlan", "auditChain", "diagnosticChain"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "healResultID", false);
        invalidField(kind, sample, "status", false);
        invalidField(kind, sample, "status", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "recoveryPlan", false);
        invalidField(kind, sample, "auditChain", false);
        invalidField(kind, sample, "diagnosticChain", false);
    }
    TEST_METHOD(Invariant_StructuralBoundary) {
        constexpr auto kind = ContractKind::Invariant;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "Invariant");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"invariantID", "conformanceCategory", "sourceReference", "diagnosticRule"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "invariantID", false);
        invalidField(kind, sample, "conformanceCategory", false);
        invalidField(kind, sample, "sourceReference", false);
        invalidField(kind, sample, "diagnosticRule", false);
    }
    TEST_METHOD(JsonCanonicalizationRule_StructuralBoundary) {
        constexpr auto kind = ContractKind::JsonCanonicalizationRule;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "JsonCanonicalizationRule");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"ruleID", "objectKeyOrdering", "arrayOrdering", "numberEncoding", "hashAlgorithm"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "ruleID", false);
        invalidField(kind, sample, "objectKeyOrdering", false);
        invalidField(kind, sample, "objectKeyOrdering", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "arrayOrdering", false);
        invalidField(kind, sample, "arrayOrdering", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "numberEncoding", false);
        invalidField(kind, sample, "numberEncoding", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "hashAlgorithm", false);
        invalidField(kind, sample, "hashAlgorithm", "UNRECOGNIZED_ENUM");
    }
    TEST_METHOD(JsonDocumentReference_StructuralBoundary) {
        constexpr auto kind = ContractKind::JsonDocumentReference;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "JsonDocumentReference");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"documentID", "role", "canonicalHash", "sourceReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "documentID", false);
        invalidField(kind, sample, "role", false);
        invalidField(kind, sample, "role", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "canonicalHash", false);
        invalidField(kind, sample, "sourceReference", false);
    }
    TEST_METHOD(JsonMutationOperation_StructuralBoundary) {
        constexpr auto kind = ContractKind::JsonMutationOperation;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "JsonMutationOperation");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"operationID", "op", "path", "preconditionHash", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "operationID", false);
        invalidField(kind, sample, "op", false);
        invalidField(kind, sample, "op", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "path", false);
        invalidField(kind, sample, "preconditionHash", false);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(JsonPointer_StructuralBoundary) {
        constexpr auto kind = ContractKind::JsonPointer;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "JsonPointer");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"pointer", "tokens", "pointsToMissing", "pointsToNull"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "pointer", false);
        invalidField(kind, sample, "pointer", "invalid pattern");
        invalidField(kind, sample, "tokens", false);
        invalidItem(kind, sample, "tokens");
        invalidField(kind, sample, "pointsToMissing", 0);
        invalidField(kind, sample, "pointsToNull", 0);
    }
    TEST_METHOD(MappingAmbiguity_StructuralBoundary) {
        constexpr auto kind = ContractKind::MappingAmbiguity;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "MappingAmbiguity");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"ambiguityID", "dimensionID", "candidateValues", "evidence", "blockingRule", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "ambiguityID", false);
        invalidField(kind, sample, "dimensionID", false);
        invalidField(kind, sample, "dimensionID", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "candidateValues", false);
        invalidField(kind, sample, "candidateValues", Json::array());
        invalidItem(kind, sample, "candidateValues");
        invalidField(kind, sample, "evidence", false);
        invalidField(kind, sample, "evidence", Json::array());
        invalidItem(kind, sample, "evidence");
        invalidField(kind, sample, "blockingRule", false);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(MappingResult_StructuralBoundary) {
        constexpr auto kind = ContractKind::MappingResult;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "MappingResult");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"mappingResultID", "status", "dimensionBindings", "ambiguities", "diagnosticReferences"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "mappingResultID", false);
        invalidField(kind, sample, "status", false);
        invalidField(kind, sample, "status", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "projectedState", false);
        invalidField(kind, sample, "dimensionBindings", false);
        invalidField(kind, sample, "dimensionBindings", Json::array());
        tooManyItems(kind, sample, "dimensionBindings");
        invalidItem(kind, sample, "dimensionBindings");
        invalidField(kind, sample, "ambiguities", false);
        invalidItem(kind, sample, "ambiguities");
        invalidField(kind, sample, "diagnosticReferences", false);
        invalidField(kind, sample, "diagnosticReferences", Json::array());
        invalidItem(kind, sample, "diagnosticReferences");
    }
    TEST_METHOD(ModuleManifest_StructuralBoundary) {
        constexpr auto kind = ContractKind::ModuleManifest;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "ModuleManifest");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"moduleManifestID", "aeostaraVersion", "modules", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "moduleManifestID", false);
        invalidField(kind, sample, "aeostaraVersion", false);
        invalidField(kind, sample, "modules", false);
        invalidField(kind, sample, "modules", Json::array());
        invalidItem(kind, sample, "modules");
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(ObservedState_StructuralBoundary) {
        constexpr auto kind = ContractKind::ObservedState;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "ObservedState");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"observedStateID", "observedSystemState", "evidenceOnly"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "observedStateID", false);
        invalidField(kind, sample, "observedSystemState", false);
        invalidField(kind, sample, "evidenceOnly", 0);
    }
    TEST_METHOD(ObservedSystemState_StructuralBoundary) {
        constexpr auto kind = ContractKind::ObservedSystemState;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "ObservedSystemState");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"observedSystemStateID", "documentReference", "surfaceDifferences", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "observedSystemStateID", false);
        invalidField(kind, sample, "documentReference", false);
        invalidField(kind, sample, "surfaceDifferences", false);
        invalidItem(kind, sample, "surfaceDifferences");
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(PolicyBundle_StructuralBoundary) {
        constexpr auto kind = ContractKind::PolicyBundle;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "PolicyBundle");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"policyBundleID", "sourceReferences", "rules", "bundleHash"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "policyBundleID", false);
        invalidField(kind, sample, "sourceReferences", false);
        invalidField(kind, sample, "sourceReferences", Json::array());
        invalidItem(kind, sample, "sourceReferences");
        invalidField(kind, sample, "rules", false);
        invalidField(kind, sample, "rules", Json::array());
        invalidItem(kind, sample, "rules");
        invalidField(kind, sample, "bundleHash", false);
    }
    TEST_METHOD(PolicyDecision_StructuralBoundary) {
        constexpr auto kind = ContractKind::PolicyDecision;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "PolicyDecision");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"policyDecisionID", "decision", "policyBundleID", "reasons", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "policyDecisionID", false);
        invalidField(kind, sample, "decision", false);
        invalidField(kind, sample, "decision", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "policyBundleID", false);
        invalidField(kind, sample, "reasons", false);
        invalidField(kind, sample, "reasons", Json::array());
        invalidItem(kind, sample, "reasons");
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(RealmIdentity_StructuralBoundary) {
        constexpr auto kind = ContractKind::RealmIdentity;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "RealmIdentity");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"realmID", "stateReference", "encoding", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "realmID", false);
        invalidField(kind, sample, "realmID", "invalid pattern");
        invalidField(kind, sample, "stateReference", false);
        invalidField(kind, sample, "stateReference", "invalid pattern");
        invalidField(kind, sample, "encoding", false);
        invalidField(kind, sample, "encoding", "invalid constant");
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(RecoveryCategory_StructuralBoundary) {
        constexpr auto kind = ContractKind::RecoveryCategory;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "RecoveryCategory");
        check(kind, sample, true);
        check(kind, false, false);
        check(kind, "UNRECOGNIZED_ENUM", false);
    }
    TEST_METHOD(RecoveryOutcome_StructuralBoundary) {
        constexpr auto kind = ContractKind::RecoveryOutcome;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "RecoveryOutcome");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"outcomeID", "status", "recoveryCategory", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "outcomeID", false);
        invalidField(kind, sample, "status", false);
        invalidField(kind, sample, "status", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "recoveryCategory", false);
        invalidField(kind, sample, "recoveryCategory", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "escalationDecision", false);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(RecoveryPlan_StructuralBoundary) {
        constexpr auto kind = ContractKind::RecoveryPlan;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "RecoveryPlan");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"recoveryPlanID", "planDisposition", "diagnosticReference", "stateClass", "recoveryCategory", "requiresPolicyGate", "requiresBackup", "recoverySteps", "planHash", "createdAt"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "recoveryPlanID", false);
        invalidField(kind, sample, "planDisposition", false);
        invalidField(kind, sample, "planDisposition", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "diagnosticReference", false);
        invalidField(kind, sample, "stateClass", false);
        invalidField(kind, sample, "stateClass", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "recoveryCategory", false);
        invalidField(kind, sample, "recoveryCategory", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "requiresPolicyGate", 0);
        invalidField(kind, sample, "requiresBackup", 0);
        invalidField(kind, sample, "recoverySteps", false);
        invalidItem(kind, sample, "recoverySteps");
        invalidField(kind, sample, "planHash", false);
        invalidField(kind, sample, "createdAt", false);
    }
    TEST_METHOD(RecoveryStep_StructuralBoundary) {
        constexpr auto kind = ContractKind::RecoveryStep;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "RecoveryStep");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"stepID", "stepType", "description", "jsonMutationOperations", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "stepID", false);
        invalidField(kind, sample, "stepType", false);
        invalidField(kind, sample, "stepType", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "description", false);
        invalidField(kind, sample, "jsonMutationOperations", false);
        invalidItem(kind, sample, "jsonMutationOperations");
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(RepairAction_StructuralBoundary) {
        constexpr auto kind = ContractKind::RepairAction;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "RepairAction");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"repairActionID", "recoveryStep", "actuatorParameters"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "repairActionID", false);
        invalidField(kind, sample, "recoveryStep", false);
        invalidField(kind, sample, "actuatorParameters", false);
    }
    TEST_METHOD(RepairPlan_StructuralBoundary) {
        constexpr auto kind = ContractKind::RepairPlan;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "RepairPlan");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"repairPlanID", "recoveryPlan", "repairActions"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "repairPlanID", false);
        invalidField(kind, sample, "recoveryPlan", false);
        invalidField(kind, sample, "repairActions", false);
        invalidItem(kind, sample, "repairActions");
    }
    TEST_METHOD(RollbackPlan_StructuralBoundary) {
        constexpr auto kind = ContractKind::RollbackPlan;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "RollbackPlan");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"rollbackPlanID", "backupRecordID", "triggerVerificationResultID", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "rollbackPlanID", false);
        invalidField(kind, sample, "backupRecordID", false);
        invalidField(kind, sample, "triggerVerificationResultID", false);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(RollbackResult_StructuralBoundary) {
        constexpr auto kind = ContractKind::RollbackResult;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "RollbackResult");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"rollbackResultID", "status", "backupRecordID", "restoredHash", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "rollbackResultID", false);
        invalidField(kind, sample, "status", false);
        invalidField(kind, sample, "status", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "backupRecordID", false);
        invalidField(kind, sample, "restoredHash", false);
        invalidField(kind, sample, "escalationDecision", false);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(RuleReference_StructuralBoundary) {
        constexpr auto kind = ContractKind::RuleReference;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "RuleReference");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"ruleID", "sourceReference", "ruleFamily"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "ruleID", false);
        invalidField(kind, sample, "ruleID", "invalid pattern");
        invalidField(kind, sample, "sourceReference", false);
        invalidField(kind, sample, "ruleFamily", false);
    }
    TEST_METHOD(SafeHaltDecision_StructuralBoundary) {
        constexpr auto kind = ContractKind::SafeHaltDecision;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "SafeHaltDecision");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"safeHaltDecisionID", "terminal", "blockedTransitions", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "safeHaltDecisionID", false);
        invalidField(kind, sample, "terminal", 0);
        invalidField(kind, sample, "terminal", false);
        invalidField(kind, sample, "blockedTransitions", false);
        invalidField(kind, sample, "blockedTransitions", Json::array());
        invalidItem(kind, sample, "blockedTransitions");
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(SemanticDimensionBinding_StructuralBoundary) {
        constexpr auto kind = ContractKind::SemanticDimensionBinding;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "SemanticDimensionBinding");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"dimensionID", "sourcePointers", "mappingRule", "evidence", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "dimensionID", false);
        invalidField(kind, sample, "dimensionID", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "sourcePointers", false);
        invalidField(kind, sample, "sourcePointers", Json::array());
        invalidItem(kind, sample, "sourcePointers");
        invalidField(kind, sample, "mappingRule", false);
        invalidField(kind, sample, "evidence", false);
        invalidField(kind, sample, "evidence", Json::array());
        invalidItem(kind, sample, "evidence");
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(SemanticProjectionSpec_StructuralBoundary) {
        constexpr auto kind = ContractKind::SemanticProjectionSpec;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "SemanticProjectionSpec");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"projectionSpecID", "dimensions", "version", "sourceReferences"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "projectionSpecID", false);
        invalidField(kind, sample, "dimensions", false);
        invalidField(kind, sample, "dimensions", Json::array());
        tooManyItems(kind, sample, "dimensions");
        invalidItem(kind, sample, "dimensions");
        invalidField(kind, sample, "version", false);
        invalidField(kind, sample, "sourceReferences", false);
        invalidField(kind, sample, "sourceReferences", Json::array());
        invalidItem(kind, sample, "sourceReferences");
    }
    TEST_METHOD(StateValidityDiagnostic_StructuralBoundary) {
        constexpr auto kind = ContractKind::StateValidityDiagnostic;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "StateValidityDiagnostic");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"stateValidityDiagnosticID", "diagnosticEnvelope", "admissibilityStatus", "rawCandidateReference", "inputStatus", "stateReference", "orbitReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "stateValidityDiagnosticID", false);
        invalidField(kind, sample, "diagnosticEnvelope", false);
        invalidField(kind, sample, "admissibilityStatus", false);
        invalidField(kind, sample, "admissibilityStatus", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "rawCandidateReference", false);
        invalidField(kind, sample, "inputStatus", false);
        invalidField(kind, sample, "inputStatus", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "stateReference", false);
        invalidField(kind, sample, "orbitReference", false);
    }
    TEST_METHOD(SurfaceDifference_StructuralBoundary) {
        constexpr auto kind = ContractKind::SurfaceDifference;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "SurfaceDifference");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"differenceID", "path", "differenceKind", "observedDocument", "desiredDocument", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "differenceID", false);
        invalidField(kind, sample, "path", false);
        invalidField(kind, sample, "differenceKind", false);
        invalidField(kind, sample, "differenceKind", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "observedDocument", false);
        invalidField(kind, sample, "desiredDocument", false);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(SystemStateClass_StructuralBoundary) {
        constexpr auto kind = ContractKind::SystemStateClass;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "SystemStateClass");
        check(kind, sample, true);
        check(kind, false, false);
        check(kind, "UNRECOGNIZED_ENUM", false);
    }
    TEST_METHOD(TopologyPlan_StructuralBoundary) {
        constexpr auto kind = ContractKind::TopologyPlan;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "TopologyPlan");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"topologyID", "rootState", "nodes", "edges", "lineage", "diagnosticReferences"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "topologyID", false);
        invalidField(kind, sample, "rootState", false);
        invalidField(kind, sample, "nodes", false);
        invalidField(kind, sample, "nodes", Json::array());
        invalidItem(kind, sample, "nodes");
        invalidField(kind, sample, "edges", false);
        invalidItem(kind, sample, "edges");
        invalidField(kind, sample, "lineage", false);
        invalidField(kind, sample, "diagnosticReferences", false);
        invalidField(kind, sample, "diagnosticReferences", Json::array());
        invalidItem(kind, sample, "diagnosticReferences");
    }
    TEST_METHOD(TransitionDefinition_StructuralBoundary) {
        constexpr auto kind = ContractKind::TransitionDefinition;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "TransitionDefinition");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"transitionID", "codewordReference", "preconditions", "diagnosticRules"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "transitionID", false);
        invalidField(kind, sample, "transitionID", "invalid pattern");
        invalidField(kind, sample, "codewordReference", false);
        invalidField(kind, sample, "codewordReference", "invalid pattern");
        invalidField(kind, sample, "preconditions", false);
        invalidField(kind, sample, "preconditions", Json::array());
        invalidItem(kind, sample, "preconditions");
        invalidField(kind, sample, "diagnosticRules", false);
        invalidField(kind, sample, "diagnosticRules", Json::array());
        invalidItem(kind, sample, "diagnosticRules");
    }
    TEST_METHOD(TransitionResult_StructuralBoundary) {
        constexpr auto kind = ContractKind::TransitionResult;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "TransitionResult");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"resultID", "transitionID", "inputState", "outputState", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "resultID", false);
        invalidField(kind, sample, "transitionID", false);
        invalidField(kind, sample, "transitionID", "invalid pattern");
        invalidField(kind, sample, "inputState", false);
        invalidField(kind, sample, "outputState", false);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(VerificationPlan_StructuralBoundary) {
        constexpr auto kind = ContractKind::VerificationPlan;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "VerificationPlan");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"verificationPlanID", "checks", "expectedSemanticState", "generatedBeforeMutation", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "verificationPlanID", false);
        invalidField(kind, sample, "checks", false);
        invalidField(kind, sample, "checks", Json::array());
        invalidItem(kind, sample, "checks");
        invalidField(kind, sample, "expectedSemanticState", false);
        invalidField(kind, sample, "generatedBeforeMutation", 0);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(VerificationResult_StructuralBoundary) {
        constexpr auto kind = ContractKind::VerificationResult;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "VerificationResult");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"verificationResultID", "verificationPlanID", "status", "expectedSemanticState", "actualSemanticState", "diagnosticReference"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "verificationResultID", false);
        invalidField(kind, sample, "verificationPlanID", false);
        invalidField(kind, sample, "status", false);
        invalidField(kind, sample, "status", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "expectedSemanticState", false);
        invalidField(kind, sample, "actualSemanticState", false);
        invalidField(kind, sample, "diagnosticReference", false);
    }
    TEST_METHOD(OperationalContext_StructuralBoundary) {
        constexpr auto kind = ContractKind::OperationalContext;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "OperationalContext");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"context_id", "context_version", "registry_versions", "propagation_risk_policy", "containment_policy", "halt_policy", "allowed_stable_states", "preferred_state", "fallback_policy_instance"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "context_id", false);
        invalidField(kind, sample, "context_id", " ");
        invalidField(kind, sample, "context_version", false);
        invalidField(kind, sample, "context_version", "invalid constant");
        invalidField(kind, sample, "registry_versions", false);
        invalidField(kind, sample, "registry_versions", "invalid constant");
        invalidField(kind, sample, "propagation_risk_policy", false);
        invalidField(kind, sample, "propagation_risk_policy", "invalid constant");
        invalidField(kind, sample, "containment_policy", false);
        invalidField(kind, sample, "containment_policy", "invalid constant");
        invalidField(kind, sample, "halt_policy", false);
        invalidField(kind, sample, "halt_policy", "invalid constant");
        invalidField(kind, sample, "allowed_stable_states", false);
        invalidField(kind, sample, "allowed_stable_states", Json::array());
        invalidItem(kind, sample, "allowed_stable_states");
        invalidField(kind, sample, "preferred_state", false);
        invalidField(kind, sample, "fallback_policy_instance", false);
    }
    TEST_METHOD(StateAssessment_StructuralBoundary) {
        constexpr auto kind = ContractKind::StateAssessment;
        const Json sample = example(kind);
        Assert::IsTrue(contract_name(kind) == "StateAssessment");
        check(kind, sample, true);
        check(kind, false, false);
        requiredFields(kind, sample, {"input_status", "status", "state", "assessment_blocked", "state_class", "category", "candidate_targets", "selected_target", "codeword_id", "delta", "operational_context_id", "context_digest", "runtime_mode"});
        invalidField(kind, sample, "unrecognizedField", 0);
        invalidField(kind, sample, "input_status", false);
        invalidField(kind, sample, "input_status", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "status", false);
        invalidField(kind, sample, "status", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "state", false);
        invalidField(kind, sample, "assessment_blocked", 0);
        invalidField(kind, sample, "state_class", false);
        invalidField(kind, sample, "state_class", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "category", false);
        invalidField(kind, sample, "category", "UNRECOGNIZED_ENUM");
        invalidField(kind, sample, "candidate_targets", false);
        invalidItem(kind, sample, "candidate_targets");
        invalidField(kind, sample, "selected_target", false);
        invalidField(kind, sample, "codeword_id", false);
        invalidField(kind, sample, "delta", false);
        invalidField(kind, sample, "operational_context_id", false);
        invalidField(kind, sample, "context_digest", false);
        invalidField(kind, sample, "runtime_mode", false);
    }
// END generated tests
    TEST_METHOD(MaskAndState_ExactMembershipAndWireTypes) {
        constexpr auto maskKind = ContractKind::CodewordTransformation;
        constexpr auto setKind = ContractKind::CanonicalCodewordSet;
        const auto transform = example(maskKind);
        const auto reference = example(setKind);
        const auto& words = reference.at("codewords").array_items();
        Assert::IsTrue(words.size() == 16 && words.at(9) == transform.at("codeword"));
        for (int n = 0; n < 512; ++n) {
            Json bits = Json::array();
            for (int shift = 8; shift >= 0; --shift) bits.push_back((n >> shift) & 1);
            auto value = transform;
            value["codeword"] = bits;
            // Membership is structural. The state delta is checked by the provider.
            bool member = false;
            for (const auto& word : words) if (bits == word) member = true;
            check(maskKind, value, member);
        }
        invalidField(maskKind, transform, "codeword", Json::parse("[1,0,0,1,1,0,0,1,0]"));
        invalidField(setKind, reference, "canonicalHash", std::string(64, '0'));
        auto swapped = reference;
        std::swap(swapped.at("codewords").at(7), swapped.at("codewords").at(8));
        check(setKind, swapped, false);
        for (const Json& bit : {Json(true), Json(1.0), Json::parse("1.0"), Json::parse("1e0"), Json(0.5)}) {
            auto value = transform;
            value["codeword"].at(0) = bit;
            check(maskKind, value, false);
            auto set = reference;
            set["codewords"].at(9).at(0) = bit;
            check(setKind, set, false);
            auto state = transform.at("outputState");
            state.at("coordinates").at(0) = bit;
            check(ContractKind::AshState, state, false);
        }
    }
    TEST_METHOD(GeometryBoundaries_RejectStaleIdentifiersAndPartialStates) {
        constexpr auto kind = ContractKind::AdmissibilityResult;
        auto result = example(kind);
        invalidField(kind, result, "orbitReference", "APS-ORBIT-32");
        invalidField(kind, result, "stateReference", "00000000");
        invalidField(kind, result, "inputStatus", "MALFORMED");
        result["status"] = "MALFORMED_INPUT";
        result["inputStatus"] = "MALFORMED";
        check(kind, result, false);
        result["orbitReference"] = nullptr;
        result["stateReference"] = nullptr;
        check(kind, result, true);
        const auto state = example(ContractKind::AshState);
        invalidField(ContractKind::AshState, state, "stateID", "APS-REALM-512");
        invalidField(ContractKind::AshState, state, "canonicalHash", std::string(64, 'A'));
        const auto transition = example(ContractKind::TransitionDefinition);
        invalidField(ContractKind::TransitionDefinition, transition, "transitionID", "APS-TRANSITION-CW-16");
        invalidField(ContractKind::TransitionDefinition, transition, "codewordReference", "APS-CW-16");
        constexpr auto topology = ContractKind::TopologyPlan;
        auto tree = example(topology);
        tree["edges"] = Json::array();
        check(topology, tree, false);
        tree["nodes"].array_items().resize(1);
        check(topology, tree, false);
        tree["lineage"]["depth"] = 0;
        check(topology, tree, true);
        tree["nodes"].at(0).erase("parent_path");
        check(topology, tree, false);
    }
    TEST_METHOD(MappingResult_ProjectionOnlyForOrderedMappedEvidence) {
        constexpr auto kind = ContractKind::MappingResult;
        auto mapped = example(kind);
        auto reversed = mapped;
        std::swap(reversed.at("dimensionBindings").at(7), reversed.at("dimensionBindings").at(8));
        check(kind, reversed, false);
        invalidField(kind, mapped, "status", "BLOCKED");
        invalidField(kind, mapped, "ambiguities", Json::array({example(ContractKind::MappingAmbiguity)}));
        mapped.erase("projectedState");
        check(kind, mapped, false);
        mapped["status"] = "BLOCKED";
        check(kind, mapped, true);
        mapped["status"] = "AMBIGUOUS";
        check(kind, mapped, false);
        mapped["ambiguities"].push_back(example(ContractKind::MappingAmbiguity));
        check(kind, mapped, true);
    }
    TEST_METHOD(OperationalContext_AllFallbackBranches) {
        constexpr auto kind = ContractKind::OperationalContext;
        auto context = example(kind);
        invalidField(kind, context, "context_id", " \t\n\xc2\xa0");
        invalidField(kind, context, "allowed_stable_states", Json::array({"000000000", "000000000"}));
        auto& policy = context["fallback_policy_instance"];
        policy["candidates"].push_back(Json{{"state", "000000000"}, {"evidence", "measured"}, {"configured_rank", 0}});
        check(kind, context, false);
        policy["policy_id"] = "FALLBACK-STATE-001";
        check(kind, context, true);
        auto& candidate = policy["candidates"].at(0);
        candidate["configured_rank"] = -1;
        check(kind, context, false);
        policy["policy_id"] = "FALLBACK-STATE-002";
        candidate["verification_sequence"] = 1;
        check(kind, context, false);
        candidate.erase("configured_rank");
        check(kind, context, true);
        const auto duplicate = candidate;
        policy["candidates"].push_back(duplicate);
        check(kind, context, false);
    }
    TEST_METHOD(Assessment_NullClassAndCategoryStayBlocked) {
        constexpr auto kind = ContractKind::StateAssessment;
        auto decision = example(kind);
        invalidField(kind, decision, "category", "NO_ACTION");
        invalidField(kind, decision, "codeword_id", nullptr);
        invalidField(kind, decision, "selected_target", nullptr);
        invalidField(kind, decision, "runtime_mode", nullptr);
        invalidField(kind, decision, "assessment_blocked", true);
        auto invalid = decision;
        invalid["state"]["realm_index"] = 512;
        check(kind, invalid, false);
        decision["assessment_blocked"] = true;
        decision["candidate_targets"] = Json::array();
        for (const auto* key : {"state_class", "category", "selected_target", "codeword_id", "delta",
                                "operational_context_id", "context_digest", "runtime_mode"}) {
            decision[key] = nullptr;
        }
        check(kind, decision, true);
        decision["input_status"] = "MALFORMED";
        decision["status"] = "MALFORMED_INPUT";
        check(kind, decision, false);
        decision["state"] = nullptr;
        check(kind, decision, true);
    }
    TEST_METHOD(RecoveryPlan_RejectExecutableUnresolvedTargetsAndLegacyCategories) {
        constexpr auto kind = ContractKind::RecoveryPlan;
        auto plan = example(kind);
        plan["stateClass"] = "UNSTABLE";
        plan["recoveryCategory"] = "TARGET_RESOLUTION_REQUIRED";
        plan["planDisposition"] = "TARGET_RESOLUTION_REQUIRED";
        check(kind, plan, true);
        invalidField(kind, plan, "recoveryCategory", "NORMALIZE_STATE");
        invalidField(kind, plan, "recoveryCategory", "APPLY_CORRECTION");
        invalidField(kind, plan, "requiresBackup", true);
        invalidField(kind, plan, "planDisposition", "MUTATION_REQUIRED");
        invalidField(kind, plan, "recoverySteps", Json::array({example(ContractKind::RecoveryStep)}));
        constexpr auto fallback = ContractKind::FallbackDecision;
        auto result = example(fallback);
        invalidField(fallback, result, "reassessment", "FAILED");
        invalidField(fallback, result, "registryReference", "FALLBACK-STATE-999");
        result["status"] = "ESCALATE_TO_CONTAINMENT";
        check(fallback, result, false);
        result["selectedCandidateID"] = nullptr;
        result["reassessment"] = nullptr;
        check(fallback, result, true);
    }
    TEST_METHOD(TypedContract_OwnershipAndSerialization) {
        Json input{{"ruleID", "ASH-STA-VAL-001"}, {"sourceReference", "structural-test-source"}, {"ruleFamily", "test"}};
        const RuleReference rule(input);
        input["ruleID"] = "bad";
        const Json serialized = rule;
        Assert::IsTrue(rule == serialized.get<RuleReference>());
        Assert::AreEqual(std::string("ASH-STA-VAL-001"), rule.value().at("ruleID").get<std::string>());
    }
};
} // namespace AeostaraCoreTests
