#pragma once
#include "Component.h"
#include "DefenseObjectData.h"
#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <array>

//前方宣言
class Health;
class MaterialInstance;
class BoxCollider;
class ArrowSystem;
class LightningStrikeSystem;
class IceRingSystem;
class ExplosionSystem;
class BaseScene;

/// <summary>
/// 防錆オブジェクトの管理システム
/// </summary>
class DefenseObjectSystem :public Component {
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit DefenseObjectSystem(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~DefenseObjectSystem()override;

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize()override;

	/// <summary>
	/// 更新
	/// </summary>
	void Update()override;

	/// <summary>
	/// オブジェクトを設置
	/// </summary>
	/// <param name="modelName">モデル名</param>
	/// <param name="previewObject">設置予定地</param>
	void PlaceDefenseObject(const std::string& modelName,GameObject* previewObject);

	/// <summary>
	/// ディフェンス用のオブジェクトのタイプによってコライダーの形や位置を切り替え
	/// </summary>
	/// <param name="modelName">モデル名</param>
	/// <param name="boxCollider">Boxコライダー</param>
	void SwitchDefenseObjectCollider(const std::string& modelName,BoxCollider* boxCollider);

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
	/// モデル名をモデルタイプから取得
	/// </summary>
	/// <param name="modelType">モデルタイプ</param>
	/// <returns>モデル名</returns>
	std::string GetModelNameByModelType(DefenseModelType modelType);

	/// <summary>
	/// 攻撃対象を設定
	/// </summary>
	/// <param name="targets">攻撃対象</param>
	void SetTargets(const std::vector<GameObject*>& targets);

	/// <summary>
	/// 弓の探索範囲を取得
	/// </summary>
	/// <returns>弓の探索範囲</returns>
	float GetBowScanRadius()const;

	/// <summary>
	/// 雷の攻撃範囲
	/// </summary>
	/// <returns>雷の攻撃範囲</returns>
	float GetThunderAttackRadius()const;

	/// <summary>
	/// 氷結の攻撃範囲の取得
	/// </summary>
	/// <returns>氷結の攻撃範囲</returns>
	float GetFreezeAttackRadius()const;

	/// <summary>
	/// 地雷の起爆範囲の取得
	/// </summary>
	/// <returns>地雷の起爆範囲</returns>
	float GetGameMineTriggerRadius()const;
private://メンバ関数
	/// <summary>
	/// 防衛オブジェクトの生成
	/// </summary>
	/// <param name="modelName">モデル名</param>
	/// <returns>ゲームオブジェクト</returns>
	GameObject* CreateDefenseObject(const std::string& modelName);

	/// <summary>
	/// 防衛オブジェクトをまとめて生成
	/// </summary>
	void CrateDefenseObjects();

	/// <summary>
	/// モデル名からモデルタイプを取得
	/// </summary>
	/// <param name="modelName">モデル名</param>
	/// <returns>モデルタイプ</returns>
	DefenseModelType GetModelTypeByModelName(const std::string& modelName);

	/// <summary>
	/// モデル名によって追加するコンポーネントを変える
	/// </summary>
	/// <param name="modelName">モデル名</param>
	/// <param name="gameObject">ゲームオブジェクト</param>
	void AddComponentsByModelName(const std::string& modelName,GameObject* gameObject);

	/// <summary>
	/// ディフェンスオブジェクトごとにインジケーターの生成
	/// </summary>
	/// <param name="modelName">モデル名</param>
	/// <param name="defenseObject">ゲームオブジェクト</param>
	void CreateRangeIndicator(const std::string& modelName,GameObject* defenseObject);

	/// <summary>
	/// モデル名ごとにHPを設定
	/// </summary>
	/// <param name="modelName">モデル名</param>
	/// <param name="health">HPの管理</param>
	void SetHPByModelName(const std::string& modelName,Health* health);

	/// <summary>
	/// HPバーの生成
	/// </summary>
	/// <param name="health">HPの管理</param>
	/// <param name="materialInstance">マテリアルインスタンス</param>
	void CreateHealthBar(Health* health,const std::shared_ptr<MaterialInstance>& materialInstance);
private://定数
	static const inline uint32_t kDefenseObjectMaxCount = 32;
private://メンバ変数
	//シーン
	BaseScene* scene_ = nullptr;

	//弓の探索範囲
	float bowScanRadius_ = 3.0f;
	//雷のタワーの攻撃範囲
	float thunderAttackRadius_ = 2.5f;
	//氷結のタワーの攻撃範囲
	float freezeAttackRadius_ = 2.8f;
	//地雷の起爆範囲
	float gameMineTriggerRadius_ = 0.75f;

	//壁のパラメータ
	WallParameter wallParameter_ = {200.0f,20.0f};
	//ショックのパラメータ
	ShockParameter shockParameter_ = {2.0f,5.0f};
	//寒気のパラメータ
	ChillParameter chillParameter_ = {1.2f,0.3f};
	//爆発のパラメータ
	ExplosionParameter explosionParameter_ = {3.0f,50.0f};
	//弓のパラメータ
	BowParameter bowParameter_ = {20.0f,1.0f};

	//矢のシステム
	ArrowSystem* arrowSystem_ = nullptr;
	//落雷のシステム
	LightningStrikeSystem* lightningStrikeSystem_ = nullptr;
	//氷のリングのシステム
	IceRingSystem* iceRingSystem_ = nullptr;
	//爆発のシステム
	ExplosionSystem* explosionSystem_ = nullptr;

	//敵のオブジェクト
	std::vector<GameObject*>targetObjects_;

	//防衛オブジェクト
	std::array<std::vector<GameObject*>,static_cast<uint32_t>(DefenseModelType::kCount)>defenseObjectsByType_;
	//防衛オブジェクトのHP
	float defenseObjectHP_ = 10.0f;
};

