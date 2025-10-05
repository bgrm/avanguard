#pragma once

#include "../coorIterator.hpp"

#include <vector>
#include <map>
#include <functional>
#include <cstdint>
#include <optional>
#include <ranges>

using CoorsSet = std::vector <FieldCoors>;

class FieldSetUniverse
{
public:
    struct FieldSet
    {
        using Bound_t = int8_t;
        using Ref = std::reference_wrapper < FieldSet >;
        using CRef = std::reference_wrapper < const FieldSet >;
        
        FieldSet(const CoorsSet& fields);

        void addGuard(const FieldCoors& guardCoors, int guardCoins);
        bool constrictBounds(Bound_t a, Bound_t b);

        std::pair <Bound_t, Bound_t> sumRebounds(const FieldSet& other) const;
        std::pair <Bound_t, Bound_t> complementRebounds(const FieldSet& overset) const;

        bool containedIn(const FieldSet& other) const;
        bool disjointWith(const FieldSet& other) const;
        bool operator== (const FieldSet& other) const;

        CoorsSet operator|(const FieldSet& other) const;
        CoorsSet operator%(const FieldSet& outer) const;


        const CoorsSet fields;
        
        Bound_t lowerBound = 0;
        Bound_t upperBound = 8;
        bool onQ = false;
        CoorsSet guards;
    };

    using Universe_t = std::map <CoorsSet, FieldSet>;
    using UniverseValues_t = std::ranges::values_view<std::ranges::ref_view<Universe_t>>;

    FieldSet& sum(const FieldSet& a, const FieldSet& b);
    FieldSet& complement(const FieldSet& subset, const FieldSet& overset);
    void forAllSubsets(FieldSet& set, std::function <void(FieldSet& )> f);
    
    std::optional <FieldSet::CRef> fieldOptional(int i, int j) const;
    FieldSet& operator[](const CoorsSet& coorsSet);
    UniverseValues_t elements();

private:
    Universe_t universe;
};
