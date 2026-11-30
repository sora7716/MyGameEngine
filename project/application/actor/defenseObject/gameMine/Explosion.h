#pragma once
#include "Component.h"
#include "DefenseObjectData.h"
#include <memory>

//前方宣言
class Object3d;
class MaterialInstance;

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
	/// パラメータの設定
	/// </summary>
	/// <param name="parameter">パラメータ</param>
	void SetGameMineParameter(const ExplosionParameter& parameter);
private://メンバ関数
	/// <summary>
	/// 色のブレンド
	/// </summary>
	/// <param name="beginColor">開始の色</param>
	/// <param name="targetColor">終了の色</param>
	/// <param name="t">係数</param>
	void ColorBlend(Color& beginColor,Color& targetColor,float t);

	/// <summary>
	/// ダメージを与える
	/// </summary>
	void ApplyDamage();
private://メンバ変数
	//ゲームオブジェクト
	GameObject* gameObject_ = nullptr;
	//Object3d
	Object3d* object3d_ = nullptr;
	//デフォルトマテリアル
	std::shared_ptr<MaterialInstance>defaultMat_ = nullptr;
	//攻撃対象を保持
	std::vector<GameObject*>attackTargets_;
	//爆発のパラメータ
	ExplosionParameter parameter_ = {};
	//攻撃のタイマー
	float attackTimer_ = 0.0f;
	//攻撃のインターバル
	float attackInterval_ = 0.5f;
	//ブレンドタイマー
	float blendTimer_ = 0.0f;
	//ブレンドのインターバル
	float blendInterval_ = 0.5f;
	//初期の色
	Color beginColor_ = {1.0f,0.95f,0.7f,1.0f};
};

