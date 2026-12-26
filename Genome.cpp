#include "Genome.h"
#include <algorithm>
#include <iterator>
#include <random>

namespace {
    constexpr GeneGroup ABILITY = GeneGroup::AbilityPct;
    constexpr GeneGroup NONE = GeneGroup::None;
}

inline constexpr GeneSpec GENE_TABLE[] = {
    /* Radius        */ { &CellTraits::radius,        0.5f,  5.0f,  0.1f,  1.0f,  5.0f,   NONE    },
    /* ConsumerPct   */ { &CellTraits::consumerPct,   0.0f, 100.0f, 10.0f, 30.0f, 80.0f,  ABILITY },
    /* ProducerPct   */ { &CellTraits::producerPct,   0.0f, 100.0f, 10.0f,  0.0f, 30.0f,  ABILITY },
    /* StoragePct    */ { &CellTraits::storagePct,    0.0f, 100.0f, 10.0f,  0.0f, 20.0f,  ABILITY },
    /* SensorPct     */ { &CellTraits::sensorPct,     0.0f, 100.0f, 10.0f, 25.0f, 70.0f,  ABILITY },
    /* MotorPct      */ { &CellTraits::motorPct,      0.0f, 100.0f, 10.0f, 15.0f, 60.0f,  ABILITY },
    /* SenseRange    */ { &CellTraits::senseRange,    1.0f, 121.0f, 10.0f, 20.0f,120.0f,  NONE    },
    /* MetabolismRate*/ { &CellTraits::metabolismRate,0.1f,  3.0f,  0.1f,  0.2f,  1.5f,   NONE    },
};
static_assert(std::size(GENE_TABLE) == static_cast<size_t>(TraitId::Count));

Genome::Genome() {
    cellTraits.emplace_back();
}


void Genome::randomize(std::mt19937 &rng) {
    cellTraits.resize(1);
    for (auto& slot : cellTraits) {
        for(size_t i = 0; i < static_cast<size_t>(TraitId::Count); ++i) {
            const GeneSpec& spec = GENE_TABLE[i];
            slot.*(spec.field) = std::uniform_real_distribution<float>(spec.randomMin, spec.randomMax)(rng);
        }

        std::uniform_int_distribution<int> channelDist(60, 255);
        slot.color = sf::Color(channelDist(rng), channelDist(rng), channelDist(rng));
        normalizeSlot(slot);
    }
}

void Genome::mutate(std::mt19937& rng, float mutationRate) {
    std::bernoulli_distribution mutationDist(mutationRate);
    for (auto& slot : cellTraits) {
        for (size_t i = 0; i < static_cast<size_t>(TraitId::Count); ++i) {
            const GeneSpec& spec = GENE_TABLE[i];
            if (!mutationDist(rng)) {
                continue;
            }
            float& value = slot.*(spec.field);
            value += std::uniform_real_distribution<float>(-spec.mutDelta, spec.mutDelta)(rng);
            value = std::clamp(value, spec.min, spec.max);
            
        }
        normalizeSlot(slot);
    }
}

void Genome::normalizeSlot(CellTraits& slot) {
    float sum = 0.0f;
    for (size_t i = 0; i < static_cast<size_t>(TraitId::Count); ++i) {
        const GeneSpec& spec = GENE_TABLE[i];
        if (spec.group == GeneGroup::AbilityPct) {
            sum += slot.*(spec.field);
        }
    }
    if (sum <= 0.0f) {
        return;
    }
    const float scale = 100.0f / sum;
    for (size_t i = 0; i < static_cast<size_t>(TraitId::Count); ++i) {
        const GeneSpec& spec = GENE_TABLE[i];
        if (spec.group == GeneGroup::AbilityPct) {
            slot.*(spec.field) *= scale;
        }
    }
}

std::vector<float> Genome::normalizedTraitVector(size_t slotIndex) const {
    std::vector<float> out;
    if (slotIndex >= cellTraits.size()) {
        return out;
    }
    const CellTraits& slot = cellTraits[slotIndex];
    out.reserve(static_cast<size_t>(TraitId::Count));
    for (size_t i = 0; i < static_cast<size_t>(TraitId::Count); ++i) {
        const GeneSpec& spec = GENE_TABLE[i];
        const float value = slot.*(spec.field);
        out.push_back((value - spec.min) / (spec.max - spec.min));
    }
    return out;
}

std::vector<CellTraits> Genome::develop() const {
    std::vector<CellTraits> phenotype = cellTraits;
    if (phenotype.empty()) {
        phenotype.emplace_back();
    }
    for (auto& traits : phenotype) {
        normalizeSlot(traits);
        traits.senseRange = std::max(1.0f, std::min(
            121.0f * std::sqrt(traits.sensorPct / 100.0f), traits.senseRange));
        const float normalized = traits.senseRange * traits.sensorPct / 12000.0f;
        constexpr float TAU = 6.2831853f;
        traits.FOV = std::clamp(TAU * (1.0f - normalized), 0.3f, TAU);
    }
    return phenotype;
}