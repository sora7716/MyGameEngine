#pragma once
#include "Component.h"
#include "DefenseObjectData.h"
#include "Vector3.h"
#include <vector>

//前方宣言
class MapChipField;
class DefenseObjectManager;
/// <summary>
/// 経路の探索システム
/// </summary>
class PathfindingSystem :public Component {
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit PathfindingSystem(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~PathfindingSystem()override;

	/// <summary>
	/// セットアップ
	/// </summary>
	/// <param name="mapChipField">マップチップフィールド</param>
	/// <param name="defenseObjectManager">防衛オブジェクトの管理</param>
	void Setup(MapChipField* mapChipField,DefenseObjectManager* defenseObjectManager);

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

	/// <summary>
	/// 経路の取得
	/// </summary>
	/// <returns>経路</returns>
	const std::vector<std::vector<Vector3Int>>& GetPathCells()const;
private://メンバ関数
	/// <summary>
	/// 配列の初期化
	/// </summary>
	/// <typeparam name="T">型</typeparam>
	/// <param name="initValue">初期値</param>
	/// <returns>初期化した配列</returns>
	template <typename T>
	std::vector<std::vector<T>> InitializeArray(T initValue) {
		//サイズを設定
		std::vector<std::vector<T>>array(longitudinal_);
		for(uint32_t z = 0; z < longitudinal_; z++) {
			array[z].resize(horizontal_);
		}
		//初期値をで配列を埋める
		for(auto& row : array) {
			std::fill(row.begin(),row.end(),initValue);
		}
		return array;
	};

	/// <summary>
	/// 防衛オブジェクトのコストを更新
	/// </summary>
	void UpdateDefenseObjectCosts();

	/// <summary>
	/// 壁のコストを計算する
	/// </summary>
	/// <param name="index">検索キー</param>
	/// <param name="type">タイプ</param>
	/// <param name="defenseObject">防衛オブジェクト</param>
	void CalcDefenseObjectCost(const Vector3Int& index,DefenseObjectType type,GameObject* defenseObject);

	/// <summary>
	/// マップの全体のコストを取得
	/// </summary>
	/// <returns>マップのコスト</returns>
	std::vector<std::vector<float>> CalcMapCosts();

	/// <summary>
	/// 経路の計算
	/// </summary>
	void CalcPathCells();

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
	//防衛オブジェクトのシステム
	DefenseObjectManager* defenseObjectSystem_ = nullptr;
	//マップチップフィールド
	MapChipField* mapChipField_ = nullptr;
	//移動コスト
	std::vector<std::vector<float>>moveCostList_;
	//防衛オブジェクトのコスト
	std::vector<std::vector<float>>defenseObjectCostList_;
	//経路
	std::vector<std::vector<Vector3Int>> pathCells_;
};

