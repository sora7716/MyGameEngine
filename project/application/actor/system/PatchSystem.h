#pragma once
#include "Component.h"
#include "DefenseObjectData.h"
#include <cstdint>
#include <array>
#include <memory>

//前方宣言
class DefenseObjectManager;
class RandomUtility;

/// <summary>
/// パッチシステム
/// </summary>
class PatchSystem :public Component {
public://公開用構造体
	//バフ率とナーフ率の保持
	struct BuffDeBuffRate {
		float buffRate = 0.0f;
		float deBuffRate = 0.0f;
	};

	//パッチの種類
	enum class PatchType :uint32_t {
		kBuff,
		kDeBuff,
		kNoChange
	};
private://構造体・列挙型
	//防衛オブジェクトのカウンター
	struct DefenseObjectCounter {
		uint32_t wall;
		uint32_t thunder;
		uint32_t freeze;
		uint32_t bow;
		uint32_t gameMine;
	};

	//オブジェクトのタイプと配置数
	struct DefenseObjectEntry {
		DefenseObjectType type;
		uint32_t count;
	};

	//確率とオブジェクトタイプのペア
	struct PairRateAndObjectType {
		BuffDeBuffRate rate;
		DefenseObjectType defenseType;
	};
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit PatchSystem(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~PatchSystem()override;

	/// <summary>
	/// セットアップ
	/// </summary>
	/// <param name="defenseObjectManager">防衛オブジェクト管理</param>
	void Setup(DefenseObjectManager* defenseObjectManager);

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize()override;

	/// <summary>
	/// 更新
	/// </summary>
	void Update()override;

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
	/// ウェーブの終了を通知を設定
	/// </summary>
	/// <param name="isWaveEnd">ウェーブの終了を通知</param>
	void SetIsWaveEnd(bool isWaveEnd);

	/// <summary>
	/// 設置フェーズの終了を通知を設定
	/// </summary>
	/// <param name="isPlacementPhaseEnd">設置フェーズの終了を通知</param>
	void SetIsPlacementPhaseEnd(bool isPlacementPhaseEnd);

	/// <summary>
	/// ステータス切り替え用の倍率を取得
	/// </summary>
	/// <param name="type">防衛オブジェクトのタイプ</param>
	/// <returns>ステータス切り替え用の倍率</returns>
	const BuffDeBuffRate& GetChangeStatusRate(DefenseObjectType type)const;

	/// <summary>
	/// ウェーブの終了を通知
	/// </summary>
	/// <returns>ウェーブの終了</returns>
	bool IsWaveEnd()const;
private://メンバ関数
	/// <summary>
	/// パッチの処理
	/// </summary>
	void ProcessPatch();

	/// <summary>
	/// オブジェクトのタイプからシーンに出ている数を取得
	/// </summary>
	/// <param name="data">防衛オブジェクトのデータ</param>
	/// <param name="type">防衛オブジェクトのタイプ</param>
	uint32_t GetCountActiveDefenseObjectsByType(const DefenseObjectData& data,DefenseObjectType type);

	/// <summary>
	/// 各防衛オブジェクトの数をカウント
	/// </summary>
	void CountActiveDefenseObject();

	/// <summary>
	/// バフかデバフか何もしないかを抽選
	/// </summary>
	/// <param name="rate">確率</param>
	/// <returns>抽選結果</returns>
	PatchType RollBuffDeBuffRate(BuffDeBuffRate rate)const;

	/// <summary>
	/// 確率と防衛オブジェクトをペアにする
	/// </summary>
	/// <param name="rankings">ランキング</param>
	/// <returns>リンクづけた結果</returns>
	std::array<PairRateAndObjectType,kDefenseObjectTypeCount> MakePairRateAndObjectType(const std::array<DefenseObjectEntry,kDefenseObjectTypeCount>& rankings);

	/// <summary>
	/// 確率の平均を計算する
	/// </summary>
	/// <param name="start">開始位置</param>
	/// <param name="end">終了位置</param>
	/// <returns>確率の平均</returns>
	BuffDeBuffRate CalculateAverageRate(uint32_t start,uint32_t end)const;

	/// <summary>
	/// パッチを適用
	/// </summary>
	/// <param name="pairs">ペア</param>
	void ApplyPatch(const std::array<PatchSystem::PairRateAndObjectType,kDefenseObjectTypeCount>& pairs);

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

	/// <summary>
	/// パッチしたときの値を計算
	/// </summary>
	/// <param name="rate">確率</param>
	/// <param name="currentValue">現在の値</param>
	/// <param name="beginValue">初期値</param>
	/// <param name="isLowerBetter">減らすほうがバフなのか</param>
	/// <returns>パッチしたときの値</returns>
	float PatchValue(const BuffDeBuffRate& rate,float currentValue,float beginValue,bool isLowerBetter = false);
private://メンバ変数
	//防衛オブジェクトのシステムを取得
	DefenseObjectManager* defenseObjectSystem_ = nullptr;
	//ウェーブの終了を通知
	bool isWaveEnd_ = false;
	//設置フェーズの終了を通知
	bool isPlacementPhaseEnd_ = false;
	//防衛オブジェクトのカウンター
	DefenseObjectCounter defenseObjectCounter_ = {};
	//初期値
	DefenseObjectParam beginParam_ = {};
	//前の防衛オブジェクトパラメータ
	DefenseObjectParam prevParam_ = {};
	//新しい防衛オブジェクトのパラメータ
	DefenseObjectParam newParam_ = {};
	//防衛オブジェクトのバフデバフのRateを保存
	std::array<BuffDeBuffRate,kDefenseObjectTypeCount>changeStatusRates_;

	//バフ率とナーフ率をランキングごとの対応表
	std::array<BuffDeBuffRate,kDefenseObjectTypeCount>rankRateTable_ = {};
	//ランダムユーティリティ
	std::unique_ptr<RandomUtility>randomUtility_ = nullptr;

	//1回の変化の幅(%)
	float minChangeRate_ = 5.0f;
	float maxChangeRate_ = 15.0f;

	//下限と上限
	float minChangeScale_ = 0.5f;
	float maxChangeScale_ = 2.0f;
};

