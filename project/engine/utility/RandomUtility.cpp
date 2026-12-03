#include "RandomUtility.h"

//生成
std::unique_ptr<RandomUtility> RandomUtility::Create() {
	std::unique_ptr<RandomUtility>instance = std::make_unique<RandomUtility>();
	instance->Initialize();
	return instance;
}

//コンストラクタ
RandomUtility::RandomUtility() {
}

//デストラクタ
RandomUtility::~RandomUtility() {
}

//初期化
void RandomUtility::Initialize() {
	//乱数エンジンの初期化
	std::random_device seedGenerator;
	randomEngine_.seed(seedGenerator());
}
