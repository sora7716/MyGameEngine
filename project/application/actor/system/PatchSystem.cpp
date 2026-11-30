#include "PatchSystem.h"
#include "RandomUtility.h"
#include "DefenseObjectSystem.h"
#include "GameObject.h"
#include "ImGuiManager.h"
#include <cassert>
#include <algorithm>

//コンストラクタ
PatchSystem::PatchSystem(GameObject* gameObject) :Component(gameObject) {
}

//デストラクタ
PatchSystem::~PatchSystem() {
}

//セットアップ
void PatchSystem::Setup(DefenseObjectSystem* defenseObjectSystem) {
	//防衛オブジェクトを記録
	assert(defenseObjectSystem);
	defenseObjectSystem_ = defenseObjectSystem;
	//ランダムユーティリティの生成
	randomUtility_ = RandomUtility::Create();
}

//初期化
void PatchSystem::Initialize() {
	//バフ率とナーフ率をランキングごとの対応表の初期化
	rankRateTable_[0] = {10.0f,65.0f};
	rankRateTable_[1] = {20.0f,45.0f};
	rankRateTable_[2] = {25.0f,25.0f};
	rankRateTable_[3] = {45.0f,20.0f};
	rankRateTable_[4] = {65.0f,10.0f};
}

//更新
void PatchSystem::Update() {
	//各防衛オブジェクトの数をカウント
	CountActiveDefenseObject();

	//パッチの処理
	ProcessPatch();
}

//デバッグでImGuiを使えるようにする
void PatchSystem::DebugImGui() {
#ifdef USE_IMGUI
	ImGui::Begin("配置している数");
	ImGui::Text("壁の数:%d",defenseObjectCounter_.wall);
	ImGui::Text("雷のタワーの数:%d",defenseObjectCounter_.thunder);
	ImGui::Text("氷結のタワーの数:%d",defenseObjectCounter_.freeze);
	ImGui::Text("弓のタワーの数:%d",defenseObjectCounter_.bow);
	ImGui::Text("地雷の数:%d",defenseObjectCounter_.gameMine);
	ImGui::Separator();
	ImGui::Text("壁.hp:%.2f->%.2f",prevPram_.wall.hp,newPram_.wall.hp);
	ImGui::Text("壁.healAmount:%.2f->%.2f",prevPram_.wall.healAmount,newPram_.wall.healAmount);
	ImGui::Text("雷.damage:%.2f->%.2f",prevPram_.thunder.damage,newPram_.thunder.damage);
	ImGui::Text("雷.tickInterval:%.2f->%.2f",prevPram_.thunder.tickInterval,newPram_.thunder.tickInterval);
	ImGui::Text("氷.maxDuration:%.2f->%.2f",prevPram_.freeze.maxDuration,newPram_.freeze.maxDuration);
	ImGui::Text("氷.slowRate:%.2f->%.2f",prevPram_.freeze.slowRate,newPram_.freeze.slowRate);
	ImGui::Text("弓.arrowPower:%.2f->%.2f",prevPram_.bow.arrowPower,newPram_.bow.arrowPower);
	ImGui::Text("弓.fireInterval:%.2f->%.2f",prevPram_.bow.fireInterval,newPram_.bow.fireInterval);
	ImGui::Text("地雷.explosionPower:%.2f->%.2f",prevPram_.gameMine.explosionPower,newPram_.gameMine.explosionPower);
	ImGui::Text("地雷.explosionRange:%.2f->%.2f",prevPram_.gameMine.explosionRange,newPram_.gameMine.explosionRange);
	ImGui::End();
#endif // USE_IMGUI
}

//プロパティ一覧を登録
void PatchSystem::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
	registry->Add("設置フェーズの終了を通知",isPlacementPhaseEnd_);
	registry->Add("ウェーブの終了を通知",isWaveEnd_);
	registry->Add("確率の上がり幅(最小)",minChanceIncrease_);
	registry->Add("確率の上がり幅(最大)",maxChanceIncrease_);
}

//複製
std::unique_ptr<Component> PatchSystem::Clone(GameObject* gameObject) const {
	std::unique_ptr<PatchSystem>cloneInstance = std::make_unique<PatchSystem>(gameObject);

	//初期化
	cloneInstance->Initialize();

	//設定の複製
	cloneInstance->SetEnabled(this->IsEnabled());

	return cloneInstance;
}

//コンポーネントのタイプ名を返す
std::string PatchSystem::GetTypeName() const {
	return "PatchSystem";
}

//ウェーブの終了を通知を設定
void PatchSystem::SetIsWaveEnd(bool isWaveEnd) {
	isWaveEnd_ = isWaveEnd;
}

//設置フェーズの終了を通知を設定
void PatchSystem::SetIsPlacementPhaseEnd(bool isPlacementPhaseEnd) {
	isPlacementPhaseEnd_ = isPlacementPhaseEnd;
}

//パッチの処理
void PatchSystem::ProcessPatch() {
	//ウェーブが終了していなければ
	if(!isWaveEnd_) {
		return;
	}

	//ウェーブの終了通知をリセット
	isWaveEnd_ = false;

	//現在のパラメータを取得
	prevPram_ = defenseObjectSystem_->GetDefenseObjectParam();

	//各オブジェクトのタイプと配置数をまとめた配列
	std::array<DefenseObjectEntry,kDefenseObjectTypeCount>rankings = {{
		{DefenseObjectType::kWall,defenseObjectCounter_.wall},
		{DefenseObjectType::kThunder,defenseObjectCounter_.thunder},
		{DefenseObjectType::kFreeze,defenseObjectCounter_.freeze},
		{DefenseObjectType::kBow,defenseObjectCounter_.bow},
		{DefenseObjectType::kGameMine,defenseObjectCounter_.gameMine},
		}};

	//降順にソート
	std::sort(rankings.begin(),rankings.end(),[](const auto& left,const auto& right) {return left.count > right.count; });

	//抽選結果を取得
	const auto& linkRollResult = RollPatchResults(rankings);

	//パッチを行う
	ApplyPatch(linkRollResult);

	//パッチの結果を防衛オブジェクトのパラメータに反映
	defenseObjectSystem_->SetDefenseObjectParam(newPram_);
}

//オブジェクトのタイプからシーンに出ている数を取得
uint32_t PatchSystem::GetCountActiveDefenseObjectsByType(const DefenseObjectData& data,DefenseObjectType type) {
	uint32_t count = 0;
	//防衛オブジェクトの検索キー
	uint32_t index = static_cast<uint32_t>(type);
	//壁の防衛オブジェクトにアクセス
	for(GameObject* defenseObject : data.data[index]) {
		if(defenseObject->IsActive()) {
			count++;
		}
	}
	return count;
}

//各防衛オブジェクトの数をカウント
void PatchSystem::CountActiveDefenseObject() {
	//設置フェーズが終了していなければ
	if(!isPlacementPhaseEnd_) {
		return;
	}

	//防衛オブジェクトのデータ
	const DefenseObjectData& data = defenseObjectSystem_->GetDefenseObjectData();

	//壁の数を数える
	defenseObjectCounter_.wall = GetCountActiveDefenseObjectsByType(data,DefenseObjectType::kWall);
	//雷のタワーの数を数える
	defenseObjectCounter_.thunder = GetCountActiveDefenseObjectsByType(data,DefenseObjectType::kThunder);
	//氷結のタワーの数を数える
	defenseObjectCounter_.freeze = GetCountActiveDefenseObjectsByType(data,DefenseObjectType::kFreeze);
	//弓のタワーの数を数える
	defenseObjectCounter_.bow = GetCountActiveDefenseObjectsByType(data,DefenseObjectType::kBow);
	//地雷の数を数える
	defenseObjectCounter_.gameMine = GetCountActiveDefenseObjectsByType(data,DefenseObjectType::kGameMine);
}

//バフかデバフか何もしないかを抽選
PatchSystem::PatchType PatchSystem::RollBuffDeBuffRate(BuffDeBuffRate rate)const {
	//1~100を回す
	float roll = randomUtility_->GetRandomValue(1.0f,100.0f);

	//バフの確率以下なら
	if(roll <= rate.buffRate) {
		return PatchType::kBuff;
	}

	//バフの確率＋デバフの確率以下なら
	if(roll <= rate.buffRate + rate.deBuffRate) {
		return PatchType::kDeBuff;
	}

	//それ以外なら
	return PatchType::kNoChange;
}

//ランキングから抽選結果と防衛オブジェクトの種類をリンクづける
std::array<PatchSystem::LinkedRollResult,kDefenseObjectTypeCount> PatchSystem::RollPatchResults(const std::array<DefenseObjectEntry,kDefenseObjectTypeCount>& rankings) {
	std::array<PatchSystem::LinkedRollResult,kDefenseObjectTypeCount> result = {};
	//各ランキングにアクセス
	for(uint32_t i = 0; i < kDefenseObjectTypeCount; i++) {
		//ランキングの防衛オブジェクトの種類を取得
		DefenseObjectType defenseType = rankings[i].type;
		//ランクごとの倍率を取得
		const auto& rate = rankRateTable_[i];
		//抽選
		PatchType patchType = RollBuffDeBuffRate(rate);
		//リザルトに格納
		result[i].patchType = patchType;
		result[i].defenseType = defenseType;
	}

	return result;
}

//パッチの抽選
void PatchSystem::ApplyPatch(const std::array<PatchSystem::LinkedRollResult,kDefenseObjectTypeCount>& rollPatchResults) {
	//各抽選結果にアクセス
	for(const auto& rollPathResult : rollPatchResults) {
		switch(rollPathResult.defenseType) {
			case DefenseObjectType::kWall:
				newPram_.wall.hp = ApplyBuffOrDeBuff(rollPathResult.patchType,prevPram_.wall.hp);
				newPram_.wall.healAmount = ApplyBuffOrDeBuff(rollPathResult.patchType,prevPram_.wall.healAmount);
				break;
			case DefenseObjectType::kThunder:
				newPram_.thunder.damage = ApplyBuffOrDeBuff(rollPathResult.patchType,prevPram_.thunder.damage);
				newPram_.thunder.tickInterval = ApplyBuffOrDeBuff(rollPathResult.patchType,prevPram_.thunder.tickInterval);
				break;
			case DefenseObjectType::kFreeze:
				newPram_.freeze.maxDuration = ApplyBuffOrDeBuff(rollPathResult.patchType,prevPram_.freeze.maxDuration);
				newPram_.freeze.slowRate = ApplyBuffOrDeBuff(rollPathResult.patchType,prevPram_.freeze.slowRate);
				break;
			case DefenseObjectType::kBow:
				newPram_.bow.arrowPower = ApplyBuffOrDeBuff(rollPathResult.patchType,prevPram_.bow.arrowPower);
				newPram_.bow.fireInterval = ApplyBuffOrDeBuff(rollPathResult.patchType,prevPram_.bow.fireInterval);
				break;
			case DefenseObjectType::kGameMine:
				newPram_.gameMine.explosionPower = ApplyBuffOrDeBuff(rollPathResult.patchType,prevPram_.gameMine.explosionPower);
				newPram_.gameMine.explosionRange = ApplyBuffOrDeBuff(rollPathResult.patchType,prevPram_.gameMine.explosionRange);
				break;
		}
	}
}

//バフを行う
float PatchSystem::ApplyBuff(float baseValue) {
	//割合を取得
	const float increaseRate = randomUtility_->GetRandomValue(minChanceIncrease_,maxChanceIncrease_);

	return baseValue * (1.0f + increaseRate);
}

//デバフを行う
float PatchSystem::ApplyDeBuff(float baseValue) {
	//割合を取得
	const float decreaseRate = randomUtility_->GetRandomValue(minChanceIncrease_,maxChanceIncrease_);

	return baseValue * (1.0f - decreaseRate);
}

//バフまたはデバフを行う
float PatchSystem::ApplyBuffOrDeBuff(PatchType patchType,float baseValue) {
	switch(patchType) {
		case PatchSystem::PatchType::kBuff:
			return ApplyBuff(baseValue);
			break;
		case PatchSystem::PatchType::kDeBuff:
			return ApplyDeBuff(baseValue);
			break;
	}
	return baseValue;
}
