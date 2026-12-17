// Aeostara
// Copyright (c) 2026 James Daley, Raven Forge Software.
// SPDX-License-Identifier: Apache-2.0
#include "CppUnitTest.h"
#include "AeostaraCore/IAshBindingProvider.h"
#include "AeostaraCore/NativeRequestBinding.h"
#include "AeostaraCore/HealingEngine.h"
#include "AeostaraCore/JsonConfigAdapter.h"
#include "AeostaraCore/BackupManager.h"
#include "AeostaraCore/PolicyEvaluator.h"
#include "SemanticTestInput.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <filesystem>
#include <atomic>
#include <chrono>
#include <thread>
#include <system_error>
#include <set>
#include <algorithm>
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace Aeostara;
namespace AeostaraCoreTests {
namespace {
template<class T> T actual(OperationAttempt<T> result) {
    if (const auto* error = std::get_if<OperationFailure>(&result)) Assert::Fail(std::wstring(error->message.begin(), error->message.end()).c_str());
    return std::get<T>(std::move(result));
}
Json stateValue(const AshState& state, const std::string& source = "test:explicit-generation-context") {
    const auto coordinates = stateJson(state); const auto hash = sha256(coordinates.dump());
    unsigned index = 0;
    for (const auto bit : state) index = (index << 1) | bit;
    return {{"stateID", "APS-REALM-" + std::to_string(index + 1000).substr(1)}, {"coordinates", coordinates}, {"canonicalHash", hash}, {"sourceReference", source}};
}
Json bindContent(Json object) { object["contentHash"] = sha256(object.dump()); return object; }
// Literal transcription of the pinned ASH codeword-set exhaustive enumeration.
constexpr std::array<std::string_view, 16> pinnedCodewords{
    "000000000", "000011101", "001100101", "001111000",
    "010101001", "010110100", "011001100", "011010001",
    "100101100", "100110001", "101001001", "101010100",
    "110000101", "110011000", "111100000", "111111101"};
AshState independentBits(std::string_view literal) {
    AshState result{};
    for (std::size_t index = 0; index < 9; ++index) result[index] = static_cast<unsigned char>(literal[index] - '0');
    return result;
}
Json transitionDefinition(std::size_t rank = 14) {
    const auto suffix = std::to_string(100 + rank).substr(1);
    return {{"transitionID", "APS-TRANSITION-CW-" + suffix}, {"codewordReference", "APS-CW-" + suffix},
        {"preconditions", Json::array({Json("FULL_NINE_BINARY_STATE"), Json("CANONICAL_CODEWORD")})},
        {"diagnosticRules", Json::array({Json{{"ruleID", "ASH-CODEWORD-STRUCTURE-001"}, {"ruleFamily", "ASH-CODEWORD"},
            {"sourceReference", "https://github.com/flynn33/ASH-Pattern-System/blob/72b0a4e3dbf1f16f04c4a97a2f4626d8ddc48123/specs/core/codeword-set.pseudo.md"}}})}};
}
template<class T> void assertTerminalRejection(const OperationAttempt<T>& attempted, const Json& complete, const char* operation) {
    Assert::IsTrue(std::holds_alternative<OperationFailure>(attempted)); const auto& failure = std::get<OperationFailure>(attempted);
    Assert::IsTrue(failure.phase == OperationPhase::Halt); Assert::IsTrue(failure.code == OperationCode::Blocked); Assert::IsTrue(failure.mutationState == MutationState::NotStarted);
    Assert::IsTrue(failure.evidence.at("lifecycleContext") == complete.at("lifecycleContext")); Assert::IsTrue(failure.evidence.at("attemptedOperation") == Json(operation));
    Assert::IsTrue(failure.evidence.at("completeSemanticInputHash") == Json(hashCompleteSemanticInput(complete)));
    validateDiagnosticChain(failure.diagnosticChain, true); Assert::AreEqual(size_t{1}, failure.diagnosticChain.at("diagnostics").size());
    const auto& envelope = failure.diagnosticChain.at("diagnostics").at(size_t{0}); const auto& ash = envelope.at("evidence").at("ashDiagnostic");
    Assert::IsTrue(ash.at("diagnostic_kind") == Json("RECOVERY")); Assert::IsTrue(ash.at("stage") == Json("DETECTION")); Assert::IsTrue(ash.at("disposition") == Json("TERMINAL"));
    Assert::IsTrue(envelope.at("parentDiagnosticID").is_null()); Assert::IsTrue(envelope.at("ruleReferences").at(size_t{0}).at("ruleID") == Json("ASH-RECOVERY-ACTION-001"));
    Assert::IsTrue(envelope.at("ruleReferences").at(size_t{0}).at("sourceReference") == Json("https://github.com/flynn33/ASH-Pattern-System/blob/72b0a4e3dbf1f16f04c4a97a2f4626d8ddc48123/specs/core/recoverability-semantics.pseudo.md"));
    bool missingHistoryReported = false; for (const auto& unavailable : failure.unavailableEvidence) if (unavailable.field == "priorSafeHaltDiagnosticChain" && !unavailable.reason.empty()) missingHistoryReported = true;
    Assert::IsTrue(missingHistoryReported); (void)operationFailureJson(failure);
}
Json axiomSubject(const BaseContracts::AshState& state) {
    return {{"stateReference", state.value().at("stateID")}, {"sourceReference", "test:explicit-measured-subject"},
        {"relation_count", 1}, {"compressed_measure", 2}, {"raw_measure", 3}, {"scale_count", 2},
        {"erasure_cost", 1}, {"self_reference_capable", true}, {"self_model_available", true}};
}
Json generationBindings() {
    const auto env = SemanticEnvironment::adoptedDirect(); const AshState zero{};
    const BaseContracts::AshState state(stateValue(zero));
    const Json topologyContext{{"depth", 1}, {"seed", "test-root"}, {"sourceReference", "test:explicit-topology-request"}};
    AshBindingProvider topologyProducer(env, Json{{"topology", topologyContext}});
    const auto topology = actual(topologyProducer.generateTopology(state)).value();
    Json roles = Json::array(), descriptions = Json::array();
    const auto target = bindContent(Json{{"sourceReference", "test:explicit-abstract-target"}, {"revision", "1"}, {"emissionTargetKind", "ABSTRACT"}});
    for (const auto& node : topology.at("nodes").array_items()) {
        const auto id = node.at("node_id").get<std::string>();
        roles.array_items().push_back(Json{{"nodeID", id}, {"roleID", "explicit-role:" + id}, {"profileID", "TEST-PROFILE"}, {"sourceReference", "test:registered-role-assignment"}});
        descriptions.array_items().push_back(Json{{"nodeID", id}, {"roleID", "explicit-role:" + id}, {"elementID", "element:" + id},
            {"namingPolicyID", "TEST-NAMING"}, {"projectName", "TestProject"}, {"emissionTargetKind", "ABSTRACT"}, {"targetConstraintsHash", target.at("contentHash")},
            {"artifact", Json{{"artifactID", "artifact:" + id}, {"kind", "abstract-description"}, {"name", id}, {"contentDescription", "Explicit host-supplied description"}}}});
    }
    auto subject = axiomSubject(state); subject["revision"] = "1"; subject["topologyHash"] = sha256(topology.dump()); subject["roleAssignmentsHash"] = sha256(roles.dump()); subject = bindContent(subject);
    Json context{{"sourceReference", "test:explicit-generation-context"},
        {"request", Json{{"seed_state", stateJson(zero)}, {"project_name", "TestProject"}, {"profile_id", "TEST-PROFILE"}, {"naming_policy_id", "TEST-NAMING"}, {"emission_target_kind", "ABSTRACT"}, {"transition_sequence", Json::array()}, {"topology_depth", 1}}},
        {"registeredProfile", bindContent(Json{{"sourceReference", "test:registered-profile"}, {"revision", "1"}, {"profileID", "TEST-PROFILE"}, {"roleAssignments", roles}})},
        {"registeredNamingPolicy", bindContent(Json{{"sourceReference", "test:registered-naming"}, {"revision", "1"}, {"namingPolicyID", "TEST-NAMING"}, {"artifactDescriptions", descriptions}})},
        {"targetConstraints", target}, {"transitionRegistry", bindContent(Json{{"sourceReference", "test:registered-transitions"}, {"revision", "1"}, {"entries", Json::array()}})},
        {"topology", topologyContext}, {"axiomSubject", subject}, {"artifactDescriptions", descriptions}};
    return {{"generation", context}};
}
std::string utf8(const std::filesystem::path& path) { const auto text = path.u8string(); return {reinterpret_cast<const char*>(text.data()), text.size()}; }
class TemporaryDirectory final {
public:
    TemporaryDirectory() {
        static std::atomic<unsigned> sequence = 0;
        const auto token = std::to_string(GetCurrentProcessId()) + "-" + std::to_string(GetTickCount64()) + "-" + std::to_string(sequence.fetch_add(1));
        root = std::filesystem::temp_directory_path() / ("AeostaraNative-" + token);
        if (!std::filesystem::create_directory(root)) throw std::runtime_error("Cannot create unique native test directory");
    }
    ~TemporaryDirectory() { std::error_code error; std::filesystem::remove_all(root, error); }
    std::string path(const char* name) const { return utf8(root / name); }
    std::filesystem::path root;
};
}
TEST_CLASS(SemanticMappingTests) { public:
TEST_METHOD(AllPublicStateConsumersRejectNonbinaryCoordinates) {
    auto env = SemanticEnvironment::adoptedDirect();
    for (std::size_t coordinate = 0; coordinate < 9; ++coordinate) {
        AshState malformed{}; malformed[coordinate] = 2;
        Assert::ExpectException<std::invalid_argument>([&] { (void)env.diagnose(malformed); });
        Assert::ExpectException<std::invalid_argument>([&] { (void)stateJson(malformed); });
        StateDiagnostic diagnostic; diagnostic.state = malformed;
        Assert::ExpectException<std::invalid_argument>([&] { (void)classifySystemState(diagnostic, false, false, false, false); });
    }
}
TEST_METHOD(RawCoordinateSpellingCannotBypassIntegerRequirement) {
    const auto env = SemanticEnvironment::adoptedDirect();
    for (const auto token : {"1.0", "1e0"}) {
        auto input = Testing::repairInput();
        auto& snapshot = input["observedSnapshot"];
        const auto raw = std::string(R"({"state_vector":[)") + token + ",1,1,1,0,0,0,0,0]}";
        snapshot["rawUtf8"] = Json::captured_raw_utf8(raw);
        snapshot["rawByteSha256"] = sha256(raw);
        Assert::IsTrue(Json::parse(raw).canonical() == snapshot.at("document").canonical());
        const auto projected = env.project(input);
        Assert::IsTrue(std::holds_alternative<OperationFailure>(projected));
        Assert::IsFalse(std::get<OperationFailure>(projected).mutationMayHaveOccurred());
    }
}
TEST_METHOD(ConflictingRuntimeModesAreBlocked) {
    const auto env = SemanticEnvironment::adoptedDirect();
    const auto diagnosis = env.diagnose(AshState{});
    Assert::ExpectException<std::invalid_argument>([&] { (void)classifySystemState(diagnosis, true, true, false, false); });
    auto conflicting = Testing::healthyInput();
    conflicting["lifecycleContext"]["is_in_safe_halt"] = true;
    conflicting["lifecycleContext"]["is_in_containment"] = true;
    Assert::IsTrue(std::holds_alternative<OperationFailure>(env.plan(conflicting)));
}
TEST_METHOD(CurrentAuthorityAndWitnessAreRequiredBeforePlanning) {
    const auto env = SemanticEnvironment::adoptedDirect();
    auto input = Testing::repairInput();
    Assert::IsTrue(std::holds_alternative<SemanticPlan>(env.plan(input)));
    input["ashAuthorityReference"]["sourceSha256"] = std::string(64, '0');
    Assert::IsTrue(std::holds_alternative<OperationFailure>(env.plan(input)));
    input = Testing::repairInput();
    input["lifecycleContext"]["correctionPath"]["codewordSetRef"]["semanticDefinitionHash"] = std::string(64, '0');
    Assert::IsTrue(std::holds_alternative<OperationFailure>(env.plan(input)));
    input = Testing::repairInput();
    input["lifecycleContext"]["correctionPath"] = Json{{"status", "not_selected"}, {"codewords", Json::array()}, {"targetState", nullptr}};
    const auto assessment = actual(env.analyze(input));
    Assert::IsTrue(assessment.stateClass == SystemClass::Correctable && assessment.witnessID.empty());
    const auto blocked = env.plan(input);
    Assert::IsTrue(std::holds_alternative<OperationFailure>(blocked));
    Assert::IsFalse(std::get<OperationFailure>(blocked).mutationMayHaveOccurred());
}
TEST_METHOD(FullCodewordOrbitIndependentlyDiagnosesAll512States) {
    auto env = SemanticEnvironment::adoptedDirect(); std::size_t valid = 0, compatible = 0, incompatible = 0;
    for (unsigned number = 0; number < 512; ++number) {
        AshState state{}; for (unsigned bit = 0; bit < 9; ++bit) state[bit] = static_cast<unsigned char>((number >> (8 - bit)) & 1);
        const auto diagnosis = env.diagnose(state); Assert::AreEqual(size_t{16}, diagnosis.orbit.size());
        if (diagnosis.valid) ++valid; else if (diagnosis.admissibility == "TRANSFORMATION_COMPATIBLE") ++compatible; else ++incompatible;
    }
    Assert::AreEqual(size_t{2}, valid); Assert::AreEqual(size_t{30}, compatible); Assert::AreEqual(size_t{480}, incompatible);
}
TEST_METHOD(PinnedCodewordsAndAll512OrbitsProveNineCoordinateXorAndInvolution) {
    const auto env = SemanticEnvironment::adoptedDirect(); const auto originalProfile = env.profile(); const auto originalCatalog = env.catalog();
    Assert::AreEqual(pinnedCodewords.size(), canonicalCodewords().size());
    for (std::size_t word = 0; word < pinnedCodewords.size(); ++word) Assert::IsTrue(canonicalCodewords()[word] == independentBits(pinnedCodewords[word]));
    for (unsigned number = 0; number < 512; ++number) {
        AshState state{}; for (unsigned bit = 0; bit < 9; ++bit) state[bit] = static_cast<unsigned char>((number >> (8 - bit)) & 1);
        const auto original = state; const auto first = env.diagnose(state); const auto second = env.diagnose(state);
        Assert::IsTrue(first.orbit == second.orbit); Assert::IsTrue(first.admissibility == second.admissibility); Assert::IsTrue(first.diagnosticChain == second.diagnosticChain);
        Assert::AreEqual(pinnedCodewords.size(), first.orbit.size());
        for (std::size_t word = 0; word < pinnedCodewords.size(); ++word) {
            AshState expected{};
            for (std::size_t bit = 0; bit < 9; ++bit) expected[bit] = static_cast<unsigned char>((state[bit] + (pinnedCodewords[word][bit] - '0')) % 2);
            Assert::IsTrue(first.orbit[word] == expected);
            Assert::IsTrue(env.diagnose(first.orbit[word]).orbit[word] == original);
        }
        Assert::IsTrue(state == original);
    }
    Assert::IsTrue(env.profile() == originalProfile); Assert::IsTrue(env.catalog() == originalCatalog);
}
TEST_METHOD(PublicNonzeroTransformationsAndRegisteredTransitionsAreDeterministicAndReversible) {
    const auto initial = independentBits("101010101");
    for (const auto literal : {std::string_view("000011101"), std::string_view("101001001"), std::string_view("111111101")}) {
        const auto word = independentBits(literal); AshState expected{};
        for (std::size_t bit = 0; bit < 9; ++bit) expected[bit] = static_cast<unsigned char>((initial[bit] + (literal[bit] - '0')) % 2);
        const BaseContracts::AshState input(stateValue(initial)); const BaseContracts::AshState output(stateValue(expected));
        const auto rank = std::find(pinnedCodewords.begin(), pinnedCodewords.end(), literal) - pinnedCodewords.begin();
        const auto definition = transitionDefinition(static_cast<std::size_t>(rank));
        const Json bindings{{"transitionRegistry", Json::array({Json{{"definition", definition}, {"codeword", stateJson(word)}, {"sourceReference", "test:pinned-nonzero-member"}}})}};
        const auto before = bindings; AshBindingProvider provider(SemanticEnvironment::adoptedDirect(), bindings);
        const auto reference = actual(provider.evaluateAdmissibility(input)).value().at("diagnosticReference");
        const BaseContracts::CodewordTransformation transformation(Json{{"transformationID", "test:nonzero-xor"}, {"inputState", input.value()}, {"outputState", output.value()}, {"codeword", stateJson(word)}, {"diagnosticReference", reference}});
        const auto transformed = actual(provider.applyCodewordTransformation(transformation));
        Assert::IsTrue(transformed == actual(provider.applyCodewordTransformation(transformation))); Assert::IsTrue(transformed.value().at("outputState").at("coordinates") == stateJson(expected));
        const BaseContracts::CodewordTransformation inverse(Json{{"transformationID", "test:nonzero-involution"}, {"inputState", output.value()}, {"outputState", input.value()}, {"codeword", stateJson(word)}, {"diagnosticReference", transformed.value().at("diagnosticReference")}});
        Assert::IsTrue(actual(provider.applyCodewordTransformation(inverse)).value().at("outputState").at("coordinates") == stateJson(initial));
        const BaseContracts::AshState registeredInput(stateValue(AshState{}));
        const auto registered = actual(provider.resolveTransition(registeredInput, BaseContracts::TransitionDefinition(definition)));
        Assert::IsTrue(registered == actual(provider.resolveTransition(registeredInput, BaseContracts::TransitionDefinition(definition)))); Assert::IsTrue(registered.value().at("outputState").at("coordinates") == stateJson(word));
        Assert::IsTrue(bindings == before); Assert::IsTrue(input.value() == stateValue(initial));
        auto unsupported = definition; unsupported["preconditions"].array_items().push_back("UNSUPPORTED_PREDICATE");
        AshBindingProvider unsupportedProvider(SemanticEnvironment::adoptedDirect(), Json{{"transitionRegistry", Json::array({Json{{"definition", unsupported}, {"codeword", stateJson(word)}, {"sourceReference", "test:explicit-unsupported-predicate"}}})}});
        const auto rejected = unsupportedProvider.resolveTransition(registeredInput, BaseContracts::TransitionDefinition(unsupported));
        Assert::IsTrue(std::holds_alternative<OperationFailure>(rejected)); Assert::IsFalse(std::get<OperationFailure>(rejected).diagnosticChain.is_null());
    }
}
TEST_METHOD(RecognizedRealmsAndCompatibleNormalizationRepeatWithoutSideEffects) {
    const auto env = SemanticEnvironment::adoptedDirect();
    for (const auto literal : {std::string_view("000000000"), std::string_view("000000001")}) {
        const BaseContracts::AshState state(stateValue(independentBits(literal))); AshBindingProvider provider(env, Json::object());
        const auto realm = actual(provider.resolveRealmIdentity(state)); Assert::IsTrue(realm == actual(provider.resolveRealmIdentity(state)));
        Assert::AreEqual(std::string(literal), realm.value().at("stateReference").get<std::string>());
        Assert::IsTrue(realm.value().at("realmID") == state.value().at("stateID"));
        Assert::IsTrue(realm.value().at("encoding") == Json("F2^9-binary-vector"));
    }
    auto bindings = generationBindings(); const auto compatible = independentBits("111100000");
    bindings["generation"]["request"]["seed_state"] = stateJson(compatible);
    bindings["generation"]["normalizationWitness"] = bindContent(Json{{"sourceReference", "test:explicit-canonical-normalization"}, {"revision", "1"}, {"seedState", stateJson(compatible)},
        {"catalogContentHash", sha256(env.catalog().dump())}, {"transformationChain", Json::array({stateJson(compatible)})}, {"targetState", stateJson(AshState{})}});
    const auto before = bindings; AshBindingProvider provider(env, bindings); const BaseContracts::AshState state(stateValue(compatible));
    const auto first = actual(provider.generateMaterializationPlan(state)); Assert::IsTrue(first == actual(provider.generateMaterializationPlan(state)));
    Assert::IsTrue(first.value().at("semanticInputs").at("normalizedState").at("coordinates") == stateJson(AshState{})); Assert::IsTrue(bindings == before);
}
TEST_METHOD(IncompatibleNormalizationCannotFabricateARecognizedTarget) {
    const auto env = SemanticEnvironment::adoptedDirect(); auto bindings = generationBindings(); const auto incompatible = independentBits("100000000");
    Assert::IsTrue(env.diagnose(incompatible).admissibility == "TRANSFORMATION_INCOMPATIBLE");
    bindings["generation"]["request"]["seed_state"] = stateJson(incompatible);
    bindings["generation"]["normalizationWitness"] = bindContent(Json{{"sourceReference", "test:invalid-normalization-claim"}, {"revision", "1"}, {"seedState", stateJson(incompatible)},
        {"catalogContentHash", sha256(env.catalog().dump())}, {"transformationChain", Json::array({stateJson(independentBits("111100000"))})}, {"targetState", stateJson(AshState{})}});
    const auto before = bindings; AshBindingProvider provider(env, bindings); const auto rejected = provider.generateMaterializationPlan(BaseContracts::AshState(stateValue(incompatible)));
    Assert::IsTrue(std::holds_alternative<OperationFailure>(rejected)); Assert::IsFalse(std::get<OperationFailure>(rejected).diagnosticChain.is_null()); Assert::IsTrue(bindings == before);
}
TEST_METHOD(StructuralTopologyPreservesAllPathsAndLeafOrderFromAnyRealm) {
    const auto compatible = independentBits("111100000");
    const auto env = SemanticEnvironment::adoptedDirect();
    Assert::IsTrue(env.diagnose(compatible).admissibility == "TRANSFORMATION_COMPATIBLE");
    const BaseContracts::AshState state(stateValue(compatible));
    for (const int depth : {0, 1, 2, 3, 6}) {
        const Json bindings{{"topology", Json{{"depth", depth}, {"seed", "ordered-root"}, {"sourceReference", "test:structural-topology"}}}};
        const auto before = bindings; AshBindingProvider provider(env, bindings);
        const auto topology = actual(provider.generateTopology(state));
        Assert::IsTrue(topology == actual(provider.generateTopology(state)));
        Assert::IsTrue(topology.value().at("rootState") == state.value());
        Assert::IsTrue(topology.value().at("topologyID") == Json("aps-structural-2.0/APS-REALM-480/" + std::to_string(depth)));
        Json nodes = Json::array(), edges = Json::array(), leaves = Json::array();
        std::vector<std::string> level{"R"};
        std::set<std::string> unique;
        for (int generation = 0; generation <= depth; ++generation) {
            std::vector<std::string> next;
            std::size_t ordinal = 0;
            for (const auto& path : level) {
                auto id = path;
                std::replace(id.begin(), id.end(), '/', '.');
                Assert::IsTrue(unique.insert(id).second);
                const Json parent = generation ? Json(path.substr(0, path.size() - 2)) : Json(nullptr);
                nodes.push_back(Json{{"path", path}, {"node_id", "APS-NODE-" + id}, {"parent_path", parent},
                    {"depth", generation}, {"generation_ordinal", ordinal++}, {"global_ordinal", nodes.size()}, {"is_leaf", generation == depth}});
                if (generation) edges.push_back(Json{{"from", parent}, {"to", path}});
                if (generation == depth) leaves.push_back(path);
                else for (const auto token : {"C", "P", "N"}) next.push_back(path + "/" + token);
            }
            level = std::move(next);
        }
        Assert::IsTrue(topology.value().at("nodes") == nodes);
        Assert::IsTrue(topology.value().at("edges") == edges);
        const auto& lineage = topology.value().at("lineage");
        Assert::IsTrue(lineage.at("profile") == Json("aps-structural-2.0"));
        Assert::AreEqual(depth, lineage.at("depth").get<int>());
        Assert::IsTrue(lineage.at("leaves") == leaves && lineage.at("totalNodes") == Json(unique.size()) && lineage.at("leafCount") == Json(leaves.size()));
        Assert::IsTrue(bindings == before);
        for (const auto& reference : topology.value().at("diagnosticReferences").array_items())
            validateDiagnosticChain(actual(provider.resolveDiagnosticChain(BaseContracts::DiagnosticReference(reference))).value(), true);
    }
    AshBindingProvider excessive(env, Json{{"topology", Json{{"depth", 7}, {"seed", "ordered-root"}, {"sourceReference", "test:excessive-depth"}}}});
    Assert::IsTrue(std::holds_alternative<OperationFailure>(excessive.generateTopology(state)));
}
TEST_METHOD(AssignedTopologyUsesActiveNinthCoordinateAndExactLeafMass) {
    const Json context{{"depth", 4}, {"profile", "ash-model-1.1.0"}, {"sourceReference", "test:assigned-topology"}};
    AshBindingProvider provider(SemanticEnvironment::adoptedDirect(), Json{{"topology", context}});
    const auto topology = actual(provider.generateTopology(BaseContracts::AshState(stateValue(AshState{}))));
    Assert::AreEqual(size_t{121}, topology.value().at("nodes").size());
    Assert::AreEqual(size_t{81}, topology.value().at("lineage").at("leaves").size());
    std::array<unsigned, 16> mass{};
    for (const auto& edge : topology.value().at("edges").array_items()) {
        const auto path = edge.at("to").get<std::string>();
        if (path.size() != 9) continue;
        const auto message = std::stoul(edge.at("message").get<std::string>(), nullptr, 2);
        const auto& weight = edge.at("weight");
        const auto denominator = weight.at(size_t{1}).get<unsigned>();
        Assert::IsTrue(weight.at(size_t{0}) == Json(1) && denominator > 0 && 256U % denominator == 0);
        mass.at(message) += 256U / denominator;
        if (path == "R/C/C/C/P") {
            Assert::IsTrue(edge.at("transitionID") == Json("APS-TRANSITION-CW-09"));
            Assert::IsTrue(edge.at("targetRealm") == Json("APS-REALM-305"));
            Assert::IsTrue(message == 1 && denominator == 32);
        }
    }
    constexpr std::array<unsigned, 16> expected{34, 24, 24, 14, 24, 18, 14, 8, 24, 14, 18, 8, 14, 8, 8, 2};
    Assert::IsTrue(mass == expected);
    const auto odd = BaseContracts::AshState(stateValue(independentBits("000000001")));
    Assert::IsTrue(std::holds_alternative<OperationFailure>(provider.generateTopology(odd)));
}
TEST_METHOD(RegisteredTransitionAcceptsUnrecognizedRealmButRejectsWrongRank) {
    const auto definition = transitionDefinition(); const auto unrecognized = independentBits("101010101"); const auto env = SemanticEnvironment::adoptedDirect();
    const auto diagnosis = env.diagnose(unrecognized); Assert::IsFalse(diagnosis.valid); Assert::IsTrue(diagnosis.admissibility == "TRANSFORMATION_COMPATIBLE");
    Json bindings{{"transitionRegistry", Json::array({Json{{"definition", definition}, {"codeword", stateJson(independentBits("111100000"))}, {"sourceReference", "test:registered-input"}}})}};
    const auto before = bindings; AshBindingProvider provider(env, bindings);
    const BaseContracts::AshState state(stateValue(unrecognized));
    const BaseContracts::TransitionDefinition registered(definition);
    const auto result = actual(provider.resolveTransition(state, registered));
    Assert::IsTrue(result.value().at("outputState").at("coordinates") == stateJson(independentBits("010110101")));
    Assert::IsTrue(bindings == before);
    bindings["transitionRegistry"].at(size_t{0})["codeword"] = stateJson(independentBits("100110001"));
    AshBindingProvider mismatched(env, bindings);
    const auto rejected = mismatched.resolveTransition(state, registered);
    Assert::IsTrue(std::holds_alternative<OperationFailure>(rejected)); Assert::IsFalse(std::get<OperationFailure>(rejected).diagnosticChain.is_null());
}
TEST_METHOD(CodewordTransformationRejectsUnresolvedDiagnosticChainReference) {
    AshBindingProvider provider(SemanticEnvironment::adoptedDirect(), Json::object()); const BaseContracts::AshState state(stateValue(AshState{})); const auto word = independentBits("111100000");
    const auto reference = actual(provider.evaluateAdmissibility(state)).value().at("diagnosticReference");
    Json value{{"transformationID", "test:resolvable-xor"}, {"inputState", state.value()}, {"outputState", stateValue(word)}, {"codeword", stateJson(word)}, {"diagnosticReference", reference}};
    Assert::IsTrue(std::holds_alternative<BaseContracts::TransitionResult>(provider.applyCodewordTransformation(BaseContracts::CodewordTransformation(value))));
    value["diagnosticReference"]["chainRootReference"] = "missing-chain"; const auto before = value;
    const auto rejected = provider.applyCodewordTransformation(BaseContracts::CodewordTransformation(value));
    Assert::IsTrue(std::holds_alternative<OperationFailure>(rejected)); Assert::IsFalse(std::get<OperationFailure>(rejected).diagnosticChain.is_null()); Assert::IsTrue(value == before);
}
TEST_METHOD(CodewordTransformationRejectsForeignEnvelopeWithinKnownChain) {
    AshBindingProvider provider(SemanticEnvironment::adoptedDirect(), Json::object()); const BaseContracts::AshState state(stateValue(AshState{})); const auto word = independentBits("111100000");
    const auto reference = actual(provider.evaluateAdmissibility(state)).value().at("diagnosticReference");
    Json value{{"transformationID", "test:foreign-reference-xor"}, {"inputState", state.value()}, {"outputState", stateValue(word)}, {"codeword", stateJson(word)}, {"diagnosticReference", reference}};
    Assert::IsTrue(std::holds_alternative<BaseContracts::TransitionResult>(provider.applyCodewordTransformation(BaseContracts::CodewordTransformation(value))));
    value["diagnosticReference"]["diagnosticID"] = "foreign-envelope"; const auto before = value;
    const auto rejected = provider.applyCodewordTransformation(BaseContracts::CodewordTransformation(value));
    Assert::IsTrue(std::holds_alternative<OperationFailure>(rejected)); Assert::IsFalse(std::get<OperationFailure>(rejected).diagnosticChain.is_null()); Assert::IsTrue(value == before);
}
TEST_METHOD(SafeHaltLifecycleRejectsPublicCodewordTransformation) {
    auto complete = Testing::healthyInput(); complete["lifecycleContext"]["is_in_safe_halt"] = true; const auto before = complete;
    AshBindingProvider provider(SemanticEnvironment::adoptedDirect(), Json{{"completeSemanticInput", complete}}); const BaseContracts::AshState state(stateValue(AshState{}));
    const auto reference = actual(provider.evaluateAdmissibility(state)).value().at("diagnosticReference"); const auto word = independentBits("111100000");
    const BaseContracts::CodewordTransformation transformation(Json{{"transformationID", "test:terminal-transition"}, {"inputState", state.value()}, {"outputState", stateValue(word)}, {"codeword", stateJson(word)}, {"diagnosticReference", reference}});
    const auto rejected = provider.applyCodewordTransformation(transformation);
    assertTerminalRejection(rejected, complete, "applyCodewordTransformation"); Assert::IsTrue(complete == before);
    const auto repeated = provider.applyCodewordTransformation(transformation);
    Assert::IsTrue(operationFailureJson(std::get<OperationFailure>(rejected)) == operationFailureJson(std::get<OperationFailure>(repeated)));
}
TEST_METHOD(SafeHaltLifecycleRejectsRegisteredTransition) {
    auto complete = Testing::healthyInput(); complete["lifecycleContext"]["is_in_safe_halt"] = true; const auto before = complete; const auto definition = transitionDefinition();
    AshBindingProvider provider(SemanticEnvironment::adoptedDirect(), Json{{"completeSemanticInput", complete}, {"transitionRegistry", Json::array({Json{{"definition", definition}, {"codeword", stateJson(independentBits("111100000"))}, {"sourceReference", "test:registered-terminal-transition"}}})}});
    const auto rejected = provider.resolveTransition(BaseContracts::AshState(stateValue(AshState{})), BaseContracts::TransitionDefinition(definition));
    assertTerminalRejection(rejected, complete, "resolveTransition"); Assert::IsTrue(complete == before);
    const auto repeated = provider.resolveTransition(BaseContracts::AshState(stateValue(AshState{})), BaseContracts::TransitionDefinition(definition));
    Assert::IsTrue(operationFailureJson(std::get<OperationFailure>(rejected)) == operationFailureJson(std::get<OperationFailure>(repeated)));
}
TEST_METHOD(SafeHaltLifecycleRejectsGenerationBeforeStateTransitions) {
    auto complete = Testing::healthyInput(); complete["lifecycleContext"]["is_in_safe_halt"] = true; const auto before = complete;
    auto bindings = generationBindings(); bindings["completeSemanticInput"] = complete; AshBindingProvider provider(SemanticEnvironment::adoptedDirect(), bindings);
    const auto rejected = provider.generateMaterializationPlan(BaseContracts::AshState(stateValue(AshState{})));
    assertTerminalRejection(rejected, complete, "generateMaterializationPlan"); Assert::IsTrue(complete == before);
    const auto repeated = provider.generateMaterializationPlan(BaseContracts::AshState(stateValue(AshState{})));
    Assert::IsTrue(operationFailureJson(std::get<OperationFailure>(rejected)) == operationFailureJson(std::get<OperationFailure>(repeated)));
}
TEST_METHOD(RealmEncoderAcceptsOldMaskAsStateButRejectsForgedContent) {
    AshBindingProvider provider(SemanticEnvironment::adoptedDirect(), Json::object());
    auto state = stateValue(independentBits("100110010"));
    const auto realm = actual(provider.resolveRealmIdentity(BaseContracts::AshState(state)));
    Assert::AreEqual(std::string("100110010"), realm.value().at("stateReference").get<std::string>());
    Assert::AreEqual(std::string("APS-REALM-306"), realm.value().at("realmID").get<std::string>());
    state["stateID"] = "APS-REALM-305";
    Assert::IsTrue(std::holds_alternative<OperationFailure>(provider.resolveRealmIdentity(BaseContracts::AshState(state))));
    state["stateID"] = "APS-REALM-306"; state["canonicalHash"] = std::string(64, '0');
    Assert::IsTrue(std::holds_alternative<OperationFailure>(provider.resolveRealmIdentity(BaseContracts::AshState(state))));
}
TEST_METHOD(AxiomDiagnosticsExplainEveryPredicateAndComputeOverallConjunction) {
    const BaseContracts::AshState state(stateValue(AshState{})); auto subject = axiomSubject(state); subject["self_model_available"] = false;
    AshBindingProvider provider(SemanticEnvironment::adoptedDirect(), Json{{"axiomSubject", subject}});
    const auto diagnostics = actual(provider.evaluateAxioms(state)); Assert::AreEqual(size_t{5}, diagnostics.size());
    for (std::size_t i = 0; i < diagnostics.size(); ++i) { const auto& value = diagnostics[i].value(); Assert::IsFalse(value.at("evidence").at("overall_pass").get<bool>()); Assert::IsFalse(value.at("evidence").at("explanation").get<std::string>().empty()); Assert::IsTrue(value.at("diagnosticEnvelope").at("evidence").contains("ashDiagnostic")); Assert::IsTrue(value.at("evaluationResult") == Json(i == 4 ? "FAIL" : "PASS")); }
}
TEST_METHOD(CompleteGenerationBindingsProduceDeterministicPureEmission) {
    AshBindingProvider provider(SemanticEnvironment::adoptedDirect(), generationBindings()); const BaseContracts::AshState state(stateValue(AshState{}));
    const auto first = actual(provider.generateMaterializationPlan(state)); const auto second = actual(provider.generateMaterializationPlan(state)); Assert::IsTrue(first == second);
    Assert::AreEqual(size_t{4}, first.value().at("planElements").size()); Assert::AreEqual(size_t{5}, first.value().at("semanticInputs").at("axiomDiagnostics").size());
    const auto emission = actual(provider.planArtifactEmission(first)); Assert::AreEqual(size_t{4}, emission.value().at("artifacts").size()); Assert::AreEqual(size_t{4}, emission.value().at("traceability").size());
    AshBindingProvider planOnly(SemanticEnvironment::adoptedDirect(), Json::object());
    const auto independentEmission = actual(planOnly.planArtifactEmission(first)); Assert::IsTrue(independentEmission == emission);
    auto missing = first.value(); missing["semanticInputs"].object_items().erase("diagnosticChains"); auto content = missing; content.object_items().erase("planID"); content.object_items().erase("planHash"); missing["planHash"] = sha256(content.dump()); missing["planID"] = "generation-" + missing.at("planHash").get<std::string>();
    Assert::IsTrue(std::holds_alternative<OperationFailure>(planOnly.planArtifactEmission(BaseContracts::GenerationPlan(missing))));
}
TEST_METHOD(SuccessfulProviderReferencesResolveThroughPublicDiagnosticTransport) {
    const BaseContracts::AshState state(stateValue(AshState{})); auto bindings = generationBindings(); bindings["topology"] = bindings.at("generation").at("topology");
    const auto definition = transitionDefinition(0);
    bindings["transitionRegistry"] = Json::array({Json{{"definition", definition}, {"codeword", stateJson(AshState{})}, {"sourceReference", "test:registered-zero-transition"}}});
    AshBindingProvider provider(SemanticEnvironment::adoptedDirect(), bindings); const IAshBindingProvider& publicProvider = provider;
    const auto resolves = [&](const Json& reference) {
        const auto chain = actual(publicProvider.resolveDiagnosticChain(BaseContracts::DiagnosticReference(reference))).value(); validateDiagnosticChain(chain, true);
        Assert::IsTrue(chain.at("chainID") == reference.at("chainRootReference")); bool found = false;
        for (const auto& envelope : chain.at("diagnostics").array_items()) if (envelope.at("diagnosticID") == reference.at("diagnosticID")) found = envelope.at("diagnosticKind") == reference.at("diagnosticKind") && envelope.at("ruleReferences") == reference.at("ruleReferences");
        Assert::IsTrue(found);
    };
    const auto admissibility = actual(publicProvider.evaluateAdmissibility(state)); resolves(admissibility.value().at("diagnosticReference"));
    resolves(actual(publicProvider.resolveRealmIdentity(state)).value().at("diagnosticReference"));
    resolves(actual(publicProvider.resolveTransition(state, BaseContracts::TransitionDefinition(definition))).value().at("diagnosticReference"));
    const BaseContracts::CodewordTransformation transformation(Json{{"transformationID", "test:explicit-zero-xor"}, {"inputState", state.value()}, {"outputState", state.value()}, {"codeword", stateJson(AshState{})}, {"diagnosticReference", admissibility.value().at("diagnosticReference")}});
    resolves(actual(publicProvider.applyCodewordTransformation(transformation)).value().at("diagnosticReference"));
    const auto topology = actual(publicProvider.generateTopology(state));
    for (const auto& reference : topology.value().at("diagnosticReferences").array_items()) resolves(reference);
    const auto plan = actual(publicProvider.generateMaterializationPlan(state)); for (const auto& reference : plan.value().at("diagnosticReferences").array_items()) resolves(reference);
    const auto emission = actual(publicProvider.planArtifactEmission(plan)); for (const auto& entry : emission.value().at("traceability").array_items()) resolves(entry.at("diagnosticReference"));
    auto foreign = admissibility.value().at("diagnosticReference"); foreign["diagnosticID"] = "foreign-envelope";
    Assert::IsTrue(std::holds_alternative<OperationFailure>(publicProvider.resolveDiagnosticChain(BaseContracts::DiagnosticReference(foreign))));
}
TEST_METHOD(DiagnosticTransportBudgetRejectsNewChainsWithoutEvictingSuccessReferences) {
    AshBindingProvider provider(SemanticEnvironment::adoptedDirect(), Json::object()); Json first;
    for (unsigned index = 0; index < 64; ++index) {
        const auto result = actual(provider.evaluateAdmissibility(BaseContracts::AshState(stateValue(AshState{}, "test:actual-source-" + std::to_string(index)))));
        if (index == 0) first = result.value().at("diagnosticReference");
    }
    const auto exhausted = provider.evaluateAdmissibility(BaseContracts::AshState(stateValue(AshState{}, "test:actual-source-64")));
    Assert::IsTrue(std::holds_alternative<OperationFailure>(exhausted)); Assert::IsTrue(std::get<OperationFailure>(exhausted).message.find("budget") != std::string::npos);
    Assert::IsTrue(std::holds_alternative<BaseContracts::DiagnosticChain>(provider.resolveDiagnosticChain(BaseContracts::DiagnosticReference(first))));
}
TEST_METHOD(GenerationRejectsUnboundRolesAndRehashedForeignEmission) {
    auto bindings = generationBindings(); auto damaged = bindings; damaged["generation"]["registeredProfile"]["roleAssignments"].at(size_t{0})["nodeID"] = "foreign-node";
    auto profile = damaged.at("generation").at("registeredProfile"); profile.object_items().erase("contentHash"); damaged["generation"]["registeredProfile"] = bindContent(profile);
    const BaseContracts::AshState state(stateValue(AshState{})); AshBindingProvider malformed(SemanticEnvironment::adoptedDirect(), damaged);
    Assert::IsTrue(std::holds_alternative<OperationFailure>(malformed.generateMaterializationPlan(state)));
    AshBindingProvider provider(SemanticEnvironment::adoptedDirect(), bindings); auto foreign = actual(provider.generateMaterializationPlan(state)).value(); foreign["planElements"].at(size_t{0})["artifact"]["name"] = "foreign";
    auto content = foreign; content.object_items().erase("planID"); content.object_items().erase("planHash"); foreign["planHash"] = sha256(content.dump()); foreign["planID"] = "generation-" + foreign.at("planHash").get<std::string>();
    Assert::IsTrue(std::holds_alternative<OperationFailure>(provider.planArtifactEmission(BaseContracts::GenerationPlan(foreign))));
}
TEST_METHOD(FailureSerializationPreservesPrimarySecondaryAndTruthfulRestoration) {
    OperationFailure failure(OperationPhase::Execute, OperationCode::Failed, "Original partial write error"); failure.mutationState = MutationState::VerifiedRestored;
    failure.addSecondary(OperationPhase::Audit, OperationCode::StorageFailure, "Actual restoration audit failed"); const auto value = operationFailureJson(failure);
    Assert::IsTrue(value.at("mutationState") == Json("VERIFIED_RESTORED")); Assert::IsTrue(value.at("primaryFailure").at("message") == Json("Original partial write error")); Assert::AreEqual(size_t{1}, value.at("secondaryFailures").size());
    failure.diagnosticPersistence = DiagnosticPersistence::Persisted; Assert::ExpectException<std::invalid_argument>([&] { (void)operationFailureJson(failure); });
    failure.diagnosticPersistence = DiagnosticPersistence::NotRequested; failure.diagnosticChain = SemanticEnvironment::adoptedDirect().diagnose(AshState{}).diagnosticChain; failure.unavailableEvidence.clear();
    failure.diagnosticChain["diagnostics"].at(size_t{0})["chainRootReference"] = "foreign-root";
    Assert::ExpectException<std::invalid_argument>([&] { (void)operationFailureJson(failure); });
}
TEST_METHOD(ExactPolicyOrderingDoesNotRoundLargeIntegers) {
    std::map<std::string, Json> state{{"measure", Json::parse("9007199254740993")}};
    Assert::IsTrue(PolicyEvaluator::evaluateExpression("measure > 9007199254740992", state)); Assert::IsFalse(PolicyEvaluator::evaluateExpression("measure == 9007199254740992", state));
    state["measure"] = Json::parse("1e-1000"); Assert::IsTrue(PolicyEvaluator::evaluateExpression("measure > 0", state));
}
TEST_METHOD(CapturedAggregateOver16MiBRetainsIndependentSourceLimits) {
    auto input = Testing::healthyInput(); const auto document = input.at("observedSnapshot").at("document");
    const auto raw = std::string(2 * 1024 * 1024, ' ') + document.dump();
    const auto snapshot = [&](const std::string& name) { return Json{{"sourceName", name}, {"revision", "actual-large-source-r1"}, {"document", document},
        {"rawUtf8", Json::captured_raw_utf8(raw)}, {"rawByteSha256", sha256(raw)}, {"proposedCanonicalSha256", sha256(document.dump())}}; };
    input["observedSnapshot"] = snapshot("observed"); input["desiredSnapshot"] = snapshot("desired");
    input["evidenceSnapshots"] = Json::array(); for (unsigned i = 0; i < 7; ++i) input["evidenceSnapshots"].array_items().push_back(snapshot("unused-explicit-source-" + std::to_string(i)));
    Assert::ExpectException<JsonError>([&] { (void)input.dump(); });
    const auto env = SemanticEnvironment::adoptedDirect(); const auto projected = actual(env.project(input));
    Assert::IsTrue(projected.state == AshState{}); Assert::AreEqual(size_t{64}, projected.completeSemanticInputHash.size());
    Assert::AreEqual(hashCompleteSemanticInput(input), hashCompleteSemanticInput(input));
}
TEST_METHOD(SemanticSourceCountAndAggregateRejectBeforeSuccessfulProjection) {
    auto input = Testing::healthyInput(); const auto source = input.at("desiredSnapshot");
    input["evidenceSnapshots"] = Json::array(); for (unsigned i = 0; i < 27; ++i) { auto evidence = source; evidence["sourceName"] = "source-" + std::to_string(i); input["evidenceSnapshots"].array_items().push_back(std::move(evidence)); }
    const auto result = SemanticEnvironment::adoptedDirect().project(input); Assert::IsTrue(std::holds_alternative<OperationFailure>(result));
    Assert::IsTrue(std::get<OperationFailure>(result).message.find("count") != std::string::npos);
}
TEST_METHOD(NativeExclusiveLeaseUsesOwnedHandleAndBlocksOtherWriters) {
    TemporaryDirectory directory; const auto path = directory.path("target.json"); DefaultFileSystem fs, other; Assert::IsTrue(fs.writeFileExclusive(path, "before"));
    Assert::ExpectException<std::invalid_argument>([&] { (void)fs.readFile(path + std::string("\0suffix", 7)); });
    auto lease = fs.acquireWriteLease(path); Assert::IsTrue(static_cast<bool>(lease)); Assert::ExpectException<std::system_error>([&] { (void)other.acquireWriteLease(path); });
    Assert::ExpectException<std::system_error>([&] { other.writeFile(path, "foreign"); }); fs.writeFile(path, "owned"); Assert::AreEqual(std::string("owned"), fs.readFile(path));
    bool threadRejected = false; std::thread foreign([&] { try { fs.writeFile(path, "foreign-thread"); } catch (const std::runtime_error&) { threadRejected = true; } }); foreign.join(); Assert::IsTrue(threadRejected);
    lease.reset(); other.writeFile(path, "released"); Assert::AreEqual(std::string("released"), fs.readFile(path));
}
TEST_METHOD(NativeHardlinkIdentityAndUniqueBinaryBackupAreActual) {
    TemporaryDirectory directory; auto fs = std::make_shared<DefaultFileSystem>(); const auto path = directory.path("target.bin"), alias = directory.path("alias.bin");
    const std::string original("\xEF\xBB\xBF{ }\r\n\0tail", 14); Assert::IsTrue(fs->writeFileExclusive(path, original)); Assert::IsFalse(fs->writeFileExclusive(path, "overwrite"));
    std::filesystem::create_hard_link(directory.root / "target.bin", directory.root / "alias.bin"); Assert::AreEqual(fs->pathIdentity(path), fs->pathIdentity(alias));
    BackupManager backup(fs); const auto first = backup.createBackup(path), second = backup.createBackup(path); Assert::IsTrue(first != second); Assert::AreEqual(original, fs->readFile(first));
    Assert::IsTrue(fs->pathIdentity(first) != fs->pathIdentity(path)); auto lease = fs->acquireWriteLease(path); fs->writeFile(path, "changed"); Assert::IsTrue(backup.restoreBackup(first, path)); Assert::AreEqual(original, fs->readFile(path));
}
TEST_METHOD(NativeCaptureAndSemanticRepairPreserveUnapprovedMetadataAndRawBackup) {
    TemporaryDirectory directory; auto fs = std::make_shared<DefaultFileSystem>(); const auto path = directory.path("target.json"), audit = directory.path("audit.json");
    const std::string raw = " \r\n{\"protected\":{\"mode\":\"unchanged\"},\"state_vector\":[1,1,1,1,0,0,0,0,0]}\r\n"; Assert::IsTrue(fs->writeFileExclusive(path, raw));
    auto adapter = std::make_shared<JsonConfigAdapter>(fs); const auto input = actual(bindCapturedNativeTarget(Testing::repairInput(), path, *fs, *adapter));
    auto env = std::make_shared<SemanticEnvironment>(SemanticEnvironment::adoptedDirect()); const auto planned = actual(env->plan(input)); Assert::IsTrue(planned.expectedDocument.at("protected") == Json::parse(raw).at("protected"));
    HealingEngine engine(adapter, std::make_shared<BackupManager>(fs), fs, env); const auto result = engine.healSemantic(path, input, audit);
    if (!result.success) Assert::Fail(std::wstring(result.message.begin(), result.message.end()).c_str());
    Assert::IsTrue(result.backupPath.has_value()); Assert::AreEqual(raw, fs->readFile(*result.backupPath)); Assert::IsTrue(Json::parse(fs->readFile(path)).at("protected") == Json::parse(raw).at("protected"));
}
TEST_METHOD(NativeErrorCodeIsRecordedOnlyFromActualSystemError) {
    TemporaryDirectory directory; DefaultFileSystem fs;
    try { (void)fs.readFile(directory.path("missing.json")); Assert::Fail(L"Expected actual missing-file error"); }
    catch (const std::system_error& error) { const auto result = operationFailureFromException(OperationPhase::Project, OperationCode::StorageFailure, error); Assert::IsTrue(result.evidence.at("nativeError").at("value") == Json(error.code().value())); Assert::IsTrue(error.code().value() != 0); }
}
};
} // namespace AeostaraCoreTests
