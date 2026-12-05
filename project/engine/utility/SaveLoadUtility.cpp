#include "SaveLoadUtility.h"

//読み込み
bool saveLoadUtility::Load(const std::string& filePath,const std::string& label,nlohmann::json& resultJsonData) {
	//ファイルを開く
	std::ifstream inputFile(filePath);

	//ファイルが開けるか確認
	if(!inputFile.is_open()) {
		return false;
	}

	//Jsonデータに読み込んだ内容を書き込む
	inputFile >> resultJsonData;
	//保存する際のラベルがあるかを確認
	if(!resultJsonData.contains(label)) {
		return false;
	}

	return true;
}
