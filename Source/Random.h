#pragma once

#include <random>
#include <glm/glm.hpp>

namespace Random
{
    inline std::mt19937& GetGenerator()
    {
        static std::mt19937 generator{ std::random_device{}() };
        return generator;
    }

    inline void Seed(unsigned int seed)
    {
        GetGenerator().seed(seed);
    }

    inline float GetFloat(float min = 0.0f, float max = 1.0f)
    {
        std::uniform_real_distribution<float> distribution(min, max);
        return distribution(GetGenerator());
    }

    inline glm::vec3 GetVector(float min, float max)
    {
        return glm::vec3{
            GetFloat(min, max),
            GetFloat(min, max),
            GetFloat(min, max)
        };
    }
    
    inline glm::vec3 InUnitSphere()
    {
        while (true)
        {
            glm::vec3 v = GetVector(-1.0f, 1.0f);

            if (glm::dot(v, v) < 1.0f)
            {
                return v;
            }
        }
    }

    inline glm::vec3 OnUnitSphere()
    {
        while (true)
        {
            glm::vec3 v = InUnitSphere();

            if (glm::dot(v, v) > 0.00000001f)
            {
                return glm::normalize(v);
            }
        }
    }
}