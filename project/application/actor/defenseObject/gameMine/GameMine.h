#pragma once
#include "BaseDefenseObject.h"

//前方宣言
class ExplosionSystem;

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
	void Setup(ExplosionSystem* explosionSystem);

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
	/// リセット
	/// </summary>
	void Reset()override;
private://メンバ変数
	//ゲームオブジェクト
	GameObject* gameObject_ = nullptr;
	//爆発の管理システム
	ExplosionSystem* explosionSystem_ = nullptr;
	//起爆したか
	bool isDetonated_ = false;
};
