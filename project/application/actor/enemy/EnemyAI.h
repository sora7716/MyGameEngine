#pragma once
#include "Component.h"
#include <vector>

//前方宣言
class MapChipField;
class DefenseObjectSystem;

/// <summary>
/// 敵のAI
/// </summary>
class EnemyAI :public Component {
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit EnemyAI(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~EnemyAI()override;

	/// <summary>
	/// セットアップ
	/// </summary>
	/// <param name="mapChipField">マップチップフィールド</param>
	/// <param name="defenseObjectSystem">防衛オブジェクトの管理システム</param>
	void Setup(MapChipField* mapChipField,DefenseObjectSystem* defenseObjectSystem);

	/// <summary>
	/// 防衛オブジェクトのコストを更新
	/// </summary>
	void UpdateDefenseObjectCosts();

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize()override;

	/// <summary>
	/// 更新
	/// </summary>
	void Update()override;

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
private://メンバ変数
	//横幅
	uint32_t horizontal_ = 0;
	//奥ゆきの幅
	uint32_t longitudinal_ = 0;
	//防衛オブジェクトのシステム
	DefenseObjectSystem* defenseObjectSystem_ = nullptr;
	//マップチップフィールド
	MapChipField* mapChipField_ = nullptr;
	//移動コスト
	std::vector<std::vector<float>>moveCostList_;
	//防衛オブジェクトのコスト
	std::vector<std::vector<float>>defenseObjectCostList_;
};

