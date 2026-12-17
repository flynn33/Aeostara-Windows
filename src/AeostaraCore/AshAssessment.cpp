// Aeostara
// Copyright (c) 2026 James Daley, Raven Forge Software.
// SPDX-License-Identifier: Apache-2.0
#include "AeostaraCore/SemanticMapping.h"
#include "AeostaraCore/BaseContracts.h"
#include <algorithm>
#include <array>
#include <set>

namespace Aeostara {
namespace {
std::string padded(unsigned index, std::size_t width) {
    auto digits = std::to_string(index);
    return std::string(width - digits.size(), '0') + digits;
}

unsigned indexOf(const AshState& state) {
    unsigned index = 0;
    for (const auto bit : state) {
        if (bit > 1) throw std::invalid_argument("Expected exactly nine binary coordinates");
        index = (index << 1) | bit;
    }
    return index;
}

AshState difference(const AshState& a, const AshState& b) {
    AshState result{};
    for (std::size_t i = 0; i < result.size(); ++i) result[i] = static_cast<unsigned char>(a[i] ^ b[i]);
    return result;
}

unsigned rankOf(const AshState& codeword) {
    const auto& words = canonicalCodewords();
    const auto it = std::find(words.begin(), words.end(), codeword);
    if (it == words.end()) throw std::invalid_argument("Mask does not belong to the APS 2.0 code");
    return static_cast<unsigned>(it - words.begin());
}

bool validContext(const Json& context) {
    try {
        BaseContracts::validate_contract(BaseContracts::ContractKind::OperationalContext, context);
        const auto& preferred = context.at("preferred_state");
        const auto& targets = context.at("allowed_stable_states").array_items();
        if (!preferred.is_null() && std::find(targets.begin(), targets.end(), preferred) == targets.end()) return false;
        const auto& policy = context.at("fallback_policy_instance");
        const auto* order = policy.at("policy_id") == Json("FALLBACK-STATE-002") ? "verification_sequence" : "configured_rank";
        std::set<std::string> seen;
        for (const auto& row : policy.at("candidates").array_items()) {
            if (!row.at(order).is_integer_token() || !seen.insert(row.at("state").string_value()).second) return false;
        }
        return true;
    } catch (const BaseContracts::ContractError&) { return false; }
    catch (const JsonError&) { return false; }
}

bool currentAssessment(const Json& record, const Json& context) {
    if (!record.contains("state") || !record.at("state").contains("state_signature")) return false;
    const auto& state = record.at("state");
    if (!state.contains("realm_index") || !state.at("realm_index").is_integer_token() ||
        !state.contains("bits") || !state.at("bits").is_array()) return false;
    for (const auto& bit : state.at("bits").array_items()) if (!bit.is_integer_token()) return false;
    return record == assessState(state.at("state_signature"), context, "NORMAL");
}
} // namespace

std::string stateSignature(const AshState& state) {
    (void)indexOf(state);
    std::string result;
    for (const auto bit : state) result.push_back(static_cast<char>('0' + bit));
    return result;
}

std::string realmID(const AshState& state) { return "APS-REALM-" + padded(indexOf(state), 3); }
std::string codewordID(const AshState& word) { return "APS-CW-" + padded(rankOf(word), 2); }
std::string transitionID(const AshState& word) { return "APS-TRANSITION-CW-" + padded(rankOf(word), 2); }

std::string orbitID(const AshState& state) {
    // Visit cosets in ascending representative order. A representative's
    // numeric value is not necessarily its orbit rank.
    static const auto ranks = [] {
        std::array<unsigned, 512> table{};
        table.fill(512);
        unsigned rank = 0;
        for (unsigned x = 0; x < table.size(); ++x) {
            if (table[x] != 512) continue;
            for (const auto& word : canonicalCodewords()) table[x ^ indexOf(word)] = rank;
            ++rank;
        }
        return table;
    }();
    return "APS-ORBIT-" + padded(ranks[indexOf(state)], 2);
}

Json assessState(const Json& candidate, const Json& context, const Json& runtimeMode) {
    Json result{{"input_status", "MALFORMED"}, {"status", "MALFORMED_INPUT"}, {"state", nullptr},
        {"assessment_blocked", true}, {"state_class", nullptr}, {"category", nullptr},
        {"operational_context_id", nullptr}, {"context_digest", nullptr}, {"runtime_mode", nullptr},
        {"candidate_targets", Json::array()}, {"selected_target", nullptr}, {"codeword_id", nullptr}, {"delta", nullptr}};
    AshState state{};
    try { state = parseAshState(candidate); }
    catch (const std::invalid_argument&) { return result; }
    const auto signature = stateSignature(state);
    result["input_status"] = "WELL_FORMED";
    result["status"] = "WELL_FORMED_REALM";
    result["state"] = Json{{"bits", stateJson(state)}, {"state_signature", signature}, {"realm_index", indexOf(state)},
                           {"realm_id", realmID(state)}, {"orbit_id", orbitID(state)}};
    if (!validContext(context)) return result;

    SystemClass cls;
    if (runtimeMode == Json("SAFE_HALT")) cls = SystemClass::SafeHalt;
    else if (runtimeMode == Json("FAILED")) cls = SystemClass::Failed;
    else if (runtimeMode == Json("CONTAINED")) cls = SystemClass::Contained;
    else if (runtimeMode != Json("NORMAL")) return result;
    else {
        const auto& allowed = context.at("allowed_stable_states").array_items();
        if (std::find(allowed.begin(), allowed.end(), Json(signature)) != allowed.end()) cls = SystemClass::Stable;
        else {
            const auto& words = canonicalCodewords();
            std::vector<std::string> targets;
            for (const auto& target : allowed) {
                const auto delta = difference(state, parseAshState(target));
                if (std::find(words.begin(), words.end(), delta) != words.end()) targets.push_back(target.string_value());
            }
            std::sort(targets.begin(), targets.end());
            result["candidate_targets"] = targets;
            const auto& preferred = context.at("preferred_state");
            if (targets.empty()) cls = SystemClass::Degraded;
            else if (targets.size() > 1 && (preferred.is_null() ||
                        !std::binary_search(targets.begin(), targets.end(), preferred.string_value()))) cls = SystemClass::Unstable;
            else {
                cls = SystemClass::Correctable;
                const auto& target = targets.size() == 1 ? targets.front() : preferred.string_value();
                const auto delta = difference(state, parseAshState(target));
                result["selected_target"] = target;
                result["codeword_id"] = codewordID(delta);
                result["delta"] = stateSignature(delta);
            }
        }
    }
    result["assessment_blocked"] = false;
    result["state_class"] = to_string(cls);
    result["category"] = to_string(recoveryForClass(cls));
    result["operational_context_id"] = context.at("context_id");
    result["context_digest"] = sha256(context.dump());
    result["runtime_mode"] = runtimeMode;
    return result;
}

std::string verifyCorrection(const Json& assessment, const Json& context, const Json& observed) {
    if (!assessment.contains("state_class") || assessment.at("state_class") != Json("CORRECTABLE") ||
        !validContext(context)) return "NOT_APPLICABLE";
    if (!currentAssessment(assessment, context)) return "RECOVERY_FAILED";
    const auto observedAssessment = assessState(observed, context, "NORMAL");
    if (observedAssessment.at("state_class") != Json("STABLE") ||
        observedAssessment.at("state").at("state_signature") != assessment.at("selected_target")) return "RECOVERY_FAILED";
    return "RECOVERED";
}

Json selectFallback(const Json& assessment, const Json& context) {
    Json result{{"outcome", "NOT_APPLICABLE"}, {"replacement", nullptr}, {"reassessment", nullptr}};
    if (!assessment.contains("state_class") || assessment.at("state_class") != Json("DEGRADED")) return result;
    result["outcome"] = "ESCALATE_TO_CONTAINMENT";
    if (!currentAssessment(assessment, context)) return result;
    const auto& instance = context.at("fallback_policy_instance");
    const auto& candidates = instance.at("candidates").array_items();
    if (candidates.empty()) return result;
    const bool descending = instance.at("policy_id") == Json("FALLBACK-STATE-002");
    const auto* order = descending ? "verification_sequence" : "configured_rank";
    const auto selected = std::min_element(candidates.begin(), candidates.end(), [&](const Json& a, const Json& b) {
        const int cmp = a.at(order).compare_number(b.at(order));
        if (cmp == 0) return a.at("state").string_value() < b.at("state").string_value();
        return descending ? cmp > 0 : cmp < 0;
    });
    const auto& replacement = selected->at("state");
    const auto cls = assessState(replacement, context, "NORMAL").at("state_class");
    result["reassessment"] = cls;
    if (cls == Json("STABLE") || cls == Json("CORRECTABLE") || cls == Json("UNSTABLE")) {
        result["outcome"] = "RECOVERED_VIA_FALLBACK_REPLACEMENT";
        result["replacement"] = replacement;
    }
    return result;
}
} // namespace Aeostara
