#include "CreateFieldSystem.h"
#include "BaseScene.h"
#include "MapChipField.h"
#include "GameObject.h"
#include "Object3d.h"
#include <cassert>
using namespace mapChipDesc;

//コンストラクタ
CreateFieldSystem::CreateFieldSystem(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
CreateFieldSystem::~CreateFieldSystem() {
}

//セットアップ
void CreateFieldSystem::Setup(const std::string& mapChipCsvName) {
	//マップチップのCSVファイルの記録
	mapChipCsvName_ = mapChipCsvName;
	//マップチップフィールドの生成
	mapChipField_ = MapChipField::Create(mapChipCsvName_);
	//マップの生成
	CreateField();
}

//初期化
void CreateFieldSystem::Initialize() {
	//シーンの取得
	scene_ = GetOwner()->GetCurrentScene();
}

//複製
std::unique_ptr<Component> CreateFieldSystem::Clone(GameObject* gameObject) const {
	std::unique_ptr<CreateFieldSystem>cloneInstance = std::make_unique<CreateFieldSystem>(gameObject);

	cloneInstance->SetEnabled(this->IsEnabled());

	cloneInstance->mapChipCsvName_ = this->mapChipCsvName_;
	cloneInstance->fieldBlockData_ = this->fieldBlockData_;

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string CreateFieldSystem::GetTypeName() const {
	return "CreateFieldSystem";
}

//マップチップフィールドの取得
MapChipField* CreateFieldSystem::GetMapChipField() {
	return mapChipField_.get();
}

//フィールドブロックデータの取得
const FieldBlockData& CreateFieldSystem::GetFieldBlockData() const {
	return fieldBlockData_;
}

//フィールドの生成
void CreateFieldSystem::CreateField() {
	//マップチップのデータ
	MapChipData mapChipData = mapChipField_->GetMapChipData();

	//フィールド
	GameObject* field = GetOwner();
	field->SetName("フィールド");
	//フィールドブロックの配列サイズを設定
	fieldBlockData_.data.resize(mapChipData.data.size());
	//各ブロックを生成
	for(uint32_t z = 0; z < mapChipData.data.size(); z++) {
		//フィールドブロックの配列サイズを設定
		fieldBlockData_.data[z].resize(mapChipData.data[z].size());
		//ステータスのデータを取得
		std::vector<MapChipStatus>mapChipStatusData = mapChipData.data[z];
		for(uint32_t x = 0; x < mapChipStatusData.size(); x++) {
			//ステータス
			MapChipStatus status = mapChipStatusData[x];
			//フィールドブロックの配列サイズを設定
			fieldBlockData_.data[z][x].resize(status.height);
			for(uint32_t y = 0; y < status.height; y++) {
				//空白だった場合
				if(status.type == MapChipType::kBlank) {
					fieldBlockData_.data[z][x][y] = nullptr;
					continue;
				}

				//ゲームオブジェクトの生成
				GameObject* gameObject = scene_->CreateGameObject();
				gameObject->AttachTo(field);
				gameObject->SetName("Block" + std::to_string(z) + "-" + std::to_string(x));
				Vector3Int positionIndex = {
					static_cast<int32_t>(x),
					static_cast<int32_t>(y),
					static_cast<int32_t>(z)
				};
				gameObject->GetTransform().translate = mapChipField_->GetMapChipPositionByIndex(positionIndex);
				Object3d* object3d = gameObject->AddComponent<Object3d>();

				fieldBlockData_.data[z][x][y] = gameObject;

				//モデルを切り替え
				if(status.type == MapChipType::kBlock) {
					object3d->SetModel("block");
				} else {
					object3d->SetModel("roadBlock");
				}
			}
		}
	}
}