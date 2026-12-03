#include "DefenseObjectManager.h"
#include "BoxCollider.h"
#include "SphereCollider.h"
#include "Wall.h"
#include "BowTower.h"
#include "FreezeTower.h"
#include "ThunderTower.h"
#include "GameMine.h"
#include "ArrowManager.h"
#include "LightningStrikeManager.h"
#include "IceRingManager.h"
#include "ExplosionManager.h"
#include "BaseScene.h"
#include "Object3d.h"
#include "Indicator.h"
#include "Health.h"
#include "HealthBar.h"
#include "Logger.h"
#include "MatrixUtility.h"

//コンストラクタ
DefenseObjectManager::DefenseObjectManager(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
DefenseObjectManager::~DefenseObjectManager() {
}

//初期化
void DefenseObjectManager::Initialize() {
	//シーンを取得
	scene_ = GetOwner()->GetCurrentScene();

	//防衛オブジェクトのHPのマテリアル
	scene_->AddMaterialInstance("defenseHPBarMat");
	MaterialInstance* defenseHPBarMat = scene_->FindMaterialInstance("defenseHPBarMat");
	defenseHPBarMat->SetParameter("color",Color::ColorCodeTransform("#0D7A1AFF"));
	defenseHPBarMat->SetParameter("enabledLighting",uint32_t{0});

	//弓のインジケータのマテリアルを作成
	scene_->AddMaterialInstance("bowIndicatorMat");
	MaterialInstance* bowIndicatorMat = scene_->FindMaterialInstance("bowIndicatorMat");
	bowIndicatorMat->SetParameter("color",Color::ColorCodeTransform("#F5AD5580"));
	bowIndicatorMat->SetParameter("enabledLighting",uint32_t{0});

	//雷のインジケータのマテリアルを作成
	scene_->AddMaterialInstance("thunderIndicatorMat");
	MaterialInstance* thunderIndicatorMat = scene_->FindMaterialInstance("thunderIndicatorMat");
	thunderIndicatorMat->SetParameter("color",Color::ColorCodeTransform("#AE79F273"));
	thunderIndicatorMat->SetParameter("enabledLighting",uint32_t{0});

	//氷結のインジケータのマテリアルを作成
	scene_->AddMaterialInstance("freezeIndicatorMat");
	MaterialInstance* freezeIndicatorMat = scene_->FindMaterialInstance("freezeIndicatorMat");
	freezeIndicatorMat->SetParameter("color",Color::ColorCodeTransform("#23ADD673"));
	freezeIndicatorMat->SetParameter("enabledLighting",uint32_t{0});

	//地雷のインジケータのマテリアルを作成
	scene_->AddMaterialInstance("gameMineIndicatorMat");
	MaterialInstance* gameMineIndicatorMat = scene_->FindMaterialInstance("gameMineIndicatorMat");
	gameMineIndicatorMat->SetParameter("color",Color::ColorCodeTransform("#FFE2A6D9"));
	gameMineIndicatorMat->SetParameter("enabledLighting",uint32_t{0});

	//爆発範囲のインジケータのマテリアルを作成
	scene_->AddMaterialInstance("explosionIndicatorMat");
	MaterialInstance* explosionIndicatorMat = scene_->FindMaterialInstance("explosionIndicatorMat");
	explosionIndicatorMat->SetParameter("color",Color::ColorCodeTransform("#D8231159"));
	explosionIndicatorMat->SetParameter("enabledLighting",uint32_t{0});

	//矢のシステムの生成
	GameObject* arrowSystemObject = scene_->CreateGameObject();
	arrowManager_ = arrowSystemObject->AddComponent<ArrowManager>();
	arrowManager_->SetAttackPower(bowParam_.arrowPower);
	//落雷のシステムの生成
	GameObject* lightningStrikeSystemObject = scene_->CreateGameObject();
	lightningStrikeManager_ = lightningStrikeSystemObject->AddComponent<LightningStrikeManager>();
	lightningStrikeManager_->SetShockParameter(thunderParam_);
	//氷のリングのシステムを生成
	GameObject* iceRingSystemObject = scene_->CreateGameObject();
	iceRingManager_ = iceRingSystemObject->AddComponent<IceRingManager>();
	iceRingManager_->SetChillParameter(freezeParam_);
	//爆発のシステムを生成
	GameObject* explosionSystemObject = scene_->CreateGameObject();
	explosionManager_ = explosionSystemObject->AddComponent<ExplosionManager>();
	explosionManager_->SetExplosionParameter(gameMineParam_);

	//防衛オブジェクトを生成
	CrateDefenseObjects();

	//まとめる
	GetOwner()->SetName("防衛オブジェクトの塊");
	for(std::vector<GameObject*>& defenseObjects : defenseObjectData_.data) {
		for(GameObject* defenseObject : defenseObjects) {
			defenseObject->AttachTo(GetOwner());
		}
	}
}

//更新
void DefenseObjectManager::Update() {
	//壁が壊されているか確認
	CheckWallBroken();
	//地雷が起爆しているか確認
	CheckMineDetonated();
}

//オブジェクトを設置
void DefenseObjectManager::PlaceDefenseObject(const std::string& modelName,GameObject* previewObject) {
	//経路の作り直しが必要か
	isNeedsPathRebuild_ = true;

	//モデルタイプをモデル名から取得
	DefenseObjectType modelType = GetModelTypeByModelName(modelName);
	//モデルタイプが存在しないものを指していた場合
	if(modelType == DefenseObjectType::kCount) {
		return;
	}

	//使用できるゲームオブジェクトのインデックスを設定
	uint32_t defenseObjectIndex = 0;
	std::vector<GameObject*>& defenseObjects = defenseObjectData_.data[static_cast<uint32_t>(modelType)];
	for(uint32_t i = 0; i < defenseObjects.size(); i++) {
		if(!defenseObjects[i]->IsActive()) {
			defenseObjectIndex = i;
			break;
		}

		//見つからなかった場合
		if(i == defenseObjects.size() - 1) {
			return;
		}
	}

	//防衛オブジェクトを取得
	GameObject* defenseObject = defenseObjects[defenseObjectIndex];
	//位置を設定
	Transform worldTransform = matrixUtility::DecomposeMatrix(previewObject->GetWorldMatrix(),previewObject->GetTransform().scale);
	defenseObject->GetTransform().rotate = worldTransform.rotate;
	defenseObject->GetTransform().translate = worldTransform.translate;
	defenseObject->SetIsActive(true);

	//防衛オブジェクトのリセット
	BaseDefenseObject* defense = defenseObject->GetComponent<BaseDefenseObject>();
	if(!defense) {
		Logger::OutputLog("BaseDefenseObjectが取得できませんでした");
		assert(false);
		return;
	}
	defense->Reset();

	//HPのリセット
	Health* health = defenseObject->GetComponent<Health>();
	if(!health) {
		Logger::OutputLog("Healthが取得できませんでした");
		assert(false);
		return;
	}
	health->Reset();

	//弓のモデルの場合
	if(modelType == DefenseObjectType::kBow) {
		BowTower* bowTower = defenseObject->GetComponent<BowTower>();
		if(!bowTower) {
			Logger::OutputLog("BowTowerの取得ができませんでした");
			assert(false);
			return;
		}
		bowTower->SetTargets(targetObjects_);
	}
}

//ディフェンス用のオブジェクトのタイプによってコライダーの形や位置を切り替え
void DefenseObjectManager::SwitchDefenseObjectCollider(const std::string& modelName,BoxCollider* boxCollider) {
	//サイズのリセット
	boxCollider->SetSize(Vector3::GetOne() / 2.0f);
	boxCollider->SetOffset(Vector3::GetZero());

	//モデル名によってコライダー形や位置を変更
	if(modelName == GetModelNameByModelType(DefenseObjectType::kWall)) {
		boxCollider->SetSize({2.9f,1.0f,0.95f});
		boxCollider->SetOffset({0.0f,0.0f,0.0f});
	} else if(modelName != GetModelNameByModelType(DefenseObjectType::kGameMine)) {
		boxCollider->SetSize({0.95f,2.0f,0.95f});
		boxCollider->SetOffset({0.0f,0.5f,0.0f});
	} else {
		boxCollider->SetEnabled(false);
	}
}

//プロパティ一覧を登録
void DefenseObjectManager::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
	registry->Add("矢の連射速度",bowParam_.fireInterval);
}

//複製
std::unique_ptr<Component> DefenseObjectManager::Clone(GameObject* gameObject) const {
	std::unique_ptr<DefenseObjectManager>cloneInstance = std::make_unique<DefenseObjectManager>(gameObject);

	//初期化
	cloneInstance->Initialize();

	//設定の複製
	cloneInstance->SetEnabled(this->IsEnabled());

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string DefenseObjectManager::GetTypeName() const {
	return "DefenseObjectSystem";
}

//雷の攻撃範囲
float DefenseObjectManager::GetThunderAttackRadius() const {
	return thunderAttackRadius_;
}

//氷結の攻撃範囲の取得
float DefenseObjectManager::GetFreezeAttackRadius() const {
	return freezeAttackRadius_;
}

//地雷の起爆範囲の取得
float DefenseObjectManager::GetGameMineTriggerRadius() const {
	return gameMineTriggerRadius_;
}

//防衛オブジェクトの配列の取得
const DefenseObjectData& DefenseObjectManager::GetDefenseObjectData() const {
	return defenseObjectData_;
}

//防衛オブジェクトのパラメータを取得
DefenseObjectParam DefenseObjectManager::GetDefenseObjectParam() {
	DefenseObjectParam result = {};
	result.bow = bowParam_;
	result.thunder = thunderParam_;
	result.freeze = freezeParam_;
	result.gameMine = gameMineParam_;
	result.wall = wallParam_;
	return result;
}

//経路の作り直しが必要かを取得
bool DefenseObjectManager::IsNeedsPathRebuild() const {
	return isNeedsPathRebuild_;
}

//ディフェンス用のオブジェクトの生成
GameObject* DefenseObjectManager::CreateDefenseObject(const std::string& modelName) {
	//ゲームオブジェクトの生成
	GameObject* gameObject = scene_->CreateGameObject();
	gameObject->SetIsActive(false);
	gameObject->SetName(modelName);
	//タグを設定
	gameObject->SetTag("DefenseObject");

	//Object3dを追加
	Object3d* object3d = gameObject->AddComponent<Object3d>();
	//モデルの設定
	object3d->SetModel(modelName);
	//LODの設定
	object3d->SetLODDistances({5.0f,8.0f,15.0f});

	//HPの管理を追加
	Health* health = gameObject->AddComponent<Health>();
	SetHPByModelName(modelName,health);

	//モデルごとにコンポーネントを変更
	AddComponentsByModelName(modelName,gameObject);
	//インジケータの追加
	CreateRangeIndicator(modelName,gameObject);

	//衝突判定を設定
	BoxCollider* boxCollider = gameObject->AddComponent<BoxCollider>();
	SwitchDefenseObjectCollider(modelName,boxCollider);

	return gameObject;
}

//防衛オブジェクトをまとめて生成
void DefenseObjectManager::CrateDefenseObjects() {
	for(uint32_t i = 0; i < static_cast<uint32_t>(DefenseObjectType::kCount); i++) {
		//メモリを確保
		defenseObjectData_.data[i].reserve(kDefenseObjectMaxCount);
		//モデル名を設定
		std::string modelName = GetModelNameByModelType(static_cast<DefenseObjectType>(i));
		for(uint32_t j = 0; j < kDefenseObjectMaxCount; j++) {
			//各オブジェクトを生成
			defenseObjectData_.data[i].push_back(CreateDefenseObject(modelName));
		}
	}
}

//モデル名からモデルタイプを取得
DefenseObjectType DefenseObjectManager::GetModelTypeByModelName(const std::string& modelName) {
	if(modelName == GetModelNameByModelType(DefenseObjectType::kWall)) {
		return DefenseObjectType::kWall;
	} else if(modelName == GetModelNameByModelType(DefenseObjectType::kBow)) {
		return DefenseObjectType::kBow;
	} else if(modelName == GetModelNameByModelType(DefenseObjectType::kFreeze)) {
		return DefenseObjectType::kFreeze;
	} else if(modelName == GetModelNameByModelType(DefenseObjectType::kThunder)) {
		return DefenseObjectType::kThunder;
	} else if(modelName == GetModelNameByModelType(DefenseObjectType::kGameMine)) {
		return DefenseObjectType::kGameMine;
	}

	return DefenseObjectType::kCount;
}

//モデル名をモデルタイプから取得
std::string DefenseObjectManager::GetModelNameByModelType(DefenseObjectType modelType) {
	return kDefenseObjectModelNameList[static_cast<uint32_t>(modelType)];
}

//攻撃対象を設定
void DefenseObjectManager::SetTargets(const std::vector<GameObject*>& targets) {
	targetObjects_ = targets;
}

//防衛オブジェクトのパラメータを設定
void DefenseObjectManager::SetDefenseObjectParam(const DefenseObjectParam& param) {
	bowParam_ = param.bow;
	thunderParam_ = param.thunder;
	freezeParam_ = param.freeze;
	gameMineParam_ = param.gameMine;
	wallParam_ = param.wall;

	//パラメータの適応
	//壁のパラメータ
	for(GameObject* wallObject : defenseObjectData_.GetDataByType(DefenseObjectType::kWall)) {
		Wall* wall = wallObject->GetComponent<Wall>();
		if(!wall) {
			continue;
		}
		wall->SetParameter(wallParam_);
	}
	//雷のパラメータ
	lightningStrikeManager_->SetShockParameter(thunderParam_);
	//氷結のパラメータ
	iceRingManager_->SetChillParameter(freezeParam_);
	//地雷のパラメータ
	explosionManager_->SetExplosionParameter(gameMineParam_);
	//弓のパラメータ
	for(GameObject* bowObject : defenseObjectData_.GetDataByType(DefenseObjectType::kBow)) {
		BowTower* bow = bowObject->GetComponent<BowTower>();
		if(!bow) {
			continue;
		}
		bow->SetAttackInterval(bowParam_.fireInterval);
		//弓に敵を設定
		bow->SetTargets(targetObjects_);
	}
	arrowManager_->SetAttackPower(bowParam_.arrowPower);
}

//経路の作り直しが必要かを設定
void DefenseObjectManager::SetIsNeedsPathRebuild(bool isNeedsPathRebuild) {
	isNeedsPathRebuild_ = isNeedsPathRebuild;
}

//弓の探索範囲を取得
float DefenseObjectManager::GetBowScanRadius() const {
	return bowScanRadius_;
}

//モデル名によって追加するコンポーネントを変える
void DefenseObjectManager::AddComponentsByModelName(const std::string& modelName,GameObject* gameObject) {
	//モデルが壁なら
	if(modelName == GetModelNameByModelType(DefenseObjectType::kWall)) {
		Wall* wall = gameObject->AddComponent<Wall>();
		wall->SetParameter(wallParam_);
	}
	//モデルが弓タワーなら
	if(modelName == GetModelNameByModelType(DefenseObjectType::kBow)) {
		BowTower* bowTower = gameObject->AddComponent<BowTower>();
		bowTower->Setup(arrowManager_,bowScanRadius_);
		bowTower->SetAttackInterval(bowParam_.fireInterval);
		bowTower->SetTargets(targetObjects_);
	}
	//モデルが氷結タワーなら
	if(modelName == GetModelNameByModelType(DefenseObjectType::kFreeze)) {
		FreezeTower* freezeTower = gameObject->AddComponent<FreezeTower>();
		freezeTower->Setup(iceRingManager_);
		freezeTower->SetAttackRange(freezeAttackRadius_);
		//衝突判定の追加
		SphereCollider* sphereCollider = gameObject->AddComponent<SphereCollider>();
		sphereCollider->SetRadius(freezeAttackRadius_);
		sphereCollider->SetIsTrigger(true);
	}
	//モデルが雷タワーなら
	if(modelName == GetModelNameByModelType(DefenseObjectType::kThunder)) {
		ThunderTower* thunderTower = gameObject->AddComponent<ThunderTower>();
		thunderTower->Setup(lightningStrikeManager_);
		//衝突判定の追加
		SphereCollider* sphereCollider = gameObject->AddComponent<SphereCollider>();
		sphereCollider->SetRadius(thunderAttackRadius_);
		sphereCollider->SetIsTrigger(true);
	}
	//モデルが地雷なら
	if(modelName == GetModelNameByModelType(DefenseObjectType::kGameMine)) {
		GameMine* gameMine = gameObject->AddComponent<GameMine>();
		gameMine->Setup(explosionManager_);
		//衝突判定の追加
		SphereCollider* sphereCollider = gameObject->AddComponent<SphereCollider>();
		sphereCollider->SetRadius(gameMineTriggerRadius_);
		sphereCollider->SetIsTrigger(true);
	}
}

//ディフェンスオブジェクトごとにインジケーターの生成
void DefenseObjectManager::CreateRangeIndicator(const std::string& modelName,GameObject* defenseObject) {
	//壁なら
	if(modelName == GetModelNameByModelType(DefenseObjectType::kWall)) {
		return;
	}
	//インジケータのオブジェクトを追加
	GameObject* sensor = scene_->CreateGameObject();
	sensor->SetName("探索範囲");
	//親子付け
	sensor->AttachTo(defenseObject,false);
	//球のコライダーを追加
	SphereCollider* sphereCollider = sensor->AddComponent<SphereCollider>();
	sphereCollider->SetBodyType(BodyType::kDynamic);
	sphereCollider->SetIsTrigger(true);
	sphereCollider->SetRadius(3.0f);

	//各モデルのインジケータを生成
	if(modelName == GetModelNameByModelType(DefenseObjectType::kBow)) {
		//弓モデルの場合
		//扇形の表示だけを拡縮する
		GameObject* visual = scene_->CreateGameObject();
		visual->SetName("visual");
		visual->AttachTo(sensor,false);

		//インジケーターのTransform
		Transform& indicatorTransform = visual->GetTransform();
		indicatorTransform.translate.y = -0.45f;
		indicatorTransform.SetEulerAngleDegrees({0.0f,180.0f,0.0f});

		//モデルを設定
		Object3d* object3d = visual->AddComponent<Object3d>();
		object3d->SetModel("scanRange");
		object3d->SetMaterialInstance(0,scene_->GetMaterialInstance("bowIndicatorMat"));

		//インジケータの設定
		Indicator* indicator = sensor->AddComponent<Indicator>();
		//見た目だけのオブジェクトを設定
		indicator->SetVisualObject(visual);
		//表示する半径を設定
		indicator->SetShowTargetRadius(bowScanRadius_);
	} else if(modelName == GetModelNameByModelType(DefenseObjectType::kThunder)) {
		//雷のタワーの場合
		//円形の表示だけを拡縮する
		GameObject* visual = scene_->CreateGameObject();
		visual->SetName("visual");
		visual->AttachTo(sensor,false);

		//インジケーターのTransform
		Transform& indicatorTransform = visual->GetTransform();
		indicatorTransform.translate.y = -0.45f;

		//モデルを設定
		Object3d* object3d = visual->AddComponent<Object3d>();
		object3d->SetModel("attackRange");
		object3d->SetMaterialInstance(0,scene_->GetMaterialInstance("thunderIndicatorMat"));

		//インジケータの設定
		Indicator* indicator = sensor->AddComponent<Indicator>();
		//見た目だけのオブジェクトを設定
		indicator->SetVisualObject(visual);
		//表示する半径を設定
		indicator->SetShowTargetRadius(thunderAttackRadius_);
	} else if(modelName == GetModelNameByModelType(DefenseObjectType::kFreeze)) {
		//氷結のタワーの場合
		//円形の表示だけを拡縮する
		GameObject* visual = scene_->CreateGameObject();
		visual->SetName("visual");
		visual->AttachTo(sensor,false);

		//インジケーターのTransform
		Transform& indicatorTransform = visual->GetTransform();
		indicatorTransform.translate.y = -0.45f;

		//モデルを設定
		Object3d* object3d = visual->AddComponent<Object3d>();
		object3d->SetModel("attackRange");
		object3d->SetMaterialInstance(0,scene_->GetMaterialInstance("freezeIndicatorMat"));

		//インジケータの設定
		Indicator* indicator = sensor->AddComponent<Indicator>();
		//見た目だけのオブジェクトを設定
		indicator->SetVisualObject(visual);
		//表示する半径を設定
		indicator->SetShowTargetRadius(freezeAttackRadius_);
	} else if(modelName == GetModelNameByModelType(DefenseObjectType::kGameMine)) {
		//地雷の場合
		//円形の表示だけを拡縮する
		GameObject* visual = scene_->CreateGameObject();
		visual->SetName("visual");
		visual->AttachTo(sensor,false);

		//インジケーターのTransform
		Transform& indicatorTransform = visual->GetTransform();
		indicatorTransform.translate.y = -0.4f;

		//モデルを設定
		Object3d* object3d = visual->AddComponent<Object3d>();
		object3d->SetModel("attackRange");
		object3d->SetMaterialInstance(0,scene_->GetMaterialInstance("gameMineIndicatorMat"));

		//インジケータの設定
		Indicator* indicator = sensor->AddComponent<Indicator>();
		//見た目だけのオブジェクトを設定
		indicator->SetVisualObject(visual);
		//表示する半径を設定
		indicator->SetShowTargetRadius(gameMineTriggerRadius_);

		//爆発範囲を表示用
		GameObject* explosionRangeObject = scene_->CreateGameObject();
		explosionRangeObject->SetName("explosionRange");
		explosionRangeObject->AttachTo(sensor,false);

		//インジケーターのTransform
		Transform& explosionIndicatorTransform = explosionRangeObject->GetTransform();
		explosionIndicatorTransform.translate.y = -0.45f;

		//モデルを設定
		Object3d* explosionIndicatorObject3d = explosionRangeObject->AddComponent<Object3d>();
		explosionIndicatorObject3d->SetModel("attackRange");
		explosionIndicatorObject3d->SetMaterialInstance(0,scene_->GetMaterialInstance("explosionIndicatorMat"));

		//インジケータの設定
		Indicator* explosionIndicator = sensor->AddComponent<Indicator>();
		//見た目だけのオブジェクトを設定
		explosionIndicator->SetVisualObject(explosionRangeObject);
		//表示する半径を設定
		explosionIndicator->SetShowTargetRadius(explosionManager_->GetExplosionRange());

		//BaseDefenseObjectの取得
		GameMine* gameMine = defenseObject->GetComponent<GameMine>();
		if(!gameMine) {
			Logger::OutputLog("GameMineが取得できませんでした");
			assert(false);
			return;
		}
		gameMine->RegisterExplosionIndicator(explosionIndicator);
	}
}

//モデル名ごとにHPを設定
void DefenseObjectManager::SetHPByModelName(const std::string& modelName,Health* health) {
	//他はHPを統一
	health->SetMaxHp(defenseObjectHP_);
	//壁なら
	if(modelName == GetModelNameByModelType(DefenseObjectType::kWall)) {
		health->SetMaxHp(wallParam_.hp);
	}
	//HPバーの生成
	CreateHealthBar(health,scene_->GetMaterialInstance("defenseHPBarMat"));
}

//HPバーの生成
void DefenseObjectManager::CreateHealthBar(Health* health,const std::shared_ptr<MaterialInstance>& materialInstance) {
	//接続されているGameObjectを取得
	GameObject* gameObject = health->GetOwner();

	//HPバーの子オブジェクトを作成
	GameObject* healthObject = scene_->CreateGameObject();
	healthObject->SetName("HPバー");
	healthObject->GetTransform().translate.y = 2.0f;
	//親子付け
	healthObject->AttachTo(gameObject,false);

	//Object3dの追加
	Object3d* healthBarObject3d = healthObject->AddComponent<Object3d>();
	healthBarObject3d->SetModel("healthBar");
	healthBarObject3d->SetRenderTransformMode(RenderTransformMode::kScreenAlignedBillboard);
	healthBarObject3d->SetMaterialInstance(0,materialInstance);
	//HealthBarを追加
	HealthBar* healthBar = healthObject->AddComponent<HealthBar>();
	healthBar->Setup(health);

	//HPが満タンのときの半分の横幅を取得
	constexpr float kBarMeshWidth = 0.5f;
	const float halfFullWidth = kBarMeshWidth * healthBar->GetFullBarScale() / 2.0f;
	healthBarObject3d->SetBillboardHorizontalOffset(-halfFullWidth);

	//HealthBarの後ろ背景
	GameObject* healthBarBgObject = scene_->CreateGameObject();
	//Transformの調整
	Transform& bgTransform = healthBarBgObject->GetTransform();
	const Transform& barTransform = healthObject->GetTransform();
	bgTransform.translate = barTransform.translate;
	bgTransform.scale.x = healthBar->GetFullBarScale();
	bgTransform.scale.y = barTransform.scale.y;
	healthBarBgObject->SetName("HPバーの背景");

	//親子付け
	healthBarBgObject->AttachTo(gameObject,false);

	//Object3dの追加
	Object3d* healthBarBgObject3d = healthBarBgObject->AddComponent<Object3d>();
	healthBarBgObject3d->SetModel("healthBar");
	healthBarBgObject3d->SetRenderTransformMode(RenderTransformMode::kScreenAlignedBillboard);
	healthBarBgObject3d->SetMaterialInstance(0,scene_->GetMaterialInstance("hpBarBgMat"));
	healthBarBgObject3d->SetBillboardDepthOffset(0.01f);
	healthBarBgObject3d->SetBillboardHorizontalOffset(-halfFullWidth);
}

//壁が壊されているか確認
void DefenseObjectManager::CheckWallBroken() {
	//作り直しが行われているなら
	if(isNeedsPathRebuild_) {
		return;
	}

	for(auto& defenseObject : defenseObjectData_.GetDataByType(DefenseObjectType::kWall)) {
		//アクティブじゃなければ
		if(!defenseObject->IsActive()) {
			continue;
		}

		//壁を取得
		Wall* wall = defenseObject->GetComponent<Wall>();
		if(!wall) {
			continue;
		}

		//壁が壊されていたら
		if(wall->IsBreak()) {
			isNeedsPathRebuild_ = true;
		}
	}
}

//地雷が起爆されているか確認
void DefenseObjectManager::CheckMineDetonated() {
	//作り直しが行われているなら
	if(isNeedsPathRebuild_) {
		return;
	}

	for(auto& defenseObject : defenseObjectData_.GetDataByType(DefenseObjectType::kGameMine)) {
		//アクティブじゃなければ
		if(!defenseObject->IsActive()) {
			continue;
		}

		//壁を取得
		GameMine* gamaMine = defenseObject->GetComponent<GameMine>();
		if(!gamaMine) {
			continue;
		}

		//起爆しているか
		if(gamaMine->IsDetonated()) {
			isNeedsPathRebuild_ = true;
		}
	}
}
