#pragma once
#include "BaseDefenseObject.h"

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
	/// 初期化
	/// </summary>
	void Initialize()override;

	/// <summary>
	/// 更新
	/// </summary>
	void Update()override;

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
	/// パラメータの設定
	/// </summary>
	/// <param name="parameter">パラメータの設定</param>
	void SetParameter(const GameMineParameter& parameter);
private://メンバ関数
	/// <summary>
	/// 爆発の生成
	/// </summary>
	void CrateExplosion();
private://メンバ変数
	//ゲームオブジェクト
	GameObject* gameObject_ = nullptr;
	//地雷のパラメータ
	GameMineParameter parameter_ = {};
};
