#pragma once
#include "Component.h"
#include "Vector3.h"
#include "EnemyData.h"

//前方宣言
class Object3d;
class MaterialInstance;

/// <summary>
/// アイスリング
/// </summary>
class IceRing :public Component {
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit IceRing(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~IceRing()override;

	/// <summary>
	/// セットアップ
	/// </summary>
	/// <param name="range">攻撃範囲</param>
	/// <param name="interval">攻撃のインターバル</param>
	void Setup(float range,float interval);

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
	/// 寒気のパラメータを設定
	/// </summary>
	/// <param name="parameter">パラメータ</param>
	void SetChillParameter(const ChillParameter& parameter);
private://メンバ関数
	/// <summary>
	/// 攻撃の初期化
	/// </summary>
	void InitializeAttack();

	/// <summary>
	/// 攻撃の更新
	/// </summary>
	void UpdateAttack();
private://メンバ変数
	//ゲームオブジェクト
	GameObject* gameObject_ = nullptr;
	//Object3d
	Object3d* object3d_ = nullptr;
	//デフォルトのマテリアルインスタンス
	std::shared_ptr<MaterialInstance>defaultMat_ = nullptr;
	//攻撃範囲
	float attackRange_ = 0.0f;
	//攻撃のタイマー
	float attackTimer_ = 0.0f;
	//攻撃のインターバル
	float attackInterval_ = 0.0f;
	//開始時のスケール
	Vector3 beginScale_{};
	//開始時のオイラー角
	Vector3 beginEulerAngle = {};
	//寒気のパラメータ
	ChillParameter parameter_ = {};
};

