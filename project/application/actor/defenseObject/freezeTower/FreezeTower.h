#pragma once
#include "BaseDefenseObject.h"

//前方宣言
class Object3d;
class MaterialInstance;
class IceRingManager;

/// <summary>
/// 氷結タワー
/// </summary>
class FreezeTower :public BaseDefenseObject {
public://列挙型
	//振る舞い
	enum class Behavior :uint32_t {
		kIdol,
		kAttack,
		kCount
	};
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit FreezeTower(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~FreezeTower()override;

	/// <summary>
	/// セットアップ
	/// </summary>
	/// <param name="iceRingSystem">氷のリングのシステム</param>
	void Setup(IceRingManager* iceRingSystem);

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize()override;

	/// <summary>
	/// 更新
	/// </summary>
	void Update()override;

	/// <summary>
	/// 接触中
	/// </summary>
	/// <param name="other">コライダー</param>
	void OnTriggerStay(BaseCollider* other)override;

	/// <summary>
	/// デバッグでImGuiを使えるようにする
	/// </summary>
	void DebugImGui()override;

	/// <summary>
	/// プロパティ一覧を登録
	/// </summary>
	/// <param name="registry">レジストリ</param>
	void RegisterProperties(PropertyRegistry* registry);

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
	/// 攻撃範囲を設定
	/// </summary>
	/// <param name="range">攻撃範囲</param>
	void SetAttackRange(float range);
private://メンバ関数
	/// <summary>
	/// 攻撃の初期化
	/// </summary>
	void InitializeAttack();

	/// <summary>
	/// 攻撃の更新
	/// </summary>
	void UpdateAttack();

	/// <summary>
	/// デフォルトマテリアルにリセット
	/// </summary>
	void ResetDefaultMaterial();
private://メンバ変数
	//ゲームオブジェクト
	GameObject* gameObject_ = nullptr;
	//Object3d
	Object3d* object3d_ = nullptr;
	//氷のリングのシステム
	IceRingManager* iceRingSystem_ = nullptr;
	//振る舞いの要求
	Behavior behaviorRequest_ = Behavior::kIdol;
	//振る舞い
	Behavior behavior_ = Behavior::kCount;
	//攻撃の計測タイマー
	float attackTimer_ = 0.0f;
	//攻撃のインターバル
	float attackInterval_ = 0.5f;
	//最初の位置
	float beginPosY_ = {};
	//浮かび上がる高さ
	float floatHeight_ = 0.4f;
	//デフォルトのマテリアル
	std::shared_ptr<MaterialInstance>defaultMat_ = nullptr;
	//攻撃のクールダウンタイマー
	float coolDownTimer_ = 0.0f;
	//攻撃のクールダウンの設定値
	float cooldownDuration_ = 1.5f;
	//攻撃範囲
	float attackRange_ = 0.0f;
};