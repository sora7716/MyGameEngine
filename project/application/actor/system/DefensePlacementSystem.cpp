#include "DefensePlacementSystem.h"
#include "BaseScene.h"
#include "GameObject.h"
#include "Object3d.h"
#include "BoxCollider.h"
#include "BaseDefenseObject.h"
#include "PlacementPreviewComponent.h"
#include "DefenseRotationComponent.h"
#include "PlacementSwitchComponent.h"
#include "DefensePlaceComponent.h"
#include "MapChipField.h"
#include "Color.h"
#include "Wall.h"
#include "BowTower.h"
#include "FreezeTower.h"
#include "ThunderTower.h"
#include "GameMine.h"
#include "Indicator.h"
#include "SphereCollider.h"
#include "Health.h"
#include "HealthBar.h"
#include "Logger.h"
#include "ExplosionSystem.h"
#include "DefenseObjectSystem.h"
#include <cassert>
using namespace mapChipDesc;

//コンストラクタ
DefensePlacementSystem::DefensePlacementSystem(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
DefensePlacementSystem::~DefensePlacementSystem() {
}

//セットアップ
void DefensePlacementSystem::Setup(MapChipField* mapChipField,GameObject* playerObject,DefenseObjectSystem* defenseObjectSystem) {
	//マップチップフィールドの記録
	assert(mapChipField);
	mapChipField_ = mapChipField;
	//プレイヤーのゲームオブジェクトを記録
	assert(playerObject);
	playerObject_ = playerObject;
	//防衛オブジェクトの管理システムを記録
	assert(defenseObjectSystem);
	defenseObjectSystem_ = defenseObjectSystem;
}

//初期化
void DefensePlacementSystem::Initialize() {
	scene_ = GetOwner()->GetCurrentScene();

	//オブジェクトの設置予定地の生成
	CreatePlacementPreview();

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

	//防衛オブジェクトのHPのマテリアル
	scene_->AddMaterialInstance("defenseHPBarMat");
	MaterialInstance* defenseHPBarMat = scene_->FindMaterialInstance("defenseHPBarMat");
	defenseHPBarMat->SetParameter("color",Color::ColorCodeTransform("#0D7A1AFF"));
	defenseHPBarMat->SetParameter("enabledLighting",uint32_t{0});
}

//更新
void DefensePlacementSystem::Update() {
	//モデルが切り替わったら回転をリセット
	if(placementSwitchComponent_->IsSwitched()) {
		defenseRotationComponent_->ResetRotation();
	}

	//ディフェンスオブジェクトの設置
	if(placementPreviewComponent_->GetEnabledRequest()) {
		CreateDefenseObject();
	}

	//オブジェクトの設置予定地の更新
	UpdatePlacementPreviewObject();
}

//複製
std::unique_ptr<Component> DefensePlacementSystem::Clone(GameObject* gameObject) const {
	std::unique_ptr<DefensePlacementSystem>cloneInstance = std::make_unique<DefensePlacementSystem>(gameObject);

	cloneInstance->SetEnabled(this->IsEnabled());

	cloneInstance->mapChipField_ = this->mapChipField_;
	cloneInstance->playerObject_ = this->playerObject_;
	cloneInstance->enemyObjects_ = this->enemyObjects_;
	cloneInstance->defenseObjectSystem_ = this->defenseObjectSystem_;
	cloneInstance->isPlacementEnabled_ = this->isPlacementEnabled_;
	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string DefensePlacementSystem::GetTypeName() const {
	return "DefensePlacementSystem";
}

//設置予定を表示/非表示の取得
PlacementPreviewComponent* DefensePlacementSystem::GetPlacementPreview() const {
	return placementPreviewComponent_;
}

//設置するオブジェクトの切り替えの取得
PlacementSwitchComponent* DefensePlacementSystem::GetPlacementSwitch() const {
	return placementSwitchComponent_;
}

//設置オブジェクトの回転の取得
DefenseRotationComponent* DefensePlacementSystem::GetDefenseRotation() const {
	return defenseRotationComponent_;
}

//オブジェクトの設置する機能の取得
DefensePlaceComponent* DefensePlacementSystem::GetDefensePlace() const {
	return defensePlaceComponent_;
}

//オブジェクトの設置予定地の生成
void DefensePlacementSystem::CreatePlacementPreview() {
	//マテリアルを生成
	scene_->AddMaterialInstance("previewMat");//防衛オブジェクト
	scene_->AddMaterialInstance("previewIndicatorMat");//インジケータ

	//ゲームオブジェクトを生成
	placementPreviewObject_ = scene_->CreateGameObject();
	GameObject* gameObject = placementPreviewObject_;
	Transform& transform = gameObject->GetTransform();
	transform.translate.z = 1.0f;
	gameObject->SetName("設置予定地");

	//Object3dの設定
	placementPreviewObject3d_ = gameObject->AddComponent<Object3d>();

	//設置予定地の表示/非表示用の機能を追加
	placementPreviewComponent_ = gameObject->AddComponent<PlacementPreviewComponent>();

	//設置物の回転用機能を追加
	defenseRotationComponent_ = gameObject->AddComponent<DefenseRotationComponent>();

	//設置物の切り替え用機能を追加
	placementSwitchComponent_ = gameObject->AddComponent<PlacementSwitchComponent>();
	//設置物の切り替え用機能のセットアップ
	placementSwitchComponent_->Setup(kDefenseObjectModelNameList);

	//オブジェクトの設置する機能を追加
	defensePlaceComponent_ = gameObject->AddComponent<DefensePlaceComponent>();

	//BaseDefenderObjectを追加
	defenseObject_ = gameObject->AddComponent<BaseDefenseObject>();

	//衝突判定を設定
	placementPreviewBoxCollider_ = gameObject->AddComponent<BoxCollider>();
	placementPreviewBoxCollider_->SetIsTrigger(true);

	//インジケータを作成
	placementPreviewIndicatorObject_ = scene_->CreateGameObject();
	placementPreviewIndicatorObject_->AttachTo(gameObject,false);
	//Object3dの追加
	placementPreviewIndicatorObject3d_ = placementPreviewIndicatorObject_->AddComponent<Object3d>();
}

//オブジェクトのおける位置のインデックスを取得
bool DefensePlacementSystem::TryGetPlacementIndex(const Vector3& position,Vector3Int& index) {
	//今いるインデックスを取得
	Vector3Int currentIndex = mapChipField_->GetMapChipIndexByPosition(position);
	//足元のインデックスを取得
	Vector3Int underIndex = {currentIndex.x,currentIndex.y - 1,currentIndex.z};
	//足元のステータスを取得
	//検索キーに値を代入
	index = currentIndex;

	//足元にブロックがなければ
	if(!mapChipField_->CheckOnCollisionMapChipBlock(underIndex)) {
		return false;
	}

	//現在のステータスを取得
	if(mapChipField_->CheckOnCollisionMapChipBlock(currentIndex)) {
		return false;
	}

	//現在のモデルが壁だった場合
	std::string modelName = placementSwitchComponent_->GetCurrentModelName();
	if(modelName == defenseObjectSystem_->GetModelNameByModelType(DefenseModelType::kWall)) {
		//モデルの向きを取得
		DefenseOrientation orientation = defenseRotationComponent_->GetDefenseOrientation();
		//横回転の場合
		if(orientation == DefenseOrientation::kHorizontal) {
			//右側にブロックがあるか
			Vector3Int rightIndex = {currentIndex.x + 1,currentIndex.y,currentIndex.z};
			if(mapChipField_->CheckOnCollisionMapChipBlock(rightIndex)) {
				return false;
			}

			//左側にブロックがあるか
			Vector3Int leftIndex = {currentIndex.x - 1,currentIndex.y,currentIndex.z};
			if(mapChipField_->CheckOnCollisionMapChipBlock(leftIndex)) {
				return false;
			}

			//右下側にブロックがあるか
			Vector3Int rightUnderIndex = {currentIndex.x + 1,currentIndex.y - 1,currentIndex.z};
			if(!mapChipField_->CheckOnCollisionMapChipBlock(rightUnderIndex)) {
				return false;
			}

			//左下側にブロックがあるか
			Vector3Int leftUnderIndex = {currentIndex.x - 1,currentIndex.y - 1,currentIndex.z};
			if(!mapChipField_->CheckOnCollisionMapChipBlock(leftUnderIndex)) {
				return false;
			}
		}

		//縦回転の場合
		if(orientation == DefenseOrientation::kVertical) {
			//前側にブロックがあるか
			Vector3Int frontIndex = {currentIndex.x,currentIndex.y,currentIndex.z + 1};
			if(mapChipField_->CheckOnCollisionMapChipBlock(frontIndex)) {
				return false;
			}

			//後側にブロックがあるか
			Vector3Int backIndex = {currentIndex.x,currentIndex.y,currentIndex.z - 1};
			if(mapChipField_->CheckOnCollisionMapChipBlock(backIndex)) {
				return false;
			}

			//前下側にブロックがあるか
			Vector3Int frontUnderIndex = {currentIndex.x,currentIndex.y - 1,currentIndex.z + 1};
			if(!mapChipField_->CheckOnCollisionMapChipBlock(frontUnderIndex)) {
				return false;
			}

			//後下側にブロックがあるか
			Vector3Int backUnderIndex = {currentIndex.x,currentIndex.y - 1,currentIndex.z - 1};
			if(!mapChipField_->CheckOnCollisionMapChipBlock(backUnderIndex)) {
				return false;
			}
		}
	}

	return true;
}

//ディフェンス用のオブジェクトの生成
void DefensePlacementSystem::CreateDefenseObject() {
	//設置の要求がない場合
	if(!defensePlaceComponent_->GetConfirmRequest()) {
		return;
	}

	//設置要求をリセット
	defensePlaceComponent_->SetConfirmRequest(false);

	//設置できない場合
	if(!isPlacementEnabled_ || defenseObject_->IsOverlappingDefense()) {
		return;
	}

	//モデル名を取得
	std::string modelName = placementSwitchComponent_->GetCurrentModelName();

	//防衛オブジェクトの設置
	defenseObjectSystem_->PlaceDefenseObject(modelName,placementPreviewObject_);
}

//オブジェクトの設置予定地の更新
void DefensePlacementSystem::UpdatePlacementPreviewObject() {
	//設置オブジェクトの回転が行えるかを設定
	defenseRotationComponent_->SetIsRunning(placementPreviewComponent_->GetEnabledRequest());
	//オブジェクトの切り替えが行えるかを設定
	placementSwitchComponent_->SetIsRunning(placementPreviewComponent_->GetEnabledRequest());

	//そもそも表示されて無ければ
	if(!placementPreviewComponent_->GetEnabledRequest()) {
		//衝突判定
		placementPreviewBoxCollider_->SetEnabled(false);
		//インジケータも非表示
		placementPreviewIndicatorObject3d_->SetEnabled(false);
		return;
	}

	//衝突判定
	placementPreviewBoxCollider_->SetEnabled(true);

	//モデル名
	std::string modelName = placementSwitchComponent_->GetCurrentModelName();
	//モデル名によってコライダー形や位置を変更
	defenseObjectSystem_->SwitchDefenseObjectCollider(modelName,placementPreviewBoxCollider_);

	//ブロックのおける位置を探す
	Matrix4x4 worldMatrix = Matrix4x4::Identity4x4();
	if(playerObject_) {
		worldMatrix = playerObject_->GetWorldMatrix();
	}
	Vector3 searchPos = Vector3::GetForward() * worldMatrix;
	isPlacementEnabled_ = TryGetPlacementIndex(searchPos,placementPreviewIndex_);

	//モデルを設定
	placementPreviewComponent_->SetModel(placementSwitchComponent_->GetCurrentModelName());

	//ブロックのおけるワールド座標の取得
	Vector3 placementPreviewPos = mapChipField_->GetMapChipPositionByIndex(placementPreviewIndex_);


	//マテリアルインスタンスを取得
	MaterialInstance* previewMat = scene_->FindMaterialInstance("previewMat");
	MaterialInstance* previewIndicatorMat = scene_->FindMaterialInstance("previewIndicatorMat");
	//マテリアルの色を設定
	Color previewMatColor = {1.0f,0.0f,0.0f,0.5f};
	//インジケータの色
	Color previewIndicatorMatColor = {1.0f,0.12f,0.12f,0.5f};

	//おける位置にいる場合
	if(isPlacementEnabled_ && !defenseObject_->IsOverlappingDefense()) {
		//おける位置にいた場合マテリアルを変更
		previewMatColor = {0.06f,0.65f,0.27f,0.65f};
		//インジケータの色
		previewIndicatorMatColor = {0.06f,0.65f,0.27f,0.2f};
	}
	//色をマテリアルインスタンスに設定
	previewMat->SetParameter("color",previewMatColor);
	//ライティングを切る
	previewMat->SetParameter("enabledLighting",uint32_t{0});

	//インジケータの色を設定
	previewIndicatorMat->SetParameter("color",previewIndicatorMatColor);
	//ライティングを切る
	previewIndicatorMat->SetParameter("enabledLighting",uint32_t{0});

	//各メッシュにカラーを設定
	for(uint32_t i = 0; i < placementPreviewObject3d_->GetMaterialInstances().size(); i++) {
		placementPreviewObject3d_->SetMaterialInstance(i,scene_->GetMaterialInstance("previewMat"));
	}

	//インジケータの生成
	SwitchPlacementIndicator(modelName,scene_->GetMaterialInstance("previewIndicatorMat"));

	//座標を設定
	placementPreviewComponent_->SetPosition(placementPreviewPos);
}

//設置予定のモデルによって表示するインジケータの切り替え
void DefensePlacementSystem::SwitchPlacementIndicator(const std::string& modelName,const std::shared_ptr<MaterialInstance>& materialInstance) {
	//インジケータを非表示
	placementPreviewIndicatorObject3d_->SetEnabled(false);
	//壁なら
	if(modelName == defenseObjectSystem_->GetModelNameByModelType(DefenseModelType::kWall)) {
		return;
	}

	//インジケーターのTransform
	Transform& indicatorTransform = placementPreviewIndicatorObject_->GetTransform();
	if(modelName == defenseObjectSystem_->GetModelNameByModelType(DefenseModelType::kBow)) {
		//弓のタワーなら
		//インジケータを表示
		placementPreviewIndicatorObject3d_->SetEnabled(true);

		//位置を設定
		indicatorTransform.translate.y = -0.45f;
		//角度を設定
		indicatorTransform.SetEulerAngleDegrees({0.0f,180.0f,0.0f});
		//弓の探索範囲
		float bowScanRadius = defenseObjectSystem_->GetBowScanRadius();
		//サイズを設定
		indicatorTransform.scale = {bowScanRadius,bowScanRadius,bowScanRadius};

		//モデルとマテリアルの設定
		placementPreviewIndicatorObject3d_->SetModel("scanRange");
		placementPreviewIndicatorObject3d_->SetMaterialInstance(0,materialInstance);
	} else if(modelName == defenseObjectSystem_->GetModelNameByModelType(DefenseModelType::kThunder)) {
		//雷のタワーなら
		//インジケータを表示
		placementPreviewIndicatorObject3d_->SetEnabled(true);

		//位置を設定
		indicatorTransform.translate.y = -0.45f;
		//雷の攻撃範囲
		float thunderAttackRadius = defenseObjectSystem_->GetThunderAttackRadius();
		//サイズを設定
		indicatorTransform.scale = {thunderAttackRadius,thunderAttackRadius,thunderAttackRadius};

		//モデルとマテリアルの設定
		placementPreviewIndicatorObject3d_->SetModel("attackRange");
		placementPreviewIndicatorObject3d_->SetMaterialInstance(0,materialInstance);
	} else if(modelName == defenseObjectSystem_->GetModelNameByModelType(DefenseModelType::kFreeze)) {
		//氷結のタワーなら
		//インジケータを表示
		placementPreviewIndicatorObject3d_->SetEnabled(true);

		//位置を設定
		indicatorTransform.translate.y = -0.45f;
		//氷の攻撃範囲
		float freezeAttackRadius = defenseObjectSystem_->GetFreezeAttackRadius();
		//サイズを設定
		indicatorTransform.scale = {freezeAttackRadius,freezeAttackRadius,freezeAttackRadius};

		//モデルとマテリアルの設定
		placementPreviewIndicatorObject3d_->SetModel("attackRange");
		placementPreviewIndicatorObject3d_->SetMaterialInstance(0,materialInstance);
	} else if(modelName == defenseObjectSystem_->GetModelNameByModelType(DefenseModelType::kGameMine)) {
		//地雷なら
		//インジケータを表示
		placementPreviewIndicatorObject3d_->SetEnabled(true);

		//位置を設定
		indicatorTransform.translate.y = -0.45f;
		//地雷の起爆範囲
		float gameMineTriggerRange = defenseObjectSystem_->GetGameMineTriggerRadius();
		//サイズを設定
		indicatorTransform.scale = {gameMineTriggerRange,gameMineTriggerRange,gameMineTriggerRange};

		//モデルとマテリアルの設定
		placementPreviewIndicatorObject3d_->SetModel("attackRange");
		placementPreviewIndicatorObject3d_->SetMaterialInstance(0,materialInstance);
	}
}