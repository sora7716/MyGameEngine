#include "Easing.h"
#include "MathUtility.h"
#include <cmath>

//EaseOutExpoの計算
float easing::EaseOutExpo(float t,float sharpness) {
	if(t == 1.0f) {
		return 1.0f;
	}

	return 1.0f - std::pow(2.0f,-sharpness * t);
}

//EaseInOutExpoの計算
float easing::EaseInOutExpo(float t,float sharpness) {
	if(t == 0.0f) {
		return  0.0f;
	} else if(t == 1.0f) {
		return  1.0f;
	}


	//だんだん加速する
	if(t < 0.5f) {
		return std::pow(2.0f,(sharpness * 2.0f) * t - sharpness) / 2.0f;
	}

	//だんだん減速する
	return (2.0f - std::pow(2.0f,-(sharpness * 2.0f) * t + sharpness)) / 2.0f;
}

//EaseInOutQuartの計算
float easing::EaseInOutQuart(float t) {
	if(t < 0.5f) {
		return 8.0f * t * t * t * t;
	}
	return 1.0f - std::pow(-2.0f * t + 2.0f,4.0f) / 2.0f;
}

//EaseOutElasticの計算
float easing::EaseOutElastic(float t,float decayRate,float oscillationPeriod) {
	if(t == 0.0f) {
		return 0.0f;
	}

	if(t == 1.0f) {
		return 1.0f;
	}
	//一周分の長さ
	const float tau = 2.0f * mathUtility::kPi;
	//角度を求める
	const float angle = (tau) * (t / oscillationPeriod);
	//振幅
	const float amplitude = std::exp2(-decayRate * t);
	return 1.0f - amplitude * std::cos(angle);
}

//EaseOutBounceの計算
float easing::EaseOutBounce(float t) {
	const float n1 = 7.5625f;
	const float d1 = 2.75f;

	if(t < 1.0f / d1) {
		return n1 * t * t;
	} else if(t < 2.0f / d1) {
		return n1 * (t -= 1.5f / d1) * t + 0.75f;
	} else if(t < 2.5f / d1) {
		return n1 * (t -= 2.25f / d1) * t + 0.9375f;
	} else {
		return n1 * (t -= 2.625f / d1) * t + 0.984375f;
	}
}

//EaseInCubicの計算
float easing::EaseInCubic(float t) {
	return t * t * t;
}
