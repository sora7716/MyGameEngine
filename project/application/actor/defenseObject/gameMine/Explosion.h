#pragma once
#include "Component.h"
#include "DefenseObjectData.h"

/// <summary>
/// 爆発
/// </summary>
class Explosion :public Component {
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit Explosion(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~Explosion()override;

	/// <summary>
	/// セットアップ
	/// </summary>
	/// <param name="position">爆発する位置</param>
	void Setup(const Vector3& position);

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize()override;

	/// <summary>
	/// 更新
	/// </summary>
	void Update()override;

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
	/// パラメータの設定
	/// </summary>
	/// <param name="parameter">パラメータ</param>
	void SetParameter(const GameMineParameter& parameter);
private://メンバ変数
	//爆発のパラメータ
	GameMineParameter parameter_ = {};
	//攻撃のタイマー
	float attackTimer_ = 0.0f;
	//攻撃のインターバル
	float attackInterval_ = 0.5f;
};

