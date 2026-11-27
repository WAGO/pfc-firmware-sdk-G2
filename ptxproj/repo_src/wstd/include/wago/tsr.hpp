//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// This file is part of project pfc-wstd.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
///  \file
///
///  \brief    WAGO TSR connector for unit tests.
///
///  \author   WAGO GmbH & Co. KG
///-----------------------------------------------------------------------------


#ifndef WAGO_TSR_HPP
#define WAGO_TSR_HPP

#include <cassert>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

namespace wago::test {

/// Default team name for TSR metadata. Can be overridden by set_team().
extern std::string_view const tsr_default_team;

///
/// TSR connector for unit tests.
///
/// This class provides a builder-style interface to attach TSR metadata to unit tests.
/// TSR metadata is printed to stdout during test execution in an XML-like format that can
/// be parsed by downstream tooling to trace test results back to requirements.
///
/// A TSR object must be constructed via the factory method build_tsr(), configured through
/// the fluent setter interface, and finalized by calling apply(). Failing to call apply()
/// before destruction triggers an assertion failure, ensuring that TSR metadata is never
/// silently lost.
///
/// TSR output can be suppressed at compile time by defining DISABLE_TSR_OUTPUT=1.
///
/// @code
/// #include <wago/tsr.hpp>
///
/// wago::tsr::build_tsr("TSR-001")
///     .set_objective("Verify correct initialization")
///     .set_description("Ensures the module initializes without errors")
///     .link_item("WAT-1234")
///     .apply();
/// @endcode
///
class tsr
{
public:
    ///
    /// Destructor.
    /// Asserts that apply() has been called before destruction. If the TSR was not applied,
    /// the test metadata would be lost, which indicates a programming error.
    ///
    ~tsr()
    {
        assert(applied && "TSR was not applied");
    }

    tsr(const tsr&) = delete;
    tsr& operator=(const tsr&) = delete;
    tsr(tsr&&) = default;
    tsr& operator=(tsr&&) = default;

    ///
    /// Factory method to create a new TSR instance.
    /// @param tsr_id - unique identifier for this test specification report entry.
    /// @return A new tsr instance ready for configuration.
    ///
    static tsr build_tsr(std::string_view tsr_id) { return tsr(tsr_id); }

    ///
    /// Sets the team responsible for this test.
    /// @param tsr_team - name of the team.
    /// @return Reference to this object for method chaining.
    ///
    tsr& set_team(std::string_view tsr_team)
    {
        assert(!applied && "TSR has been applied already and thus cannot be modified anymore");
        team = tsr_team.empty() ? tsr_default_team : tsr_team;
        return *this;
    }

    ///
    /// Sets the test objective.
    /// The objective describes what the test aims to verify at a high level.
    /// @param tsr_objective - brief description of the test objective.
    /// @return Reference to this object for method chaining.
    ///
    tsr& set_objective(std::string_view tsr_objective)
    {
        assert(!applied && "TSR has been applied already and thus cannot be modified anymore");
        objective = tsr_objective;
        return *this;
    }

    ///
    /// Sets an optional detailed description for this test.
    /// @param tsr_description - detailed description of the test.
    /// @return Reference to this object for method chaining.
    ///
    tsr& set_description(std::string_view tsr_description)
    {
        assert(!applied && "TSR has been applied already and thus cannot be modified anymore");
        description = tsr_description;
        return *this;
    }

    ///
    /// Links a single requirement item to this TSR.
    /// The item ID must start with one of the known prefixes:
    /// - "WAT-" maps to project "WAT"
    /// - "PTX-" maps to project "ptxdist"
    /// - "YBP-" maps to project "YoctoBasedPlatform"
    ///
    /// An assertion failure is triggered if the prefix is not recognized.
    /// @param item_id - requirement item identifier (e.g. "WAT-1234").
    /// @return Reference to this object for method chaining.
    ///
    tsr& link_item(std::string_view item_id)
    {
        assert(!applied && "TSR has been applied already and thus cannot be modified anymore");
        std::string project_id = check_prefix(item_id);
        requirement_links.push_back(project_id + "/" + std::string(item_id));
        return *this;
    }

    ///
    /// Links multiple requirement items to this TSR.
    /// @param item_ids - vector of requirement item identifiers.
    /// @return Reference to this object for method chaining.
    /// @see link_item(std::string_view)
    ///
    tsr& link_item(std::vector<std::string_view> item_ids)
    {
        for (auto const& item_id : item_ids) {
            (void)link_item(item_id);
        }
        return *this;
    }

    ///
    /// Finalizes the TSR and emits metadata to stdout.
    /// Must be called exactly once. Calling apply() more than once triggers an assertion failure.
    /// @param disable_output - check whether output will be suppressed.
    ///
    void apply(bool disable_output = false)
    {
        assert(!applied && "TSR has been applied already");

        if (!disable_output)
        {
            std::cout     << "<tsr-id>"          << id          << "</tsr-id>"          << std::endl;
            std::cout     << "<tsr-team>"        << team        << "</tsr-team>"        << std::endl;
            if (!objective.empty())
                std::cout << "<tsr-objective>"   << objective   << "</tsr-objective>"   << std::endl;

            if (!description.empty())
                std::cout << "<tsr-description>" << description << "</tsr-description>" << std::endl;

            if (!requirement_links.empty())
            {
                std::cout << "<tsr-requirement-link>";
                for (std::size_t i = 0; i < requirement_links.size(); i++)
                {
                    if (i > 0) {
                        std::cout << "; ";
                    }
                    std::cout << requirement_links[i];
                }
                std::cout << "</tsr-requirement-link>" << std::endl;
            }
        }

        applied = true;
    }

private:
    explicit tsr(std::string_view tsr_id)
        : applied(false)
        , id(tsr_id)
        , team(tsr_default_team)
    {}

    std::string check_prefix(std::string_view item_id)
    {
        if (item_id.substr(0, 4) == "WAT-")
            return "WAT";
        else if (item_id.substr(0, 4) == "PTX-")
            return "ptxdist";
        else if (item_id.substr(0, 4) == "YBP-")
            return "YoctoBasedPlatform";

        std::cerr << "Requirement link ID '" << item_id
                  << "' does not start with a known prefix (WAT/PTX/YBP)" << std::endl;
        assert(false && "Requirement link ID does not start with a known prefix");
        return {};
    }

    bool applied;
    std::string_view id;
    std::string_view team;
    std::string_view objective;
    std::string_view description;
    std::vector<std::string> requirement_links;
};


} // namespace wago::test

#endif // WAGO_TSR_HPP
