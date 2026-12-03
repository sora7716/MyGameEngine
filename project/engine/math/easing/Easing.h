#pragma once
namespace easing {
	/// <summary>
	/// EaseOutExpoの計算
	/// </summary>
	/// <param name="t">係数</param>
	/// <param name="sharpness">鋭さ</param>
	/// <returns>EaseOutExpo</returns>
	float EaseOutExpo(float t,float sharpness = 10.0f);

	/// <summary>
	/// EaseInOutExpoの計算
	/// </summary>
	/// <param name="t">係数</param>
	/// <param name="sharpness">鋭さ</param>
	/// <returns>EaseInOutExpo</returns>
	float EaseInOutExpo(float t,float sharpness = 10.0f);

	/// <summary>
	/// EaseInOutQuartの計算
	/// </summary>
	/// <param name="t">係数</param>
	/// <returns>EaseInOutQuart</returns>
	float EaseInOutQuart(float t);

	/// <summary>
	/// EaseOutElasticの計算
	/// </summary>
	/// <param name="t">係数</param>
	/// <param name="decayRate">減衰率</param>
	/// <param name="oscillationPeriod">揺れが一往復するのにかかる長さ</param>
	/// <returns>EaseOutElastic</returns>
	float EaseOutElastic(float t,float decayRate = 10.0f,float oscillationPeriod = 0.3f);

	/// <summary>
	/// EaseOutBounceの計算
	/// </summary>
	/// <param name="t">係数</param>
	/// <returns>EaseOutBounce</returns>
	float EaseOutBounce(float t);

	/// <summary>
	/// EaseInCubicの計算
	/// </summary>
	/// <param name="t">係数</param>
	/// <returns>EaseInCubic</returns>
	float EaseInCubic(float t);
}