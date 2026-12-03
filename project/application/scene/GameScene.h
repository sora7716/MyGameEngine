#pragma once
#include "BaseScene.h"
#include <vector>
#include <cstdint>

//前方宣言
class Object3d;
class BoxCollider;
class FollowCameraController;
class CameraControlComponent;
class DefensePlacementSystem;
class DefenseObjectManager;
class CreateFieldSystem;
class PathfindingSystem;

//移動用のコマンドモード
enum class MovementCommandMode : uint32_t {
	kMoveFowerd,
	kMoveBack,
	kMoveLeft,
	kMoveRight,
	kCount
};

/// <summary>
/// ゲームシーン
/// </summary>
class GameScene :public BaseScene {
public://メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	GameScene();

	/// <summary>
	/// デストラクタ
	/// </summary>
	~GameScene()override;

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize()override;

	/// <summary>
	/// 更新のステート
	/// </summary>
	void UpdateState()override;

	/// <summary>
	/// デバッグ
	/// </summary>
	void Debug()override;

	/// <summary>
	/// 解放処理
	/// </summary>
	void Finalize()override;
private://メンバ関数
	/// <summary>
	/// ゲームで使用するオブジェクトの生成
	/// </summary>
	void CreateGameObjects();

	/// <summary>
	/// UIで使用するオブジェクトの生成
	/// </summary>
	void CreateUIObjects();

	/// <summary>
	/// 平行光源の生成
	/// </summary>
	void CreateDirectionalLight();

	/// <summary>
	/// カメラの生成
	/// </summary>
	/// <returns>オブジェクト</returns>
	GameObject* CreateCamera();

	/// <summary>
	/// SkyBoxの生成
	/// </summary>
	/// <returns>ゲームオブジェクト</returns>
	GameObject* CreateSkyBox();

	/// <summary>
	/// プレイヤーの生成
	/// </summary>
	void CreatePlayer();
	
	/// <summary>
	/// 敵の生成
	/// </summary>
	/// <param name="position">位置</param>
	/// <returns>敵</returns>
	GameObject* CreateEnemy(const Vector3& position);

	/// <summary>
	/// ゴールの生成
	/// </summary>
	/// <returns>ゴール</returns>
	GameObject* CreateGoal();
private://メンバ変数
	//プレイヤーのオブジェクト
	GameObject* playerObject_ = nullptr;

	//ゴールオブジェクト
	GameObject* goalObject_ = nullptr;

	//経路探索システム
	PathfindingSystem* pathfindingSystem_ = nullptr;

	//敵のオブジェクト
	std::vector<GameObject*>enemyObjects_;

	//カメラのオブジェクト
	GameObject* cameraObject_ = nullptr;
	//追従カメラ
	FollowCameraController* followCamera_ = nullptr;
	CameraControlComponent* cameraControlComponent_ = nullptr;

	//防衛配置システム
	DefensePlacementSystem* defensePlacementSystem_ = nullptr;
	//防衛オブジェクトの管理
	DefenseObjectManager* defenseObjectManager_ = nullptr;

	//フィールド生成システム
	CreateFieldSystem* createFieldSystem_ = nullptr;
};