#pragma once
#include "Component.h"
#include <string>
#include <vector>
#include <memory>

//前方宣言
class BaseScene;
class MapChipField;
class GameObject;

/// <summary>
/// フィールドのブロックデータ
/// </summary>
struct FieldBlockData {
	std::vector<std::vector<std::vector<GameObject*>>> data;
};

/// <summary>
/// フィールド生成のシステム
/// </summary>
class CreateFieldSystem :public Component{
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	explicit CreateFieldSystem(GameObject* gameObject);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~CreateFieldSystem()override;

	/// <summary>
	/// セットアップ
	/// </summary>
	/// <param name="mapChipCsvName">マップチップのCSVファイル名</param>
	void Setup(const std::string& mapChipCsvName);

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize()override;

	/// <summary>
	/// 複製
	/// </summary>
	/// <param name="gameObject">ゲームオブジェクト</param>
	/// <returns>コピーしたインスタンス</returns>
	std::unique_ptr<Component> Clone(GameObject* gameObject)const;

	/// <summary>
	/// コンポーネントのタイプ名を返す
	/// </summary>
	/// <returns>コンポーネントのタイプ名</returns>
	std::string GetTypeName()const;

	/// <summary>
	/// マップチップフィールドの取得
	/// </summary>
	/// <returns>マップチップフィールド</returns>
	MapChipField* GetMapChipField();

	/// <summary>
	/// フィールドブロックデータの取得
	/// </summary>
	/// <returns>フィールドブロックデータ</returns>
	const FieldBlockData& GetFieldBlockData()const;
private://メンバ関数
	/// <summary>
	/// フィールドの生成
	/// </summary>
	void CreateField();
private://メンバ変数
	//マップチップのCSVの名前
	std::string mapChipCsvName_ = "";
	//シーン
	BaseScene* scene_ = nullptr;
	//マップチップフィールド
	std::unique_ptr<MapChipField> mapChipField_ = nullptr;
	//フィールドに配置しているブロック
	FieldBlockData fieldBlockData_;
};

