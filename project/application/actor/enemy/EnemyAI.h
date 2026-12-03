#pragma once
#include "Component.h"
#include "DefenseObjectData.h"
#include "Vector3.h"
#include <vector>

//前方宣言
class MapChipField;
class DefenseObjectManager;
class PathfindingSystem;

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
	/// <param name="pathfindingSystem">経路の探索システム</param>
	void Setup(MapChipField* mapChipField,PathfindingSystem* pathfindingSystem);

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
private://メンバ関数
	/// <summary>
	/// 移動する方向を計算
	/// </summary>
	/// <returns>動く方向</returns>
	Vector3 CalcMoveDirection();

	/// <summary>
	/// 配列の範囲内か取得
	/// </summary>
	/// <param name="index">インデックス</param>
	/// <returns>範囲内か</returns>
	bool IsInBounds(Vector3Int index);
private://メンバ変数
	//横幅
	uint32_t horizontal_ = 0;
	//奥行幅
	uint32_t longitudinal_ = 0;
	//マップチップフィールド
	MapChipField* mapChipField_ = nullptr;
	//経路の探索システム
	PathfindingSystem* pathfindingSystem_ = nullptr;
};

