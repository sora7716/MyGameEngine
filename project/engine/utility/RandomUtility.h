#pragma once
#include <random>
#include <type_traits>

/// <summary>
/// ランダムのユーティリティ
/// </summary>
class RandomUtility {
public://静的メンバ関数
	/// <summary>
	/// 生成
	/// </summary>
	/// <returns>インスタンス</returns>
	static std::unique_ptr<RandomUtility>Create();
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	RandomUtility();

	/// <summary>
	/// デストラクタ
	/// </summary>
	~RandomUtility();

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize();

	/// <summary>
	/// ランダムな値を取得
	/// </summary>
	/// <typeparam name="T">型</typeparam>
	/// <param name="min">最小値</param>
	/// <param name="max">最大値</param>
	/// <returns>ランダムな値(最小値~最大値の範囲で)</returns>
	template <typename T>
	T GetRandomValue(T min,T max) {
		if constexpr(std::is_integral_v<T>) {
			//整数の場合
			std::uniform_int_distribution<T>distRandomValue(min,max);
			return distRandomValue(randomEngine_);
		} else {
			//小数の場合
			std::uniform_real_distribution<T>distRandomValue(min,max);
			return distRandomValue(randomEngine_);
		}
	}
private://メンバ変数
	//ランダムエンジン
	std::mt19937 randomEngine_;
};

