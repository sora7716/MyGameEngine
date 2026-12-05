#define NOMINMAX
#include "PatchSystem.h"
#include "RandomUtility.h"
#include "DefenseObjectManager.h"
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
void PatchSystem::Setup(DefenseObjectManager* defenseObjectManager) {
	//防衛オブジェクトを記録
	assert(defenseObjectManager);
	defenseObjectSystem_ = defenseObjectManager;
	//ランダムユーティリティの生成
	randomUtility_ = RandomUtility::Create();
	//初期のパラメータを取得
	beginParam_ = defenseObjectSystem_->GetDefenseObjectParam();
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
	ImGui::Text("壁.hp:%.2f->%.2f",prevParam_.wall.hp,newParam_.wall.hp);
	ImGui::Text("壁.healAmount:%.2f->%.2f",prevParam_.wall.healAmount,newParam_.wall.healAmount);
	ImGui::Text("雷.damage:%.2f->%.2f",prevParam_.thunder.damage,newParam_.thunder.damage);
	ImGui::Text("雷.tickInterval:%.2f->%.2f",prevParam_.thunder.tickInterval,newParam_.thunder.tickInterval);
	ImGui::Text("氷.maxDuration:%.2f->%.2f",prevParam_.freeze.maxDuration,newParam_.freeze.maxDuration);
	ImGui::Text("氷.slowRate:%.2f->%.2f",prevParam_.freeze.slowRate,newParam_.freeze.slowRate);
	ImGui::Text("弓.arrowPower:%.2f->%.2f",prevParam_.bow.arrowPower,newParam_.bow.arrowPower);
	ImGui::Text("弓.fireInterval:%.2f->%.2f",prevParam_.bow.fireInterval,newParam_.bow.fireInterval);
	ImGui::Text("地雷.explosionPower:%.2f->%.2f",prevParam_.gameMine.explosionPower,newParam_.gameMine.explosionPower);
	ImGui::Text("地雷.explosionRange:%.2f->%.2f",prevParam_.gameMine.explosionRange,newParam_.gameMine.explosionRange);
	ImGui::End();
#endif // USE_IMGUI
}

//プロパティ一覧を登録
void PatchSystem::RegisterProperties(PropertyRegistry* registry) {
	Component::RegisterProperties(registry);
	registry->Add("設置フェーズの終了を通知",isPlacementPhaseEnd_);
	registry->Add("ウェーブの終了を通知",isWaveEnd_);
	registry->Add("確率の変動の幅(最小)",minChangeRate_);
	registry->Add("確率の変動の幅(最大)",maxChangeRate_);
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

///ステータス切り替え用の倍率を取得
const PatchSystem::BuffDeBuffRate& PatchSystem::GetChangeStatusRate(DefenseObjectType type) const {
	return changeStatusRates_[static_cast<uint32_t>(type)];
}

//ウェーブの終了
bool PatchSystem::IsWaveEnd() const {
	return isWaveEnd_;
}

//パッチの処理
void PatchSystem::ProcessPatch() {
	//ウェーブが終了していなければ
	if(!isWaveEnd_) {
		return;
	}

	//現在のパラメータを取得
	prevParam_ = defenseObjectSystem_->GetDefenseObjectParam();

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

	//バフデバフの倍率と防衛オブジェクトのタイプをペアにする
	const auto& pairs = MakePairRateAndObjectType(rankings);
	//バフデバフの倍率だけ抽出
	for(const auto& pair : pairs) {
		uint32_t index = static_cast<uint32_t>(pair.defenseType);
		changeStatusRates_[index] = pair.rate;
	}

	//パッチを行う
	ApplyPatch(pairs);

	//パッチの結果を防衛オブジェクトのパラメータに反映
	defenseObjectSystem_->SetDefenseObjectParam(newParam_);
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

//確率と防衛オブジェクトをペアにする
std::array<PatchSystem::PairRateAndObjectType,kDefenseObjectTypeCount> PatchSystem::MakePairRateAndObjectType(const std::array<DefenseObjectEntry,kDefenseObjectTypeCount>& rankings) {
	std::array<PatchSystem::PairRateAndObjectType,kDefenseObjectTypeCount> result = {};
	//各ランキングにアクセス
	uint32_t start = 0;
	while(start < kDefenseObjectTypeCount) {
		//末尾
		uint32_t end = start;

		//次の場所が範囲内、かつ配置数が同じ間 
		while(end + 1 < kDefenseObjectTypeCount && rankings[end + 1].count == rankings[start].count) {
			end = end + 1;
		}

		//平均を出す
		BuffDeBuffRate average = CalculateAverageRate(start,end);
		for(uint32_t j = start; j <= end; j++) {
			result[j].defenseType = rankings[j].type;
			result[j].rate = average;
		}

		//次のまとまりへ
		start = end + 1;
	}

	return result;
}

//確率の平均を計算する
PatchSystem::BuffDeBuffRate PatchSystem::CalculateAverageRate(uint32_t start,uint32_t end) const {
	float buffSum = 0.0f;
	float deBuffSum = 0.0f;

	//スタートから末尾までバフとデバフの各項目の値を加算していく
	for(uint32_t i = start; i <= end; i++) {
		buffSum = buffSum + rankRateTable_[i].buffRate;
		deBuffSum = deBuffSum + rankRateTable_[i].deBuffRate;
	}

	//全体の要素数
	float count = static_cast<float>(end - start + 1);

	//平均を求める
	BuffDeBuffRate average = {};
	average.buffRate = buffSum / count;
	average.deBuffRate = deBuffSum / count;

	return average;
}

//パッチを適用	
void PatchSystem::ApplyPatch(const std::array<PatchSystem::PairRateAndObjectType,kDefenseObjectTypeCount>& pairs) {
	//今のパラメータで上書き
	newParam_ = prevParam_;
	//各抽選結果にアクセス
	for(const auto& pair : pairs) {
		//確率を取得
		const BuffDeBuffRate& rate = pair.rate;
		//各オブジェクトごとに
		switch(pair.defenseType) {
			case DefenseObjectType::kWall:
				newParam_.wall.hp = PatchValue(rate,prevParam_.wall.hp,beginParam_.wall.hp);
				newParam_.wall.healAmount = PatchValue(rate,prevParam_.wall.healAmount,beginParam_.wall.healAmount);
				break;
			case DefenseObjectType::kThunder:
				newParam_.thunder.damage = PatchValue(rate,prevParam_.thunder.damage,beginParam_.thunder.damage);
				newParam_.thunder.tickInterval = PatchValue(rate,prevParam_.thunder.tickInterval,beginParam_.thunder.tickInterval,true);
				break;
			case DefenseObjectType::kFreeze:
				newParam_.freeze.maxDuration = PatchValue(rate,prevParam_.freeze.maxDuration,beginParam_.freeze.maxDuration);
				newParam_.freeze.slowRate = PatchValue(rate,prevParam_.freeze.slowRate,beginParam_.freeze.slowRate);
				break;
			case DefenseObjectType::kBow:
				newParam_.bow.arrowPower = PatchValue(rate,prevParam_.bow.arrowPower,beginParam_.bow.arrowPower);
				newParam_.bow.fireInterval = PatchValue(rate,prevParam_.bow.fireInterval,beginParam_.bow.fireInterval,true);
				break;
			case DefenseObjectType::kGameMine:
				newParam_.gameMine.explosionPower = PatchValue(rate,prevParam_.gameMine.explosionPower,beginParam_.gameMine.explosionPower);
				newParam_.gameMine.explosionRange = PatchValue(rate,prevParam_.gameMine.explosionRange,beginParam_.gameMine.explosionRange);
				break;
		}
	}
}

//値を増やす
float PatchSystem::IncreaseValue(float baseValue) {
	//割合を取得
	const float increaseRate = randomUtility_->GetRandomValue(minChangeRate_,maxChangeRate_) / 100.0f;

	return baseValue * (1.0f + increaseRate);
}

//値を減らす
float PatchSystem::DecreaseValue(float baseValue) {
	//割合を取得
	const float decreaseRate = randomUtility_->GetRandomValue(minChangeRate_,maxChangeRate_) / 100.0f;

	return baseValue * (1.0f - decreaseRate);
}

//パッチした時の値を計算
float PatchSystem::PatchValue(const BuffDeBuffRate& rate,float currentValue,float beginValue,bool isLowerBetter) {
	//パッチのタイプを取得
	PatchType patchType = RollBuffDeBuffRate(rate);
	//変化なしなら
	if(patchType == PatchType::kNoChange) {
		return currentValue;
	}

	//減らしたほうがバフなのか見る
	float resultValue = currentValue;
	if(isLowerBetter) {
		//減らしたほうが良い場合
		switch(patchType) {
			case PatchSystem::PatchType::kBuff:
				resultValue = DecreaseValue(currentValue);
				break;
			case PatchSystem::PatchType::kDeBuff:
				resultValue = IncreaseValue(currentValue);
				break;
		}
	} else {
		//減らさないほうが良い場合
		switch(patchType) {
			case PatchSystem::PatchType::kBuff:
				resultValue = IncreaseValue(currentValue);
				break;
			case PatchSystem::PatchType::kDeBuff:
				resultValue = DecreaseValue(currentValue);
				break;
		}
	}

	//上限と下限を設定
	resultValue = std::clamp(resultValue,beginValue * minChangeScale_,beginValue * maxChangeScale_);

	return resultValue;
}
