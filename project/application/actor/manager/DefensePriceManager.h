#pragma once
#include "Component.h"
#include "DefenseObjectData.h"
#include "RandomUtility.h"
#include <cstdint>
#include <array>

//前方宣言
class PatchSystem;

/// <summary>
/// 防衛オブジェクトごとの価格の管理
/// </summary>
class DefensePriceManager :public Component {
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit DefensePriceManager(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~DefensePriceManager()override;

	/// <summary>
	/// セットアップ
	/// </summary>
	/// <param name="patchSystem">パッチシステム</param>
	void Setup(PatchSystem* patchSystem);

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize()override;

	/// <summary>
	/// 更新
	/// </summary>
	void Update()override;

	/// <summary>
	/// 価格のパッチを適応
	/// </summary>
	void ApplyPricePatch();

	/// <summary>
	/// デバッグでImGuiを使えるようにする
	/// </summary>
	void DebugImGui()override;

	/// <summary>
	/// プロパティ一覧を登録
	/// </summary>
	/// <param name="registry">レジストリ</param>
	void RegisterProperties(PropertyRegistry* registry)override;

	/// <summary>
	/// 複製
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	/// <returns>コピーしたインスタンス</returns>
	std::unique_ptr<Component> Clone(GameObject* gameObject)const override;

	/// <summary>
	/// コンポーネントのタイプ名を返す
	/// </summary>
	/// <returns>コンポーネントのタイプ名</returns>
	std::string GetTypeName()const;

	/// <summary>
	/// 防衛オブジェクト価格を設定
	/// </summary>
	/// <param name="type">防衛オブジェクトのタイプ</param>
	/// <param name="value">防衛オブジェクト価格</param>
	void SetDefenseObjectPriceByType(DefenseObjectType type,int32_t value);

	/// <summary>
	/// 防衛オブジェクトの過去の価格を取得
	/// </summary>
	/// <param name="type">防衛オブジェクトのタイプ</param>
	/// <returns>防衛オブジェクトの過去の価格</returns>
	int32_t GetPrevPriceByType(DefenseObjectType type)const;

	/// <summary>
	/// 防衛オブジェクトの新しい価格を取得
	/// </summary>
	/// <param name="type">防衛オブジェクトのタイプ</param>
	/// <returns>防衛オブジェクトの新しい価格</returns>
	int32_t GetNewPriceByType(DefenseObjectType type)const;
private://メンバ関数
	/// <summary>
	/// パッチしたときの値を計算
	/// </summary>
	/// <param name="type">防衛オブジェクトのタイプ</param>
	void PatchValue(DefenseObjectType type);

	/// <summary>
	/// 値を増やす
	/// </summary>
	/// <param name="baseValue">現状の値</param>
	/// <returns>結果</returns>
	float IncreaseValue(float baseValue);

	/// <summary>
	/// 値を減らす
	/// </summary>
	/// <param name="baseValue">現状の値</param>
	/// <returns>結果</returns>
	float DecreaseValue(float baseValue);
private://メンバ変数
	//パッチシステム
	PatchSystem* patchSystem_ = nullptr;
	//初期値の価格
	std::array<int32_t,kDefenseObjectTypeCount> beginPrices_ = {};
	//各オブジェクトの価格
	std::array<int32_t,kDefenseObjectTypeCount> prevPrices_ = {};
	//新しい価格
	std::array<int32_t,kDefenseObjectTypeCount> newPrices_ = {};
	//ランダムユーティリティ
	std::unique_ptr<RandomUtility>randomUtility_ = nullptr;
	//1回の変化の幅(%)
	float minChangeRate_ = 5.0f;
	float maxChangeRate_ = 15.0f;

	//下限と上限
	float minChangeScale_ = 0.5f;
	float maxChangeScale_ = 2.0f;
};

