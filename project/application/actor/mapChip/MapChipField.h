#pragma once
#include "MapChipData.h"
#include "Vector3.h"
#include <string>
#include <memory>

//マップチップフィールド
class MapChipField {
public://静的メンバ関数
	/// <summary>
	/// 生成
	/// </summary>
	/// <param name="fileName">ファイル名</param>
	/// <returns>インスタンス</returns>
	static std::unique_ptr<MapChipField> Create(const std::string& fileName);
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	MapChipField();

	/// <summary>
	/// デストラクタ
	/// </summary>
	~MapChipField();

	/// <summary>
	/// 初期化
	/// </summary>
	/// <param name="fileName">ファイル名</param>
	void Initialize(const std::string& fileName);

	/// <summary>
	/// マップチップのデータを取得
	/// </summary>
	/// <returns>マップチップデータ</returns>
	const mapChipDesc::MapChipData& GetMapChipData()const;

	/// <summary>
	/// マップのインデックスを取得
	/// </summary>
	/// <param name="pos">位置</param>
	/// <returns>マップのインデックス</returns>
	Vector3Int GetMapChipIndexByPosition(const Vector3& pos);

	/// <summary>
	/// マップから位置を取得
	/// </summary>
	/// <param name="index">インデックス</param>
	/// <param name="height">高さ</param>
	/// <returns>マップにいるの位置</returns>
	Vector3 GetMapChipPositionByIndex(const Vector3Int& index);

	/// <summary>
	/// 位置のマップのステータスを取得
	/// </summary>
	/// <param name="pos">位置</param>
	/// <returns>マップのステータス</returns>
	mapChipDesc::MapChipStatus GetMapChipStatusByPosition(const Vector3& pos);

	/// <summary>
	/// インデックスからマップのステータスを取得
	/// </summary>
	/// <param name="index">インデックス</param>
	/// <returns>マップのステータス</returns>
	mapChipDesc::MapChipStatus GetMapChipStatusByIndex(const Vector3Int& index);

	/// <summary>
	/// インデックスからマップのタイプを取得
	/// </summary>
	/// <param name="index">インデックス</param>
	/// <returns>マップの</returns>
	mapChipDesc::MapChipType GetMapChipTypeByIndex(const Vector3Int& index);

	/// <summary>
	/// インデックスから範囲矩形を取得
	/// </summary>
	/// <param name="index"></param>
	/// <returns></returns>
	mapChipDesc::Rect GetRectByIndex(Vector3Int index);

	/// <summary>
	/// 衝突しているのがブロックかを判定する
	/// </summary>
	/// <param name="index">インデックス</param>
	/// <returns>衝突しているか</returns>
	bool CheckOnCollisionMapChipBlock(const Vector3Int& index);

	/// <summary>
	/// 横幅の取得
	/// </summary>
	/// <returns>横幅</returns>
	uint32_t GetHorizontal()const;

	/// <summary>
	/// 奥行幅の取得
	/// </summary>
	/// <returns>奥行幅</returns>
	uint32_t GetLongitudinal()const;
private://メンバ関数
	/// <summary>
	/// マップチップのリセット
	/// </summary>
	void ResetMapChipData();

	/// <summary>
	/// マップチップの読み込み
	/// </summary>
	/// <param name="filePath">ファイル名</param>
	void LoadMapChipCsv(const std::string& filePath);
public://定数
	// 1ブロックのサイズ
	static inline const float kBlockWidth = 1.0f;
	static inline const float kBlockHeight = 1.0f;
	static inline const float kBlockDepth = 1.0f;
private://メンバ変数
	//マップ全体の横幅
	int32_t horizontal_ = 0;
	//マップ全体の奥行
	int32_t longitudinal_ = 0;
	//マップの中心
	Vector3 origin_ = {0.0f,0.0f,0.0f};
	//半径
	Vector3 mapRadius = {};
	//ディレクトリパス
	std::string directoryPath_ = "engine/resources/csv/";
	//マップチップのデータ
	mapChipDesc::MapChipData mapChipData_;
};
