// Aeostara
// Copyright (c) 2026 James Daley, Raven Forge Software.
// SPDX-License-Identifier: Apache-2.0
#include "AeostaraCore/BaseContracts.h"
#include <algorithm>
#include <array>
#include <optional>
#include <set>

namespace Aeostara::BaseContracts {
namespace {
constexpr std::size_t contractCount = static_cast<std::size_t>(ContractKind::Count);
constexpr std::size_t absent = static_cast<std::size_t>(-1);
enum class Pattern { None, Pointer, Rule, Orbit, Codeword, Transition, Realm, Digest, Signature, Nonblank };
struct Field final { std::string_view name; std::size_t node; };

// The references form an acyclic graph. An empty descriptor accepts any JSON value.
// Required keys are independent of declared properties (e.g. open topology nodes).
struct Descriptor final {
    unsigned typeMask = 127;
    std::vector<std::string_view> required{};
    std::vector<Field> fields{};
    bool closed = false;
    std::vector<std::size_t> positions{};
    std::size_t item = absent;
    std::size_t minItems = 0;
    std::size_t maxItems = absent;
    bool uniqueItems = false;
    std::optional<int> minimum{};
    std::optional<int> maximum{};
    bool nonempty = false;
    Pattern pattern = Pattern::None;
    std::optional<Json> exact{};
    std::vector<Json> choices{};
    std::vector<std::size_t> allOf{};
    std::vector<std::size_t> anyOf{};
    std::vector<std::size_t> oneOf{};
    std::size_t excluded = absent;
    std::size_t condition = absent;
    std::size_t whenTrue = absent;
    std::size_t whenFalse = absent;
};

// BEGIN generated tables
// Structural descriptors derived from flynn33/aeostara 22cf8e5d15f8738ac39abfed1b0337fd135dd12a.
const Descriptor& descriptorAt(std::size_t index) {
    static const Descriptor values[]{
        /* 0 */ {.typeMask = 16},
        /* 1 */ {.typeMask = 17},
        /* 2 */ {.typeMask = 16, .choices = {Json("WELL_FORMED_REALM"), Json("MALFORMED_INPUT")}},
        /* 3 */ {.typeMask = 16, .choices = {Json("STATE_VALIDITY"), Json("RECOVERY"), Json("POLICY"), Json("BACKUP"), Json("EXECUTION"), Json("VERIFICATION"), Json("ROLLBACK"), Json("FALLBACK"), Json("CONTAINMENT"), Json("SAFE_HALT"), Json("AUDIT"), Json("MAPPING"), Json("JSON_SEMANTICS")}},
        /* 4 */ {.typeMask = 16, .pattern = Pattern::Rule},
        /* 5 */ {.typeMask = 64, .required = {"ruleID", "sourceReference", "ruleFamily"}, .fields = {{"ruleID", 4}, {"sourceReference", 0}, {"ruleFamily", 0}}, .closed = true},
        /* 6 */ {.typeMask = 32, .item = 5, .minItems = 1},
        /* 7 */ {.typeMask = 64, .required = {"diagnosticID", "chainRootReference", "diagnosticKind", "ruleReferences"}, .fields = {{"diagnosticID", 0}, {"chainRootReference", 0}, {"diagnosticKind", 3}, {"ruleReferences", 6}}, .closed = true},
        /* 8 */ {.typeMask = 16, .choices = {Json("WELL_FORMED"), Json("MALFORMED")}},
        /* 9 */ {.exact = Json("WELL_FORMED_REALM")},
        /* 10 */ {.fields = {{"status", 9}}},
        /* 11 */ {.exact = Json("WELL_FORMED")},
        /* 12 */ {.typeMask = 16, .pattern = Pattern::Signature},
        /* 13 */ {.typeMask = 16, .pattern = Pattern::Orbit},
        /* 14 */ {.fields = {{"inputStatus", 11}, {"stateReference", 12}, {"orbitReference", 13}}},
        /* 15 */ {.exact = Json("MALFORMED")},
        /* 16 */ {.typeMask = 1},
        /* 17 */ {.fields = {{"inputStatus", 15}, {"stateReference", 16}, {"orbitReference", 16}}},
        /* 18 */ {.typeMask = 64, .required = {"resultID", "stateReference", "status", "orbitReference", "diagnosticReference", "inputStatus"}, .fields = {{"resultID", 0}, {"stateReference", 1}, {"status", 2}, {"orbitReference", 1}, {"diagnosticReference", 7}, {"inputStatus", 8}}, .closed = true, .condition = 10, .whenTrue = 14, .whenFalse = 17},
        /* 19 */ {.typeMask = 64},
        /* 20 */ {.typeMask = 32, .item = 19, .minItems = 1},
        /* 21 */ {.typeMask = 64, .required = {"emissionPlanID", "generationPlanID", "artifacts", "traceability"}, .fields = {{"emissionPlanID", 0}, {"generationPlanID", 0}, {"artifacts", 20}, {"traceability", 20}}, .closed = true},
        /* 22 */ {.typeMask = 16, .pattern = Pattern::Realm},
        /* 23 */ {.typeMask = 8, .choices = {Json(0), Json(1)}},
        /* 24 */ {.typeMask = 32, .item = 23, .minItems = 9, .maxItems = 9},
        /* 25 */ {.typeMask = 16, .pattern = Pattern::Digest},
        /* 26 */ {.typeMask = 64, .required = {"stateID", "coordinates", "sourceReference", "canonicalHash"}, .fields = {{"stateID", 22}, {"coordinates", 24}, {"sourceReference", 0}, {"canonicalHash", 25}}, .closed = true},
        /* 27 */ {.typeMask = 16, .exact = Json("F2^9-binary-vector")},
        /* 28 */ {.typeMask = 64, .required = {"realmID", "stateReference", "encoding", "diagnosticReference"}, .fields = {{"realmID", 22}, {"stateReference", 12}, {"encoding", 27}, {"diagnosticReference", 7}}, .closed = true},
        /* 29 */ {.typeMask = 64, .required = {"ashSemanticStateID", "ashState", "admissibilityResult", "realmIdentity", "diagnosticReference"}, .fields = {{"ashSemanticStateID", 0}, {"ashState", 26}, {"admissibilityResult", 18}, {"realmIdentity", 28}, {"diagnosticReference", 7}}, .closed = true},
        /* 30 */ {.typeMask = 8},
        /* 31 */ {.typeMask = 16, .choices = {Json("OBSERVE"), Json("NORMALIZE"), Json("PROJECT"), Json("DIAGNOSE"), Json("CLASSIFY"), Json("PLAN"), Json("POLICY_GATE"), Json("BACKUP"), Json("EXECUTE"), Json("VERIFY"), Json("ROLLBACK"), Json("FALLBACK"), Json("CONTAINMENT"), Json("SAFE_HALT"), Json("RESULT")}},
        /* 32 */ {.typeMask = 64, .required = {"auditEventID", "eventSequence", "eventType", "diagnosticReference", "occurredAt", "details"}, .fields = {{"auditEventID", 0}, {"eventSequence", 30}, {"eventType", 31}, {"diagnosticReference", 7}, {"occurredAt", 0}, {"details", 19}}, .closed = true},
        /* 33 */ {.typeMask = 32, .item = 32, .minItems = 1},
        /* 34 */ {.typeMask = 64, .required = {"auditChainID", "diagnosticChainReference", "events"}, .fields = {{"auditChainID", 0}, {"diagnosticChainReference", 0}, {"events", 33}}, .closed = true},
        /* 35 */ {.typeMask = 16, .choices = {Json("INFO"), Json("WARNING"), Json("ERROR"), Json("CRITICAL")}},
        /* 36 */ {.typeMask = 32, .item = 0, .minItems = 1},
        /* 37 */ {.typeMask = 64, .required = {"diagnosticID", "chainRootReference", "parentDiagnosticID", "diagnosticKind", "severity", "message", "ruleReferences", "sourceReferences", "evidence"}, .fields = {{"diagnosticID", 0}, {"chainRootReference", 0}, {"parentDiagnosticID", 1}, {"diagnosticKind", 3}, {"severity", 35}, {"message", 0}, {"ruleReferences", 6}, {"sourceReferences", 36}, {"evidence", 19}}, .closed = true},
        /* 38 */ {.typeMask = 16, .choices = {Json("PASS"), Json("FAIL"), Json("BLOCKED")}},
        /* 39 */ {.typeMask = 64, .required = {"axiomID", "diagnosticEnvelope", "evaluationResult", "evidence"}, .fields = {{"axiomID", 0}, {"diagnosticEnvelope", 37}, {"evaluationResult", 38}, {"evidence", 19}}, .closed = true},
        /* 40 */ {.typeMask = 16, .choices = {Json("OBSERVED"), Json("DESIRED"), Json("CANONICALIZED"), Json("BACKUP")}},
        /* 41 */ {.typeMask = 64, .required = {"documentID", "role", "canonicalHash", "sourceReference"}, .fields = {{"documentID", 0}, {"role", 40}, {"canonicalHash", 0}, {"sourceReference", 0}}, .closed = true},
        /* 42 */ {.typeMask = 64, .required = {"backupRecordID", "sourceDocument", "sourceHash", "storageReference", "diagnosticReference"}, .fields = {{"backupRecordID", 0}, {"sourceDocument", 41}, {"sourceHash", 0}, {"storageReference", 0}, {"diagnosticReference", 7}}, .closed = true},
        /* 43 */ {.typeMask = 16, .choices = {Json("SUCCEEDED"), Json("FAILED"), Json("SKIPPED")}},
        /* 44 */ {.typeMask = 16, .choices = {Json("NO_ACTION"), Json("TARGET_RESOLUTION_REQUIRED"), Json("APPLY_CORRECTION"), Json("FALLBACK_REQUIRED"), Json("CONTAINMENT_ACTIVE"), Json("EXTERNAL_ESCALATION_REQUIRED"), Json("TERMINAL_NO_RECOVERY")}},
        /* 45 */ {.typeMask = 64, .required = {"decisionID", "fromCategory", "toCategory", "reason", "diagnosticReference"}, .fields = {{"decisionID", 0}, {"fromCategory", 44}, {"toCategory", 44}, {"reason", 0}, {"diagnosticReference", 7}}, .closed = true},
        /* 46 */ {.typeMask = 64, .required = {"backupResultID", "status", "backupRecord", "diagnosticReference"}, .fields = {{"backupResultID", 0}, {"status", 43}, {"backupRecord", 42}, {"escalationDecision", 45}, {"diagnosticReference", 7}}, .closed = true},
        /* 47 */ {.typeMask = 16, .exact = Json("ash-model-1.1.0-aps-2.0.0-dev.1")},
        /* 48 */ {.typeMask = 32, .item = 24, .minItems = 16, .maxItems = 16, .exact = Json::parse(R"AE([[0,0,0,0,0,0,0,0,0],[0,0,0,0,1,1,1,0,1],[0,0,1,1,0,0,1,0,1],[0,0,1,1,1,1,0,0,0],[0,1,0,1,0,1,0,0,1],[0,1,0,1,1,0,1,0,0],[0,1,1,0,0,1,1,0,0],[0,1,1,0,1,0,0,0,1],[1,0,0,1,0,1,1,0,0],[1,0,0,1,1,0,0,0,1],[1,0,1,0,0,1,0,0,1],[1,0,1,0,1,0,1,0,0],[1,1,0,0,0,0,1,0,1],[1,1,0,0,1,1,0,0,0],[1,1,1,1,0,0,0,0,0],[1,1,1,1,1,1,1,0,1]])AE")},
        /* 49 */ {.typeMask = 16, .exact = Json("specs/ash_baseline/canonical_codeword_set_binding.md")},
        /* 50 */ {.typeMask = 16, .exact = Json("75e5d01a2a6909c36295a08733c2a89feb6dfd76944a75e3ec70fdbd20c6de65")},
        /* 51 */ {.typeMask = 64, .required = {"codewordSetID", "codewords", "sourceReference", "canonicalHash"}, .fields = {{"codewordSetID", 47}, {"codewords", 48}, {"sourceReference", 49}, {"canonicalHash", 50}}, .closed = true},
        /* 52 */ {.typeMask = 32, .item = 23, .minItems = 9, .maxItems = 9, .choices = {Json::parse(R"AE([0,0,0,0,0,0,0,0,0])AE"), Json::parse(R"AE([0,0,0,0,1,1,1,0,1])AE"), Json::parse(R"AE([0,0,1,1,0,0,1,0,1])AE"), Json::parse(R"AE([0,0,1,1,1,1,0,0,0])AE"), Json::parse(R"AE([0,1,0,1,0,1,0,0,1])AE"), Json::parse(R"AE([0,1,0,1,1,0,1,0,0])AE"), Json::parse(R"AE([0,1,1,0,0,1,1,0,0])AE"), Json::parse(R"AE([0,1,1,0,1,0,0,0,1])AE"), Json::parse(R"AE([1,0,0,1,0,1,1,0,0])AE"), Json::parse(R"AE([1,0,0,1,1,0,0,0,1])AE"), Json::parse(R"AE([1,0,1,0,0,1,0,0,1])AE"), Json::parse(R"AE([1,0,1,0,1,0,1,0,0])AE"), Json::parse(R"AE([1,1,0,0,0,0,1,0,1])AE"), Json::parse(R"AE([1,1,0,0,1,1,0,0,0])AE"), Json::parse(R"AE([1,1,1,1,0,0,0,0,0])AE"), Json::parse(R"AE([1,1,1,1,1,1,1,0,1])AE")}},
        /* 53 */ {.typeMask = 64, .required = {"transformationID", "inputState", "codeword", "outputState", "diagnosticReference"}, .fields = {{"transformationID", 0}, {"inputState", 26}, {"codeword", 52}, {"outputState", 26}, {"diagnosticReference", 7}}, .closed = true},
        /* 54 */ {.typeMask = 32, .item = 0, .minItems = 0},
        /* 55 */ {.typeMask = 64, .required = {"containmentDecisionID", "boundary", "allowedOperations", "restrictedOperations", "diagnosticReference"}, .fields = {{"containmentDecisionID", 0}, {"boundary", 19}, {"allowedOperations", 54}, {"restrictedOperations", 36}, {"diagnosticReference", 7}}, .closed = true},
        /* 56 */ {.typeMask = 2},
        /* 57 */ {.typeMask = 64, .required = {"desiredSystemIntentID", "documentReference", "partialIntent", "diagnosticReference"}, .fields = {{"desiredSystemIntentID", 0}, {"documentReference", 41}, {"partialIntent", 56}, {"diagnosticReference", 7}}, .closed = true},
        /* 58 */ {.typeMask = 64, .required = {"desiredStateID", "desiredSystemIntent", "evidenceOnly"}, .fields = {{"desiredStateID", 0}, {"desiredSystemIntent", 57}, {"evidenceOnly", 56}}, .closed = true},
        /* 59 */ {.typeMask = 32, .item = 37, .minItems = 1},
        /* 60 */ {.typeMask = 64, .required = {"chainID", "rootDiagnosticID", "diagnostics"}, .fields = {{"chainID", 0}, {"rootDiagnosticID", 0}, {"diagnostics", 59}}, .closed = true},
        /* 61 */ {.typeMask = 16, .pattern = Pattern::Pointer},
        /* 62 */ {.typeMask = 64, .required = {"pointer", "tokens", "pointsToMissing", "pointsToNull"}, .fields = {{"pointer", 61}, {"tokens", 54}, {"pointsToMissing", 56}, {"pointsToNull", 56}}, .closed = true},
        /* 63 */ {.typeMask = 16, .choices = {Json("MISSING"), Json("ADDED"), Json("REMOVED"), Json("REPLACED"), Json("TYPE_CHANGED"), Json("ARRAY_CHANGED")}},
        /* 64 */ {.typeMask = 64, .required = {"differenceID", "path", "differenceKind", "observedDocument", "desiredDocument", "diagnosticReference"}, .fields = {{"differenceID", 0}, {"path", 62}, {"differenceKind", 63}, {"observedDocument", 41}, {"desiredDocument", 41}, {"diagnosticReference", 7}}, .closed = true},
        /* 65 */ {.typeMask = 32, .item = 64, .minItems = 1},
        /* 66 */ {.typeMask = 64, .required = {"driftEventID", "surfaceDifferences", "evidenceOnly", "diagnosticReference"}, .fields = {{"driftEventID", 0}, {"surfaceDifferences", 65}, {"evidenceOnly", 56}, {"diagnosticReference", 7}}, .closed = true},
        /* 67 */ {.typeMask = 16, .choices = {Json("NO_ACTION"), Json("MUTATION_REQUIRED"), Json("ESCALATION_REQUIRED"), Json("TERMINAL"), Json("TARGET_RESOLUTION_REQUIRED")}},
        /* 68 */ {.typeMask = 16, .choices = {Json("STABLE"), Json("UNSTABLE"), Json("CORRECTABLE"), Json("DEGRADED"), Json("CONTAINED"), Json("FAILED"), Json("SAFE_HALT")}},
        /* 69 */ {.typeMask = 16, .choices = {Json("NORMALIZE_JSON"), Json("APPLY_CORRECTION"), Json("SELECT_FALLBACK"), Json("ENTER_CONTAINMENT"), Json("ENTER_SAFE_HALT"), Json("ROLLBACK"), Json("VERIFY"), Json("ESCALATE")}},
        /* 70 */ {.typeMask = 16, .choices = {Json("test"), Json("add"), Json("replace"), Json("remove")}},
        /* 71 */ {},
        /* 72 */ {.typeMask = 64, .required = {"operationID", "op", "path", "preconditionHash", "diagnosticReference"}, .fields = {{"operationID", 0}, {"op", 70}, {"path", 62}, {"value", 71}, {"preconditionHash", 0}, {"diagnosticReference", 7}}, .closed = true},
        /* 73 */ {.typeMask = 32, .item = 72, .minItems = 0},
        /* 74 */ {.typeMask = 64, .required = {"stepID", "stepType", "description", "jsonMutationOperations", "diagnosticReference"}, .fields = {{"stepID", 0}, {"stepType", 69}, {"description", 0}, {"jsonMutationOperations", 73}, {"diagnosticReference", 7}}, .closed = true},
        /* 75 */ {.typeMask = 32, .item = 74, .minItems = 0},
        /* 76 */ {.exact = Json("STABLE")},
        /* 77 */ {.fields = {{"stateClass", 76}}},
        /* 78 */ {.exact = Json("NO_ACTION")},
        /* 79 */ {.fields = {{"recoveryCategory", 78}}},
        /* 80 */ {.condition = 77, .whenTrue = 79},
        /* 81 */ {.exact = Json("UNSTABLE")},
        /* 82 */ {.fields = {{"stateClass", 81}}},
        /* 83 */ {.exact = Json("TARGET_RESOLUTION_REQUIRED")},
        /* 84 */ {.fields = {{"recoveryCategory", 83}}},
        /* 85 */ {.condition = 82, .whenTrue = 84},
        /* 86 */ {.exact = Json("CORRECTABLE")},
        /* 87 */ {.fields = {{"stateClass", 86}}},
        /* 88 */ {.exact = Json("APPLY_CORRECTION")},
        /* 89 */ {.fields = {{"recoveryCategory", 88}}},
        /* 90 */ {.condition = 87, .whenTrue = 89},
        /* 91 */ {.exact = Json("DEGRADED")},
        /* 92 */ {.fields = {{"stateClass", 91}}},
        /* 93 */ {.exact = Json("FALLBACK_REQUIRED")},
        /* 94 */ {.fields = {{"recoveryCategory", 93}}},
        /* 95 */ {.condition = 92, .whenTrue = 94},
        /* 96 */ {.exact = Json("CONTAINED")},
        /* 97 */ {.fields = {{"stateClass", 96}}},
        /* 98 */ {.exact = Json("CONTAINMENT_ACTIVE")},
        /* 99 */ {.fields = {{"recoveryCategory", 98}}},
        /* 100 */ {.condition = 97, .whenTrue = 99},
        /* 101 */ {.exact = Json("FAILED")},
        /* 102 */ {.fields = {{"stateClass", 101}}},
        /* 103 */ {.exact = Json("EXTERNAL_ESCALATION_REQUIRED")},
        /* 104 */ {.fields = {{"recoveryCategory", 103}}},
        /* 105 */ {.condition = 102, .whenTrue = 104},
        /* 106 */ {.exact = Json("SAFE_HALT")},
        /* 107 */ {.fields = {{"stateClass", 106}}},
        /* 108 */ {.exact = Json("TERMINAL_NO_RECOVERY")},
        /* 109 */ {.fields = {{"recoveryCategory", 108}}},
        /* 110 */ {.condition = 107, .whenTrue = 109},
        /* 111 */ {.maxItems = 0},
        /* 112 */ {.exact = Json(false)},
        /* 113 */ {.fields = {{"recoverySteps", 111}, {"requiresBackup", 112}, {"planDisposition", 78}}},
        /* 114 */ {.condition = 77, .whenTrue = 113},
        /* 115 */ {.fields = {{"recoverySteps", 111}, {"requiresBackup", 112}, {"planDisposition", 83}}},
        /* 116 */ {.condition = 82, .whenTrue = 115},
        /* 117 */ {.exact = Json("ESCALATION_REQUIRED")},
        /* 118 */ {.fields = {{"recoverySteps", 111}, {"requiresBackup", 112}, {"planDisposition", 117}}},
        /* 119 */ {.condition = 102, .whenTrue = 118},
        /* 120 */ {.exact = Json("TERMINAL")},
        /* 121 */ {.fields = {{"recoverySteps", 111}, {"requiresBackup", 112}, {"planDisposition", 120}}},
        /* 122 */ {.condition = 107, .whenTrue = 121},
        /* 123 */ {.typeMask = 64, .required = {"recoveryPlanID", "planDisposition", "diagnosticReference", "stateClass", "recoveryCategory", "requiresPolicyGate", "requiresBackup", "recoverySteps", "planHash", "createdAt"}, .fields = {{"recoveryPlanID", 0}, {"planDisposition", 67}, {"diagnosticReference", 7}, {"stateClass", 68}, {"recoveryCategory", 44}, {"requiresPolicyGate", 56}, {"requiresBackup", 56}, {"recoverySteps", 75}, {"planHash", 0}, {"createdAt", 0}}, .closed = true, .allOf = {80, 85, 90, 95, 100, 105, 110, 114, 116, 119, 122}},
        /* 124 */ {.typeMask = 64, .required = {"verificationPlanID", "checks", "expectedSemanticState", "generatedBeforeMutation", "diagnosticReference"}, .fields = {{"verificationPlanID", 0}, {"checks", 20}, {"expectedSemanticState", 26}, {"generatedBeforeMutation", 56}, {"diagnosticReference", 7}}, .closed = true},
        /* 125 */ {.typeMask = 64, .required = {"dryRunResultID", "wouldMutate", "recoveryPlan", "verificationPlan", "diagnosticChain"}, .fields = {{"dryRunResultID", 0}, {"wouldMutate", 56}, {"recoveryPlan", 123}, {"verificationPlan", 124}, {"diagnosticChain", 60}}, .closed = true},
        /* 126 */ {.typeMask = 64, .required = {"encodedStateID", "encoding", "ashState", "evidenceOnly"}, .fields = {{"encodedStateID", 0}, {"encoding", 0}, {"ashState", 26}, {"evidenceOnly", 56}}, .closed = true},
        /* 127 */ {.typeMask = 16, .choices = {Json("ALLOW"), Json("BLOCK"), Json("ESCALATE")}},
        /* 128 */ {.typeMask = 64, .required = {"policyDecisionID", "decision", "policyBundleID", "reasons", "diagnosticReference"}, .fields = {{"policyDecisionID", 0}, {"decision", 127}, {"policyBundleID", 0}, {"reasons", 36}, {"diagnosticReference", 7}}, .closed = true},
        /* 129 */ {.typeMask = 64, .required = {"executionContextID", "recoveryPlanID", "policyDecision", "backupResult", "verificationPlan", "diagnosticReference"}, .fields = {{"executionContextID", 0}, {"recoveryPlanID", 0}, {"policyDecision", 128}, {"backupResult", 46}, {"verificationPlan", 124}, {"diagnosticReference", 7}}, .closed = true},
        /* 130 */ {.typeMask = 16, .choices = {Json("SUCCEEDED"), Json("FAILED"), Json("SKIPPED"), Json("BLOCKED")}},
        /* 131 */ {.typeMask = 64, .required = {"executionStepResultID", "stepID", "status", "observedHashAfterStep", "diagnosticReference"}, .fields = {{"executionStepResultID", 0}, {"stepID", 0}, {"status", 130}, {"observedHashAfterStep", 0}, {"diagnosticReference", 7}}, .closed = true},
        /* 132 */ {.typeMask = 16, .choices = {Json("FALLBACK-STATE-001"), Json("FALLBACK-STATE-002"), Json("FALLBACK-STATE-999")}},
        /* 133 */ {.typeMask = 16, .choices = {Json("RECOVERED_VIA_FALLBACK_REPLACEMENT"), Json("ESCALATE_TO_CONTAINMENT")}},
        /* 134 */ {.typeMask = 17, .choices = {Json(nullptr), Json("STABLE"), Json("UNSTABLE"), Json("CORRECTABLE"), Json("DEGRADED"), Json("CONTAINED"), Json("FAILED"), Json("SAFE_HALT")}},
        /* 135 */ {.exact = Json("RECOVERED_VIA_FALLBACK_REPLACEMENT")},
        /* 136 */ {.fields = {{"status", 135}}},
        /* 137 */ {.choices = {Json("FALLBACK-STATE-001"), Json("FALLBACK-STATE-002")}},
        /* 138 */ {.choices = {Json("STABLE"), Json("CORRECTABLE"), Json("UNSTABLE")}},
        /* 139 */ {.fields = {{"selectedCandidateID", 22}, {"registryReference", 137}, {"reassessment", 138}}},
        /* 140 */ {.fields = {{"selectedCandidateID", 16}}},
        /* 141 */ {.typeMask = 64, .required = {"fallbackDecisionID", "registryReference", "selectedCandidateID", "status", "diagnosticReference", "reassessment"}, .fields = {{"fallbackDecisionID", 0}, {"registryReference", 132}, {"selectedCandidateID", 1}, {"status", 133}, {"diagnosticReference", 7}, {"reassessment", 134}}, .closed = true, .condition = 136, .whenTrue = 139, .whenFalse = 140},
        /* 142 */ {.typeMask = 32, .item = 7, .minItems = 1},
        /* 143 */ {.typeMask = 64, .required = {"planID", "planElements", "semanticInputs", "diagnosticReferences", "planHash"}, .fields = {{"planID", 0}, {"planElements", 20}, {"semanticInputs", 19}, {"diagnosticReferences", 142}, {"planHash", 0}}, .closed = true},
        /* 144 */ {.typeMask = 16, .choices = {Json("NO_ACTION"), Json("HEALED"), Json("BLOCKED"), Json("ESCALATED"), Json("SAFE_HALT")}},
        /* 145 */ {.typeMask = 64, .required = {"healResultID", "status", "recoveryPlan", "auditChain", "diagnosticChain"}, .fields = {{"healResultID", 0}, {"status", 144}, {"recoveryPlan", 123}, {"auditChain", 34}, {"diagnosticChain", 60}}, .closed = true},
        /* 146 */ {.typeMask = 64, .required = {"invariantID", "conformanceCategory", "sourceReference", "diagnosticRule"}, .fields = {{"invariantID", 0}, {"conformanceCategory", 0}, {"sourceReference", 0}, {"diagnosticRule", 5}}, .closed = true},
        /* 147 */ {.typeMask = 16, .choices = {Json("LEXICOGRAPHIC_UTF8")}},
        /* 148 */ {.typeMask = 16, .choices = {Json("PRESERVE_INPUT_ORDER")}},
        /* 149 */ {.typeMask = 16, .choices = {Json("JSON_NUMBER_CANONICAL")}},
        /* 150 */ {.typeMask = 16, .choices = {Json("SHA-256")}},
        /* 151 */ {.typeMask = 64, .required = {"ruleID", "objectKeyOrdering", "arrayOrdering", "numberEncoding", "hashAlgorithm"}, .fields = {{"ruleID", 0}, {"objectKeyOrdering", 147}, {"arrayOrdering", 148}, {"numberEncoding", 149}, {"hashAlgorithm", 150}}, .closed = true},
        /* 152 */ {.typeMask = 16, .choices = {Json("b0"), Json("b1"), Json("b2"), Json("b3"), Json("b4"), Json("b5"), Json("b6"), Json("b7"), Json("b8")}},
        /* 153 */ {.typeMask = 32, .item = 23, .minItems = 2},
        /* 154 */ {.typeMask = 64, .required = {"ambiguityID", "dimensionID", "candidateValues", "evidence", "blockingRule", "diagnosticReference"}, .fields = {{"ambiguityID", 0}, {"dimensionID", 152}, {"candidateValues", 153}, {"evidence", 20}, {"blockingRule", 5}, {"diagnosticReference", 7}}, .closed = true},
        /* 155 */ {.typeMask = 16, .choices = {Json("MAPPED"), Json("AMBIGUOUS"), Json("BLOCKED"), Json("FAILED")}},
        /* 156 */ {.typeMask = 32, .item = 62, .minItems = 1},
        /* 157 */ {.typeMask = 64, .required = {"dimensionID", "sourcePointers", "mappingRule", "evidence", "diagnosticReference"}, .fields = {{"dimensionID", 152}, {"sourcePointers", 156}, {"mappingRule", 0}, {"evidence", 20}, {"diagnosticReference", 7}}, .closed = true},
        /* 158 */ {.exact = Json("b0")},
        /* 159 */ {.fields = {{"dimensionID", 158}}},
        /* 160 */ {.exact = Json("b1")},
        /* 161 */ {.fields = {{"dimensionID", 160}}},
        /* 162 */ {.exact = Json("b2")},
        /* 163 */ {.fields = {{"dimensionID", 162}}},
        /* 164 */ {.exact = Json("b3")},
        /* 165 */ {.fields = {{"dimensionID", 164}}},
        /* 166 */ {.exact = Json("b4")},
        /* 167 */ {.fields = {{"dimensionID", 166}}},
        /* 168 */ {.exact = Json("b5")},
        /* 169 */ {.fields = {{"dimensionID", 168}}},
        /* 170 */ {.exact = Json("b6")},
        /* 171 */ {.fields = {{"dimensionID", 170}}},
        /* 172 */ {.exact = Json("b7")},
        /* 173 */ {.fields = {{"dimensionID", 172}}},
        /* 174 */ {.exact = Json("b8")},
        /* 175 */ {.fields = {{"dimensionID", 174}}},
        /* 176 */ {.positions = {159, 161, 163, 165, 167, 169, 171, 173, 175}},
        /* 177 */ {.typeMask = 32, .item = 157, .minItems = 9, .maxItems = 9, .allOf = {176}},
        /* 178 */ {.typeMask = 32, .item = 154, .minItems = 0},
        /* 179 */ {.exact = Json("AMBIGUOUS")},
        /* 180 */ {.fields = {{"status", 179}}},
        /* 181 */ {.minItems = 1},
        /* 182 */ {.fields = {{"ambiguities", 181}}},
        /* 183 */ {.condition = 180, .whenTrue = 182},
        /* 184 */ {.exact = Json("MAPPED")},
        /* 185 */ {.fields = {{"status", 184}}},
        /* 186 */ {.required = {"projectedState"}, .fields = {{"ambiguities", 111}}},
        /* 187 */ {.required = {"projectedState"}},
        /* 188 */ {.excluded = 187},
        /* 189 */ {.typeMask = 64, .required = {"mappingResultID", "status", "dimensionBindings", "ambiguities", "diagnosticReferences"}, .fields = {{"mappingResultID", 0}, {"status", 155}, {"projectedState", 26}, {"dimensionBindings", 177}, {"ambiguities", 178}, {"diagnosticReferences", 142}}, .closed = true, .allOf = {183}, .condition = 185, .whenTrue = 186, .whenFalse = 188},
        /* 190 */ {.typeMask = 64, .required = {"moduleManifestID", "aeostaraVersion", "modules", "diagnosticReference"}, .fields = {{"moduleManifestID", 0}, {"aeostaraVersion", 0}, {"modules", 20}, {"diagnosticReference", 7}}, .closed = true},
        /* 191 */ {.typeMask = 32, .item = 64, .minItems = 0},
        /* 192 */ {.typeMask = 64, .required = {"observedSystemStateID", "documentReference", "surfaceDifferences", "diagnosticReference"}, .fields = {{"observedSystemStateID", 0}, {"documentReference", 41}, {"surfaceDifferences", 191}, {"diagnosticReference", 7}}, .closed = true},
        /* 193 */ {.typeMask = 64, .required = {"observedStateID", "observedSystemState", "evidenceOnly"}, .fields = {{"observedStateID", 0}, {"observedSystemState", 192}, {"evidenceOnly", 56}}, .closed = true},
        /* 194 */ {.typeMask = 64, .required = {"policyBundleID", "sourceReferences", "rules", "bundleHash"}, .fields = {{"policyBundleID", 0}, {"sourceReferences", 36}, {"rules", 20}, {"bundleHash", 0}}, .closed = true},
        /* 195 */ {.typeMask = 16, .choices = {Json("SUCCEEDED"), Json("BLOCKED"), Json("FAILED"), Json("ESCALATED"), Json("NO_ACTION")}},
        /* 196 */ {.typeMask = 64, .required = {"outcomeID", "status", "recoveryCategory", "diagnosticReference"}, .fields = {{"outcomeID", 0}, {"status", 195}, {"recoveryCategory", 44}, {"escalationDecision", 45}, {"diagnosticReference", 7}}, .closed = true},
        /* 197 */ {.typeMask = 64, .required = {"repairActionID", "recoveryStep", "actuatorParameters"}, .fields = {{"repairActionID", 0}, {"recoveryStep", 74}, {"actuatorParameters", 19}}, .closed = true},
        /* 198 */ {.typeMask = 32, .item = 197, .minItems = 0},
        /* 199 */ {.typeMask = 64, .required = {"repairPlanID", "recoveryPlan", "repairActions"}, .fields = {{"repairPlanID", 0}, {"recoveryPlan", 123}, {"repairActions", 198}}, .closed = true},
        /* 200 */ {.typeMask = 64, .required = {"rollbackPlanID", "backupRecordID", "triggerVerificationResultID", "diagnosticReference"}, .fields = {{"rollbackPlanID", 0}, {"backupRecordID", 0}, {"triggerVerificationResultID", 0}, {"diagnosticReference", 7}}, .closed = true},
        /* 201 */ {.typeMask = 16, .choices = {Json("SUCCEEDED"), Json("FAILED"), Json("NOT_REQUIRED")}},
        /* 202 */ {.typeMask = 64, .required = {"rollbackResultID", "status", "backupRecordID", "restoredHash", "diagnosticReference"}, .fields = {{"rollbackResultID", 0}, {"status", 201}, {"backupRecordID", 0}, {"restoredHash", 0}, {"escalationDecision", 45}, {"diagnosticReference", 7}}, .closed = true},
        /* 203 */ {.typeMask = 2, .exact = Json(true)},
        /* 204 */ {.typeMask = 64, .required = {"safeHaltDecisionID", "terminal", "blockedTransitions", "diagnosticReference"}, .fields = {{"safeHaltDecisionID", 0}, {"terminal", 203}, {"blockedTransitions", 36}, {"diagnosticReference", 7}}, .closed = true},
        /* 205 */ {.typeMask = 32, .item = 157, .minItems = 9, .maxItems = 9},
        /* 206 */ {.typeMask = 64, .required = {"projectionSpecID", "dimensions", "version", "sourceReferences"}, .fields = {{"projectionSpecID", 0}, {"dimensions", 205}, {"version", 0}, {"sourceReferences", 36}}, .closed = true},
        /* 207 */ {.typeMask = 16, .nonempty = true},
        /* 208 */ {.fields = {{"admissibilityStatus", 9}}},
        /* 209 */ {.typeMask = 64, .required = {"stateValidityDiagnosticID", "diagnosticEnvelope", "admissibilityStatus", "rawCandidateReference", "inputStatus", "stateReference", "orbitReference"}, .fields = {{"stateValidityDiagnosticID", 0}, {"diagnosticEnvelope", 37}, {"admissibilityStatus", 2}, {"rawCandidateReference", 207}, {"inputStatus", 8}, {"stateReference", 1}, {"orbitReference", 1}}, .closed = true, .condition = 208, .whenTrue = 14, .whenFalse = 17},
        /* 210 */ {.typeMask = 64, .required = {"node_id", "path", "depth", "generation_ordinal", "global_ordinal", "parent_path", "is_leaf"}},
        /* 211 */ {.typeMask = 32, .item = 210, .minItems = 1},
        /* 212 */ {.typeMask = 64, .required = {"from", "to"}},
        /* 213 */ {.typeMask = 32, .item = 212, .minItems = 0},
        /* 214 */ {.typeMask = 8, .minimum = 0},
        /* 215 */ {.choices = {Json("aps-structural-2.0"), Json("ash-model-1.1.0")}},
        /* 216 */ {.typeMask = 8, .minimum = 1},
        /* 217 */ {.typeMask = 64, .required = {"depth", "profile", "leafCount", "totalNodes", "leaves"}, .fields = {{"depth", 214}, {"profile", 215}, {"leafCount", 216}, {"totalNodes", 216}, {"leaves", 36}}},
        /* 218 */ {.maxItems = 1},
        /* 219 */ {.fields = {{"nodes", 218}}},
        /* 220 */ {.exact = Json(0)},
        /* 221 */ {.fields = {{"depth", 220}}},
        /* 222 */ {.fields = {{"edges", 111}, {"lineage", 221}}},
        /* 223 */ {.minimum = 1},
        /* 224 */ {.fields = {{"depth", 223}}},
        /* 225 */ {.fields = {{"edges", 181}, {"lineage", 224}}},
        /* 226 */ {.typeMask = 64, .required = {"topologyID", "rootState", "nodes", "edges", "lineage", "diagnosticReferences"}, .fields = {{"topologyID", 0}, {"rootState", 26}, {"nodes", 211}, {"edges", 213}, {"lineage", 217}, {"diagnosticReferences", 142}}, .closed = true, .condition = 219, .whenTrue = 222, .whenFalse = 225},
        /* 227 */ {.typeMask = 16, .pattern = Pattern::Transition},
        /* 228 */ {.typeMask = 16, .pattern = Pattern::Codeword},
        /* 229 */ {.typeMask = 64, .required = {"transitionID", "codewordReference", "preconditions", "diagnosticRules"}, .fields = {{"transitionID", 227}, {"codewordReference", 228}, {"preconditions", 36}, {"diagnosticRules", 6}}, .closed = true},
        /* 230 */ {.typeMask = 64, .required = {"resultID", "transitionID", "inputState", "outputState", "diagnosticReference"}, .fields = {{"resultID", 0}, {"transitionID", 227}, {"inputState", 26}, {"outputState", 26}, {"diagnosticReference", 7}}, .closed = true},
        /* 231 */ {.typeMask = 16, .choices = {Json("PASSED"), Json("FAILED"), Json("BLOCKED")}},
        /* 232 */ {.typeMask = 64, .required = {"verificationResultID", "verificationPlanID", "status", "expectedSemanticState", "actualSemanticState", "diagnosticReference"}, .fields = {{"verificationResultID", 0}, {"verificationPlanID", 0}, {"status", 231}, {"expectedSemanticState", 26}, {"actualSemanticState", 26}, {"diagnosticReference", 7}}, .closed = true},
        /* 233 */ {.typeMask = 16, .pattern = Pattern::Nonblank},
        /* 234 */ {.exact = Json("1")},
        /* 235 */ {.exact = Json::parse(R"AE({"aps":"2.0"})AE")},
        /* 236 */ {.exact = Json("block")},
        /* 237 */ {.exact = Json("restrict")},
        /* 238 */ {.exact = Json("terminal")},
        /* 239 */ {.typeMask = 32, .item = 12, .minItems = 1, .uniqueItems = true},
        /* 240 */ {.anyOf = {12, 16}},
        /* 241 */ {.exact = Json("FALLBACK-STATE-001")},
        /* 242 */ {.typeMask = 64, .required = {"state", "evidence", "configured_rank"}, .fields = {{"state", 12}, {"evidence", 233}, {"configured_rank", 214}}, .closed = true},
        /* 243 */ {.typeMask = 32, .item = 242, .uniqueItems = true},
        /* 244 */ {.typeMask = 64, .required = {"policy_id", "candidates"}, .fields = {{"policy_id", 241}, {"candidates", 243}}, .closed = true},
        /* 245 */ {.exact = Json("FALLBACK-STATE-002")},
        /* 246 */ {.typeMask = 64, .required = {"state", "evidence", "verification_sequence"}, .fields = {{"state", 12}, {"evidence", 233}, {"verification_sequence", 214}}, .closed = true},
        /* 247 */ {.typeMask = 32, .item = 246, .uniqueItems = true},
        /* 248 */ {.typeMask = 64, .required = {"policy_id", "candidates"}, .fields = {{"policy_id", 245}, {"candidates", 247}}, .closed = true},
        /* 249 */ {.exact = Json("FALLBACK-STATE-999")},
        /* 250 */ {.typeMask = 32, .maxItems = 0},
        /* 251 */ {.typeMask = 64, .required = {"policy_id", "candidates"}, .fields = {{"policy_id", 249}, {"candidates", 250}}, .closed = true},
        /* 252 */ {.oneOf = {244, 248, 251}},
        /* 253 */ {.typeMask = 64, .required = {"context_id", "context_version", "registry_versions", "propagation_risk_policy", "containment_policy", "halt_policy", "allowed_stable_states", "preferred_state", "fallback_policy_instance"}, .fields = {{"context_id", 233}, {"context_version", 234}, {"registry_versions", 235}, {"propagation_risk_policy", 236}, {"containment_policy", 237}, {"halt_policy", 238}, {"allowed_stable_states", 239}, {"preferred_state", 240}, {"fallback_policy_instance", 252}}, .closed = true},
        /* 254 */ {.choices = {Json("WELL_FORMED"), Json("MALFORMED")}},
        /* 255 */ {.choices = {Json("WELL_FORMED_REALM"), Json("MALFORMED_INPUT")}},
        /* 256 */ {.typeMask = 8, .minimum = 0, .maximum = 511},
        /* 257 */ {.typeMask = 64, .required = {"bits", "state_signature", "realm_index", "realm_id", "orbit_id"}, .fields = {{"bits", 24}, {"state_signature", 12}, {"realm_index", 256}, {"realm_id", 22}, {"orbit_id", 13}}, .closed = true},
        /* 258 */ {.anyOf = {257, 16}},
        /* 259 */ {.choices = {Json(nullptr), Json("STABLE"), Json("UNSTABLE"), Json("CORRECTABLE"), Json("DEGRADED"), Json("CONTAINED"), Json("FAILED"), Json("SAFE_HALT")}},
        /* 260 */ {.choices = {Json(nullptr), Json("NO_ACTION"), Json("TARGET_RESOLUTION_REQUIRED"), Json("APPLY_CORRECTION"), Json("FALLBACK_REQUIRED"), Json("CONTAINMENT_ACTIVE"), Json("EXTERNAL_ESCALATION_REQUIRED"), Json("TERMINAL_NO_RECOVERY")}},
        /* 261 */ {.typeMask = 32, .item = 12, .uniqueItems = true},
        /* 262 */ {.anyOf = {228, 16}},
        /* 263 */ {.anyOf = {233, 16}},
        /* 264 */ {.anyOf = {25, 16}},
        /* 265 */ {.choices = {Json("CONTAINED"), Json("FAILED"), Json("NORMAL"), Json("SAFE_HALT")}},
        /* 266 */ {.anyOf = {265, 16}},
        /* 267 */ {.exact = Json(nullptr)},
        /* 268 */ {.fields = {{"state_class", 267}}},
        /* 269 */ {.exact = Json(true)},
        /* 270 */ {.fields = {{"category", 267}, {"assessment_blocked", 269}}},
        /* 271 */ {.condition = 268, .whenTrue = 270},
        /* 272 */ {.fields = {{"state_class", 76}}},
        /* 273 */ {.fields = {{"category", 78}, {"assessment_blocked", 112}}},
        /* 274 */ {.condition = 272, .whenTrue = 273},
        /* 275 */ {.fields = {{"state_class", 81}}},
        /* 276 */ {.fields = {{"category", 83}, {"assessment_blocked", 112}}},
        /* 277 */ {.condition = 275, .whenTrue = 276},
        /* 278 */ {.fields = {{"state_class", 86}}},
        /* 279 */ {.fields = {{"category", 88}, {"assessment_blocked", 112}}},
        /* 280 */ {.condition = 278, .whenTrue = 279},
        /* 281 */ {.fields = {{"state_class", 91}}},
        /* 282 */ {.fields = {{"category", 93}, {"assessment_blocked", 112}}},
        /* 283 */ {.condition = 281, .whenTrue = 282},
        /* 284 */ {.fields = {{"state_class", 96}}},
        /* 285 */ {.fields = {{"category", 98}, {"assessment_blocked", 112}}},
        /* 286 */ {.condition = 284, .whenTrue = 285},
        /* 287 */ {.fields = {{"state_class", 101}}},
        /* 288 */ {.fields = {{"category", 103}, {"assessment_blocked", 112}}},
        /* 289 */ {.condition = 287, .whenTrue = 288},
        /* 290 */ {.fields = {{"state_class", 106}}},
        /* 291 */ {.fields = {{"category", 108}, {"assessment_blocked", 112}}},
        /* 292 */ {.condition = 290, .whenTrue = 291},
        /* 293 */ {.fields = {{"input_status", 15}}},
        /* 294 */ {.exact = Json("MALFORMED_INPUT")},
        /* 295 */ {.fields = {{"status", 294}, {"state", 16}, {"state_class", 16}}},
        /* 296 */ {.fields = {{"status", 9}, {"state", 19}}},
        /* 297 */ {.condition = 293, .whenTrue = 295, .whenFalse = 296},
        /* 298 */ {.fields = {{"selected_target", 0}, {"codeword_id", 0}, {"delta", 0}}},
        /* 299 */ {.fields = {{"selected_target", 16}, {"codeword_id", 16}, {"delta", 16}}},
        /* 300 */ {.condition = 278, .whenTrue = 298, .whenFalse = 299},
        /* 301 */ {.fields = {{"assessment_blocked", 269}}},
        /* 302 */ {.fields = {{"operational_context_id", 16}, {"context_digest", 16}, {"runtime_mode", 16}}},
        /* 303 */ {.fields = {{"operational_context_id", 233}, {"context_digest", 25}, {"runtime_mode", 265}}},
        /* 304 */ {.condition = 301, .whenTrue = 302, .whenFalse = 303},
        /* 305 */ {.typeMask = 64, .required = {"input_status", "status", "state", "assessment_blocked", "state_class", "category", "candidate_targets", "selected_target", "codeword_id", "delta", "operational_context_id", "context_digest", "runtime_mode"}, .fields = {{"input_status", 254}, {"status", 255}, {"state", 258}, {"assessment_blocked", 56}, {"state_class", 259}, {"category", 260}, {"candidate_targets", 261}, {"selected_target", 240}, {"codeword_id", 262}, {"delta", 240}, {"operational_context_id", 263}, {"context_digest", 264}, {"runtime_mode", 266}}, .closed = true, .allOf = {271, 274, 277, 280, 283, 286, 289, 292, 297, 300, 304}},
    };
    return values[index];
}
constexpr std::array<std::size_t, contractCount> roots{18, 21, 29, 26, 34, 32, 39, 42, 46, 51, 53, 55, 58, 57, 60, 37, 7, 66, 125, 126, 45, 129, 131, 141, 143, 145, 146, 151, 41, 72, 62, 154, 189, 190, 193, 192, 194, 128, 28, 44, 196, 123, 74, 197, 199, 200, 202, 5, 204, 157, 206, 209, 64, 68, 226, 229, 230, 124, 232, 253, 305};
constexpr std::array<std::string_view, contractCount> names{"AdmissibilityResult", "ArtifactEmissionPlan", "AshSemanticState", "AshState", "AuditChain", "AuditEvent", "AxiomDiagnostic", "BackupRecord", "BackupResult", "CanonicalCodewordSet", "CodewordTransformation", "ContainmentDecision", "DesiredState", "DesiredSystemIntent", "DiagnosticChain", "DiagnosticEnvelope", "DiagnosticReference", "DriftEvent", "DryRunResult", "EncodedState", "EscalationDecision", "ExecutionContext", "ExecutionStepResult", "FallbackDecision", "GenerationPlan", "HealResult", "Invariant", "JsonCanonicalizationRule", "JsonDocumentReference", "JsonMutationOperation", "JsonPointer", "MappingAmbiguity", "MappingResult", "ModuleManifest", "ObservedState", "ObservedSystemState", "PolicyBundle", "PolicyDecision", "RealmIdentity", "RecoveryCategory", "RecoveryOutcome", "RecoveryPlan", "RecoveryStep", "RepairAction", "RepairPlan", "RollbackPlan", "RollbackResult", "RuleReference", "SafeHaltDecision", "SemanticDimensionBinding", "SemanticProjectionSpec", "StateValidityDiagnostic", "SurfaceDifference", "SystemStateClass", "TopologyPlan", "TransitionDefinition", "TransitionResult", "VerificationPlan", "VerificationResult", "OperationalContext", "StateAssessment"};
// END generated tables

std::string token(std::string_view text) {
    std::string result;
    for (const char c : text) {
        if (c == '~') result += "~0";
        else if (c == '/') result += "~1";
        else result += c;
    }
    return result;
}
bool rule_pattern(std::string_view text) {
    if (!text.starts_with("ASH-")) return false;
    std::size_t position = 4;
    for (int segment = 0; segment < 2; ++segment) {
        const auto start = position;
        while (position < text.size() && text[position] >= 'A' && text[position] <= 'Z') ++position;
        if (position == start || position == text.size() || text[position++] != '-') return false;
    }
    if (text.size() - position != 3) return false;
    for (; position < text.size(); ++position) if (text[position] < '0' || text[position] > '9') return false;
    return true;
}
[[noreturn]] void violation(ContractKind kind, ContractViolation rule, const std::string& pointer, const char* message) {
    throw ContractError(kind, rule, pointer, message);
}

bool numbered(std::string_view text, std::string_view prefix, std::size_t width, unsigned limit) {
    if (!text.starts_with(prefix) || text.size() != prefix.size() + width) return false;
    unsigned n = 0;
    for (const char c : text.substr(prefix.size())) {
        if (c < '0' || c > '9') return false;
        n = n * 10 + static_cast<unsigned>(c - '0');
    }
    return n <= limit;
}

bool nonblank(std::string_view text) {
    // JSON has already been UTF-8 validated. Skip the Unicode whitespace scalars
    // recognized by the conformance profile's string checks.
    while (!text.empty()) {
        const unsigned char c = static_cast<unsigned char>(text.front());
        if (c == ' ' || (c >= 9 && c <= 13) || (c >= 28 && c <= 31)) {
            text.remove_prefix(1);
        } else if (text.starts_with("\xc2\x85") || text.starts_with("\xc2\xa0")) {
            text.remove_prefix(2);
        } else if (text.starts_with("\xe1\x9a\x80") || text.starts_with("\xe2\x80\xa8") ||
                   text.starts_with("\xe2\x80\xa9") || text.starts_with("\xe2\x80\xaf") ||
                   text.starts_with("\xe2\x81\x9f") || text.starts_with("\xe3\x80\x80") ||
                   (text.starts_with("\xe2\x80") && static_cast<unsigned char>(text[2]) >= 0x80 &&
                    static_cast<unsigned char>(text[2]) <= 0x8a)) {
            text.remove_prefix(3);
        } else return true;
    }
    return false;
}

bool matched(Pattern pattern, std::string_view text) {
    switch (pattern) {
    case Pattern::None: return true;
    case Pattern::Pointer: return text.empty() || text.front() == '/';
    case Pattern::Rule: return rule_pattern(text);
    case Pattern::Orbit: return numbered(text, "APS-ORBIT-", 2, 31);
    case Pattern::Codeword: return numbered(text, "APS-CW-", 2, 15);
    case Pattern::Transition: return numbered(text, "APS-TRANSITION-CW-", 2, 15);
    case Pattern::Realm: return numbered(text, "APS-REALM-", 3, 511);
    case Pattern::Digest: return text.size() == 64 && text.find_first_not_of("0123456789abcdef") == text.npos;
    case Pattern::Signature: return text.size() == 9 && text.find_first_not_of("01") == text.npos;
    case Pattern::Nonblank: return nonblank(text);
    }
    return false;
}

void validate_node(ContractKind kind, std::size_t index, const Json& value, const std::string& pointer) {
    const auto& d = descriptorAt(index);
    unsigned actualType = value.is_null() ? 1U : value.is_boolean() ? 2U : value.is_number() ? 4U :
        value.is_string() ? 16U : value.is_array() ? 32U : 64U;
    // APS integer fields never accept floating-point spellings such as 1.0 or 1e0.
    if (value.is_integer_token()) actualType |= 8U;
    if ((d.typeMask & actualType) == 0)
        violation(kind, ContractViolation::Type, pointer, "Contract type mismatch");
    if (d.exact && value != *d.exact)
        violation(kind, ContractViolation::Constant, pointer, "Contract constant mismatch");
    if (!d.choices.empty() && std::find(d.choices.begin(), d.choices.end(), value) == d.choices.end())
        violation(kind, ContractViolation::Enum, pointer, "Contract enum mismatch");
    if (value.is_number() && ((d.minimum && value.compare_number(Json(*d.minimum)) < 0) ||
                              (d.maximum && value.compare_number(Json(*d.maximum)) > 0)))
        violation(kind, ContractViolation::Range, pointer, "Contract numeric range mismatch");
    if (value.is_string()) {
        if (d.nonempty && value.string_value().empty())
            violation(kind, ContractViolation::MinimumLength, pointer, "Required text is empty");
        if (!matched(d.pattern, value.string_value()))
            violation(kind, ContractViolation::Pattern, pointer, "Contract pattern mismatch");
    }
    if (value.is_object()) {
        for (const auto key : d.required) {
            if (!value.contains(key))
                violation(kind, ContractViolation::Required, pointer + "/" + token(key), "Required field is absent");
        }
        for (const auto& field : d.fields) {
            if (value.contains(field.name))
                validate_node(kind, field.node, value.at(field.name), pointer + "/" + token(field.name));
        }
        if (d.closed) for (const auto& [key, child] : value.object_items()) {
            (void)child;
            if (std::none_of(d.fields.begin(), d.fields.end(), [&](const Field& f) { return f.name == key; }))
                violation(kind, ContractViolation::AdditionalProperty, pointer + "/" + token(key), "Unexpected field");
        }
    }
    if (value.is_array()) {
        if (value.size() < d.minItems)
            violation(kind, ContractViolation::MinimumItems, pointer, "Contract array too short");
        if (value.size() > d.maxItems)
            violation(kind, ContractViolation::MaximumItems, pointer, "Contract array too long");
        std::set<std::string> unique;
        for (std::size_t i = 0; i < value.size(); ++i) {
            const auto node = i < d.positions.size() ? d.positions[i] : d.item;
            if (node != absent) validate_node(kind, node, value.at(i), pointer + "/" + std::to_string(i));
            if (d.uniqueItems && !unique.insert(value.at(i).canonical()).second)
                violation(kind, ContractViolation::UniqueItems, pointer + "/" + std::to_string(i), "Duplicate entry");
        }
    }

    // Combinators only handle a contract mismatch. Parser, resource, and
    // internal errors cannot turn an unsuccessful validation into a match.
    const auto matches = [&](std::size_t child) {
        try {
            validate_node(kind, child, value, pointer);
            return true;
        } catch (const ContractError&) {
            return false;
        }
    };
    for (const auto node : d.allOf) validate_node(kind, node, value, pointer);
    if (!d.anyOf.empty() && std::none_of(d.anyOf.begin(), d.anyOf.end(), matches))
        violation(kind, ContractViolation::Composition, pointer, "No matching contract alternative");
    if (!d.oneOf.empty() && std::count_if(d.oneOf.begin(), d.oneOf.end(), matches) != 1)
        violation(kind, ContractViolation::Composition, pointer, "Exactly one contract alternative must match");
    if (d.excluded != absent && matches(d.excluded))
        violation(kind, ContractViolation::Composition, pointer, "Forbidden field combination");
    if (d.condition != absent) {
        const auto branch = matches(d.condition) ? d.whenTrue : d.whenFalse;
        if (branch != absent) validate_node(kind, branch, value, pointer);
    }
}
} // namespace

ContractError::ContractError(ContractKind kind, ContractViolation rule, std::string pointer, std::string message)
    : std::runtime_error(std::move(message)), kind_(kind), violation_(rule), pointer_(std::move(pointer)) {}
std::string_view contract_name(ContractKind kind) {
    const auto index = static_cast<std::size_t>(kind);
    if (index >= names.size()) throw std::invalid_argument("Unknown contract kind");
    return names[index];
}
void validate_contract(ContractKind kind, const Json& value) {
    const auto index = static_cast<std::size_t>(kind);
    if (index >= roots.size()) throw std::invalid_argument("Unknown contract kind");
    value.validate();
    validate_node(kind, roots[index], value, "");
}
} // namespace Aeostara::BaseContracts
