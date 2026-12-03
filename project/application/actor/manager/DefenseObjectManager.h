#pragma once
#include "Component.h"
#include "DefenseObjectData.h"
#include <cstdint>
#include <memory>

//前方宣言
class Health;
class MaterialInstance;
class BoxCollider;
class ArrowManager;
class LightningStrikeManager;
class IceRingManager;
class ExplosionManager;
class BaseScene;

/// <summary>
/// 防錆オブジェクトの管理
/// </summary>
class DefenseObjectManager :public Component {
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit DefenseObjectManager(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~DefenseObjectManager()override;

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
	std::string GetModelNameByModelType(DefenseObjectType modelType);

	/// <summary>
	/// 攻撃対象を設定
	/// </summary>
	/// <param name="targets">攻撃対象</param>
	void SetTargets(const std::vector<GameObject*>& targets);

	/// <summary>
	/// 防衛オブジェクトのパラメータを設定
	/// </summary>
	/// <param name="param">パラメータ</param>
	void SetDefenseObjectParam(const DefenseObjectParam& param);

	/// <summary>
	/// 経路の作り直しが必要かを設定
	/// </summary>
	/// <param name="isNeedsPathRebuild">経路の作り直しが必要か</param>
	void SetIsNeedsPathRebuild(bool isNeedsPathRebuild);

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

	/// <summary>
	/// 防衛オブジェクトの配列の取得
	/// </summary>
	/// <returns>防衛オブジェクト</returns>
	const DefenseObjectData& GetDefenseObjectData()const;

	/// <summary>
	/// 防衛オブジェクトのパラメータを取得
	/// </summary>
	/// <returns>パラメータ</returns>
	DefenseObjectParam GetDefenseObjectParam();

	/// <summary>
	/// 経路の作り直しが必要かを取得
	/// </summary>
	/// <returns>経路の作り直しが必要か</returns>
	bool IsNeedsPathRebuild()const;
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
	DefenseObjectType GetModelTypeByModelName(const std::string& modelName);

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

	/// <summary>
	/// 壁が壊されているか確認
	/// </summary>
	void CheckWallBroken();

	/// <summary>
	/// 地雷が起爆されているか確認
	/// </summary>
	void CheckMineDetonated();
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
	WallParam wallParam_ = {200.0f,20.0f};
	//ショックのパラメータ
	ThunderParam thunderParam_ = {2.0f,5.0f};
	//寒気のパラメータ
	FreezeParam freezeParam_ = {1.2f,0.3f};
	//爆発のパラメータ
	GameMineParam gameMineParam_ = {3.0f,50.0f};
	//弓のパラメータ
	BowParam bowParam_ = {20.0f,1.0f};

	//矢のシステム
	ArrowManager* arrowManager_ = nullptr;
	//落雷のシステム
	LightningStrikeManager* lightningStrikeManager_ = nullptr;
	//氷のリングのシステム
	IceRingManager* iceRingManager_ = nullptr;
	//爆発のシステム
	ExplosionManager* explosionManager_ = nullptr;

	//敵のオブジェクト
	std::vector<GameObject*>targetObjects_;

	//防衛オブジェクト
	DefenseObjectData defenseObjectData_;
	//防衛オブジェクトのHP
	float defenseObjectHP_ = 10.0f;

	//経路の作り直しが必要か
	bool isNeedsPathRebuild_ = true;
};

