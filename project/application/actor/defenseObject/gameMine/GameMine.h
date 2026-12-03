#pragma once
#include "BaseDefenseObject.h"

//前方宣言
class ExplosionManager;
class Indicator;

/// <summary>
/// 地雷
/// </summary>
class GameMine :public BaseDefenseObject {
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit GameMine(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~GameMine()override;

	/// <summary>
	/// セットアップ
	/// </summary>
	/// <param name="explosionSystem">爆発の管理システム</param>
	void Setup(ExplosionManager* explosionSystem);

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
	/// 接触した瞬間
	/// </summary>
	/// <param name="other">コライダー</param>
	void OnTriggerEnter(BaseCollider* other)override;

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
	/// 爆発範囲のインジケータを登録
	/// </summary>
	/// <param name="indicator">インジケータ</param>
	void RegisterExplosionIndicator(Indicator* indicator);

	/// <summary>
	/// リセット
	/// </summary>
	void Reset()override;

	/// <summary>
	/// 起爆したかの取得
	/// </summary>
	/// <returns>起爆したか</returns>
	bool IsDetonated()const;
private://メンバ変数
	//ゲームオブジェクト
	GameObject* gameObject_ = nullptr;
	//爆発の管理システム
	ExplosionManager* explosionSystem_ = nullptr;
	//爆発範囲のインジケータ
	Indicator* explosionIndicator_ = nullptr;
	//起爆したか
	bool isDetonated_ = false;
};
