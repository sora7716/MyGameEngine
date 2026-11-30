#pragma once
#include "Component.h"
#include "DefenseObjectData.h"
#include <Vector3.h>

//前方宣言
class BaseScene;

/// <summary>
///	爆発の管理システム
/// </summary>
class ExplosionSystem :public Component {
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit ExplosionSystem(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~ExplosionSystem()override;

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
	/// 爆発を起こす
	/// </summary>
	/// <param name="position">位置</param>
	void Explode(const Vector3& position);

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
	/// 爆発のパラメータを設定
	/// </summary>
	/// <param name="parameter">パラメータ</param>
	void SetExplosionParameter(const ExplosionParameter& parameter);

	/// <summary>
	/// 爆発範囲を取得
	/// </summary>
	/// <returns>爆発範囲</returns>
	float GetExplosionRange()const;
private://メンバ関数
	/// <summary>
	/// 爆発を生成
	/// </summary>
	/// <returns>氷のリング</returns>
	GameObject* CreateExplosion();
private://定数
	//氷のリングの最大数
	static inline const uint32_t kExplosionMaxCount = 32;
private://メンバ変数
	//爆発の配列
	std::vector<GameObject*>explosionObjects_;
	//シーン
	BaseScene* scene_ = nullptr;
	//地雷のパラメータ
	ExplosionParameter parameter_ = {};
};

