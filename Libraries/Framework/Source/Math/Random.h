#ifndef _RANDOM_H_
#define _RANDOM_H_

#include "FrameworkPCH.h"
#include <random>

namespace fw
{

	//When they weren't static I had a linker error
	//Making them static makes sense anyway

	static std::random_device random_seed;
	static std::mt19937_64 mersenneTwister(random_seed());

	static float RandomFloat(float min, float max)
	{
		std::uniform_real_distribution<float> distribution(min, max);
		return distribution(mersenneTwister);
	}

	static vec2 RandomVec2(float min, float max)
	{
		float x = RandomFloat(min, max);
		float y = RandomFloat(min, max);
		return vec2(x, y);
	}

} //End namespace
#endif //END Define