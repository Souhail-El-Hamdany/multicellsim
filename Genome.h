#pragma once

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <random>


struct CellTraits {
    float radius = 4.0f;
    sf::Color color = sf::Color(255, 255, 255);
    float consumerPct = 50.0f;
    float producerPct = 0.0f;
    float storagePct = 0.0f;
    float sensorPct = 50.0f;
    float motorPct = 0.0f;
    
    float senseRange = 120.0f;
    float FOV = 2.0f * 3.14159f; // 360 degrees in radians
    float metabolismRate = 0.5f;
};

class Genome {
public:
    // Inheritable traits
    CellTraits traits;

    void randomize(std::mt19937& rng) {
        traits.radius = std::uniform_real_distribution<float>(1.0f, 5.0f)(rng);

        // Viable-biased ranges: consumer/sensor/motor carry the unicellular
        // baseline; producer/storage stay small until their mechanics exist.
        traits.consumerPct = std::uniform_real_distribution<float>(30.0f, 80.0f)(rng);
        traits.motorPct = std::uniform_real_distribution<float>(15.0f, 60.0f)(rng);
        traits.producerPct = std::uniform_real_distribution<float>(0.0f, 30.0f)(rng);
        traits.sensorPct = std::uniform_real_distribution<float>(25.0f, 70.0f)(rng);
        traits.storagePct = std::uniform_real_distribution<float>(0.0f, 20.0f)(rng);

        traits.senseRange = std::uniform_real_distribution<float>(20.0f, 120.0f)(rng);
        traits.metabolismRate = std::uniform_real_distribution<float>(0.2f, 1.5f)(rng);

        std::uniform_int_distribution<int> channelDist(60, 255);
        traits.color = sf::Color(channelDist(rng), channelDist(rng), channelDist(rng));

        normalizeAbilityPercentages();
        updateDerivedTraits();
    }

    void mutateCellTraits(std::mt19937& worldRng) {
        std::mt19937& rng = worldRng;
        traits.radius += std::uniform_real_distribution<float>(-0.1f, 0.1f)(rng);
        traits.radius = std::max(0.5f, std::min(5.0f, traits.radius));

        traits.consumerPct += std::uniform_real_distribution<float>(-10.0f, 10.0f)(rng);
        traits.consumerPct = std::max(0.0f, std::min(100.0f, traits.consumerPct));
        traits.motorPct += std::uniform_real_distribution<float>(-10.0f, 10.0f)(rng);
        traits.motorPct = std::max(0.0f, std::min(100.0f, traits.motorPct));
        traits.producerPct += std::uniform_real_distribution<float>(-10.0f, 10.0f)(rng);
        traits.producerPct = std::max(0.0f, std::min(100.0f, traits.producerPct));
        traits.sensorPct += std::uniform_real_distribution<float>(-10.0f, 10.0f)(rng);
        traits.sensorPct = std::max(0.0f, std::min(100.0f, traits.sensorPct));
        traits.storagePct += std::uniform_real_distribution<float>(-10.0f, 10.0f)(rng);
        traits.storagePct = std::max(0.0f, std::min(100.0f, traits.storagePct));
        normalizeAbilityPercentages();

        traits.senseRange += std::uniform_real_distribution<float>(-10.0f, 10.0f)(rng);
        updateDerivedTraits();

        traits.metabolismRate += std::uniform_real_distribution<float>(-0.1f, 0.1f)(rng);
        traits.metabolismRate = std::max(0.1f, std::min(3.0f, traits.metabolismRate));
    }

private:
    void normalizeAbilityPercentages() {
        double sum = traits.consumerPct + traits.motorPct + traits.producerPct + traits.sensorPct + traits.storagePct;
        if (sum > 0.0f) {
            float scale = 100.0f / static_cast<float>(sum);
            traits.consumerPct *= scale;
            traits.motorPct *= scale;
            traits.producerPct *= scale;
            traits.sensorPct *= scale;
            traits.storagePct *= scale;
        } // in case percentages sum to more or les than 100%
    }

    void updateDerivedTraits() {
        // sqrt-softened cap: low sensorPct still yields useful range
        traits.senseRange = std::max(1.0f, std::min(
            121.0f * std::sqrt(traits.sensorPct / 100.0f), traits.senseRange));
        // normalized ~[0,1.2]: higher range/sensorPct narrows the cone
        float senseRangeNormalized = traits.senseRange * traits.sensorPct / 12000.0f;
        constexpr float TAU = 6.2831853f;
        traits.FOV = std::clamp(TAU * (1.0f - senseRangeNormalized), 0.3f, TAU);
    }
};
