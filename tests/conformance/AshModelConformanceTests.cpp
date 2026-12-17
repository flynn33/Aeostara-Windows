// Aeostara
// Copyright (c) 2026 James Daley, Raven Forge Software.
// SPDX-License-Identifier: Apache-2.0
#include "AeostaraCore/IAshBindingProvider.h"
#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <iostream>
#include <iterator>
#include <set>
#include <stdexcept>
#include <string>

namespace {
using namespace Aeostara;

void require(bool condition, const std::string& reason) {
    if (!condition) throw std::runtime_error(reason);
}

template<class T> Json success(OperationAttempt<T> result) {
    if (const auto* failure = std::get_if<OperationFailure>(&result))
        throw std::runtime_error(failure->message);
    return std::get<T>(result).value();
}

std::string signature(unsigned value) { return std::bitset<9>(value).to_string(); }

Json bits(unsigned value) {
    auto out = Json::array();
    for (const char ch : signature(value)) out.push_back(ch - '0');
    return out;
}

std::string rankID(unsigned rank) { return std::to_string(100 + rank).substr(1); }

Json state(unsigned value) {
    const auto coordinates = bits(value);
    return {{"stateID", "APS-REALM-" + std::to_string(1000 + value).substr(1)},
        {"coordinates", coordinates}, {"canonicalHash", sha256(coordinates.dump())},
        {"sourceReference", "test:ash-model-1.1.0"}};
}

// Derive rank order without using the implementation table or its indexing helpers.
std::array<unsigned, 16> generate() {
    constexpr std::array generators{0b111100000u, 0b110011000u, 0b101010100u, 0b100110001u};
    std::array<unsigned, 16> masks{};
    for (unsigned message = 0; message < masks.size(); ++message)
        for (unsigned i = 0; i < generators.size(); ++i)
            if ((message & (8u >> i)) != 0) masks[message] ^= generators[i];
    std::sort(masks.begin(), masks.end());
    require(masks[9] == 305 && !std::binary_search(masks.begin(), masks.end(), 306u), "Transposed x8/x9");
    unsigned pairs4 = 0, pairs8 = 0;
    Json table = Json::array();
    for (unsigned i = 0; i < masks.size(); ++i) {
        const auto word = masks[i];
        require(stateJson(canonicalCodewords().at(i)) == bits(word), "Wrong word at rank " + rankID(i));
        require((word & 2u) == 0 && std::popcount(word) % 4 == 0, "Noncanonical mask");
        table.push_back(bits(word));
        for (unsigned j = 0; j < i; ++j) {
            const auto distance = std::popcount(word ^ masks[j]);
            if (distance == 4) ++pairs4;
            if (distance == 8) ++pairs8;
        }
    }
    require(pairs4 == 112 && pairs8 == 8, "Expected 16 distinct words at distances 4 and 8");
    require(sha256(table.dump()) == "75e5d01a2a6909c36295a08733c2a89feb6dfd76944a75e3ec70fdbd20c6de65",
            "ASH-Model table digest differs");
    return masks;
}

void transitions() {
    const auto masks = generate();
    auto registry = Json::array();
    for (unsigned rank = 0; rank < masks.size(); ++rank) {
        const auto suffix = rankID(rank);
        const Json rule{{"ruleID", "ASH-CODEWORD-STRUCTURE-001"}, {"ruleFamily", "ASH-CODEWORD"},
            {"sourceReference", "https://github.com/flynn33/ASH-Pattern-System/blob/72b0a4e3dbf1f16f04c4a97a2f4626d8ddc48123/specs/core/codeword-set.pseudo.md"}};
        const Json definition{{"transitionID", "APS-TRANSITION-CW-" + suffix}, {"codewordReference", "APS-CW-" + suffix},
            {"preconditions", Json::array({"FULL_NINE_BINARY_STATE", "CANONICAL_CODEWORD"})}, {"diagnosticRules", Json::array({rule})}};
        registry.push_back(Json{{"definition", definition}, {"codeword", bits(masks[rank])}, {"sourceReference", "test:ash-model-1.1.0"}});
    }
    std::array<unsigned, 512> representatives{};
    std::set<unsigned> distinct;
    for (unsigned x = 0; x < representatives.size(); ++x) {
        representatives[x] = x;
        for (const auto mask : masks) representatives[x] = std::min(representatives[x], x ^ mask);
        distinct.insert(representatives[x]);
    }
    require(distinct.size() == 32, "Expected 32 orbits");
    const auto environment = SemanticEnvironment::adoptedDirect();
    for (unsigned x = 0; x < representatives.size(); ++x) {
        // Retain references for a complete row within the provider's 64-chain budget.
        const AshBindingProvider provider(environment, Json{{"transitionRegistry", registry}});
        const BaseContracts::AshState input(state(x));
        const auto realm = success(provider.resolveRealmIdentity(input));
        require(realm.at("realmID") == input.value().at("stateID") && realm.at("stateReference") == Json(signature(x)),
                "Realm encoding mismatch at " + signature(x));
        const auto structural = success(provider.evaluateAdmissibility(input));
        const auto rank = static_cast<unsigned>(std::distance(distinct.begin(), distinct.find(representatives[x])));
        require(structural.at("status") == Json("WELL_FORMED_REALM") &&
                structural.at("stateReference") == Json(signature(x)) &&
                structural.at("orbitReference") == Json("APS-ORBIT-" + rankID(rank)), "Structural mismatch at " + signature(x));
        for (unsigned i = 0; i < masks.size(); ++i) {
            const auto& entry = registry.at(i);
            const BaseContracts::TransitionDefinition definition(entry.at("definition"));
            const auto& id = definition.value().at("transitionID");
            const auto target = state(x ^ masks[i]);
            const Json request{{"transformationID", id}, {"inputState", input.value()}, {"outputState", target},
                               {"codeword", entry.at("codeword")}, {"diagnosticReference", structural.at("diagnosticReference")}};
            const auto direct = success(provider.applyCodewordTransformation(BaseContracts::CodewordTransformation(request)));
            const auto resolved = success(provider.resolveTransition(input, definition));
            for (const auto* result : {&direct, &resolved}) {
                const auto& output = result->at("outputState");
                require(result->at("inputState") == input.value() && result->at("transitionID") == id &&
                        output.at("coordinates") == target.at("coordinates") && output.at("stateID") == target.at("stateID") &&
                        output.at("canonicalHash") == target.at("canonicalHash"),
                        "Transition mismatch at " + signature(x) + " rank " + rankID(i));
            }
            if (x == 0 && masks[i] == 305) {
                auto old = request;
                old["codeword"] = bits(306);
                old["outputState"] = state(306);
                bool rejected = false;
                try { (void)BaseContracts::CodewordTransformation(old); }
                catch (const BaseContracts::ContractError&) { rejected = true; }
                require(rejected, "306 accepted as a mask");
            }
        }
    }
}

Json context() {
    return {{"context_version", "1"}, {"registry_versions", Json{{"aps", "2.0"}}},
        {"propagation_risk_policy", "block"}, {"containment_policy", "restrict"}, {"halt_policy", "terminal"},
        {"context_id", "aeostara-fixture"}, {"allowed_stable_states", Json::array({"000000000"})}, {"preferred_state", nullptr},
        {"fallback_policy_instance", Json{{"policy_id", "FALLBACK-STATE-999"}, {"candidates", Json::array()}}}};
}

void assessment() {
    auto profile = context();
    const auto assess = [&](const Json& candidate, const char* mode, const char* cls, const char* category) {
        auto record = assessState(candidate, profile, mode);
        (void)BaseContracts::StateAssessment(record);
        require(record.at("state_class") == Json(cls) && record.at("category") == Json(category),
                "Class or recovery category mismatch for " + candidate.dump() + " in " + mode);
        return record;
    };
    assess(bits(0), "NORMAL", "STABLE", "NO_ACTION");
    assess(bits(0), "CONTAINED", "CONTAINED", "CONTAINMENT_ACTIVE");
    assess(bits(0), "FAILED", "FAILED", "EXTERNAL_ESCALATION_REQUIRED");
    assess(bits(0), "SAFE_HALT", "SAFE_HALT", "TERMINAL_NO_RECOVERY");
    const auto unique = assess(bits(305), "NORMAL", "CORRECTABLE", "APPLY_CORRECTION");
    require(unique.at("codeword_id") == Json("APS-CW-09") && unique.at("delta") == Json("100110001") &&
            unique.at("context_digest") == Json("1d36c10701764f865c15ddcbea7cd243dec2eae5f994cd32a15f657b1df9c555"),
            "Wrong rank, delta or context digest");
    require(verifyCorrection(unique, profile, bits(0)) == "RECOVERED" &&
            verifyCorrection(unique, profile, bits(305)) == "RECOVERY_FAILED", "Post-state check failed");
    auto forged = unique;
    forged["delta"] = signature(306);
    require(verifyCorrection(forged, profile, bits(0)) == "RECOVERY_FAILED", "Forged delta accepted");
    profile["allowed_stable_states"] = Json::array({"001100101", "000000000"});
    const auto unresolved = assess(signature(305), "NORMAL", "UNSTABLE", "TARGET_RESOLUTION_REQUIRED");
    require(unresolved.at("candidate_targets") == Json::array({"000000000", "001100101"}) &&
            unresolved.at("selected_target").is_null() && unresolved.at("delta").is_null() &&
            unresolved.at("codeword_id").is_null() && verifyCorrection(unresolved, profile, bits(0)) == "NOT_APPLICABLE",
            "Target inferred from candidate order");
    const auto env = SemanticEnvironment::adoptedDirect();
    const BaseContracts::AshState subject(state(305));
    const AshBindingProvider structural(env, Json::object());
    const auto diagnostic = BaseContracts::StateValidityDiagnostic(success(structural.diagnoseState(subject)));
    require(std::holds_alternative<OperationFailure>(structural.classifyState(diagnostic)), "Structural check fabricated class");
    const AshBindingProvider ambiguous(env, Json{{"operationalContext", profile}, {"runtimeMode", "NORMAL"}});
    require(success(ambiguous.classifyState(diagnostic)) == Json("UNSTABLE"), "Provider resolved an ambiguous target");
    const AshBindingProvider terminal(env, Json{{"operationalContext", profile}, {"runtimeMode", "SAFE_HALT"}});
    require(success(terminal.classifyState(diagnostic)) == Json("SAFE_HALT"), "Terminal policy not retained");
    const Json blocked{{"transformationID", "APS-TRANSITION-CW-09"}, {"inputState", subject.value()}, {"outputState", state(0)},
        {"codeword", bits(305)}, {"diagnosticReference", success(terminal.evaluateAdmissibility(subject)).at("diagnosticReference")}};
    const auto stopped = terminal.applyCodewordTransformation(BaseContracts::CodewordTransformation(blocked));
    require(std::holds_alternative<OperationFailure>(stopped) && !std::get<OperationFailure>(stopped).mutationMayHaveOccurred(),
            "Explicit SAFE_HALT allowed a transition");
    profile["preferred_state"] = "000000000";
    const auto selected = assess(signature(305), "NORMAL", "CORRECTABLE", "APPLY_CORRECTION");
    require(verifyCorrection(selected, profile, bits(0)) == "RECOVERED" &&
            verifyCorrection(selected, profile, "001100101") == "RECOVERY_FAILED" &&
            verifyCorrection(unique, profile, bits(0)) == "RECOVERY_FAILED", "Wrong target or stale context accepted");
    profile["preferred_state"] = "111111111";
    require(assessState(bits(0), profile, "NORMAL").at("assessment_blocked") == Json(true), "Invalid preference accepted");
    profile = context();
    require(assessState(bits(0), profile, "UNKNOWN").at("category").is_null(), "Unknown mode classified");
    for (const Json& malformed : {Json("001"), Json("11111111x"), Json::parse("[0,0,0,0,0,0,0,0,true]"),
                                  Json::parse("[0,0,0,0,0,0,0,0,1.0]")}) {
        const auto result = assessState(malformed, profile, "NORMAL");
        require(result.at("state").is_null() && result.at("state_class").is_null() && result.at("category").is_null(),
                "Malformed coordinate assigned a realm or class");
    }
    const auto degraded = assess(bits(306), "NORMAL", "DEGRADED", "FALLBACK_REQUIRED");
    require(selectFallback(degraded, profile).at("outcome") == Json("ESCALATE_TO_CONTAINMENT"), "Policy 999 failed");
    for (const bool descending : {false, true}) {
        const auto* key = descending ? "verification_sequence" : "configured_rank";
        auto& policy = profile["fallback_policy_instance"];
        policy["policy_id"] = descending ? "FALLBACK-STATE-002" : "FALLBACK-STATE-001";
        policy["candidates"] = Json::array({Json{{"state", signature(305)}, {"evidence", "verified-A"}, {key, 7}},
                                             Json{{"state", signature(0)}, {"evidence", "verified-B"}, {key, 3}}});
        const auto current = assess(bits(306), "NORMAL", "DEGRADED", "FALLBACK_REQUIRED");
        const auto result = selectFallback(current, profile);
        require(result.at("replacement") == Json(signature(descending ? 305u : 0u)) &&
                result.at("reassessment") == Json(descending ? "CORRECTABLE" : "STABLE"), "Wrong fallback order or class");
        policy["candidates"].at(0)[key] = 3;
        require(selectFallback(current, profile).at("replacement").is_null(), "Stale fallback context accepted");
        const auto tied = assess(bits(306), "NORMAL", "DEGRADED", "FALLBACK_REQUIRED");
        require(selectFallback(tied, profile).at("replacement") == Json(signature(0)), "Wrong fallback tie break");
        policy["candidates"].at(0)["state"] = signature(0);
        require(assessState(bits(306), profile, "NORMAL").at("assessment_blocked") == Json(true), "Duplicate fallback accepted");
    }
}
} // namespace

int main() {
    try {
        transitions();
        assessment();
        std::cout << "ASH-Model 1.1.0: 512 realms, 32 orbits, 8192 direct and 8192 registered transitions, APS 2.0 assessment and recovery passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
