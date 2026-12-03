#pragma once
#include "Logger.h"
#include <cstdint>
#include <string>
#include <filesystem>
#include <nlohmann/json.hpp>
#include <fstream>
#include <cassert>
namespace saveLoadUtility {
	/// <summary>
	/// 値の保存
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <param name="filePath"></param>
	/// <param name="label"></param>
	/// <param name="value"></param>
	/// <param name="indent"></param>
	template <typename T>
	void Save(const std::string& filePath,const std::string& label,T value,int32_t indent) {
		//パスを設定
		std::filesystem::path path = filePath;

		//フォルダを作成(存在しなければ)
		std::filesystem::create_directory(path.parent_path());

		nlohmann::json jsonData;
		jsonData[label] = value;

		//Jsonファイルを開く
		std::ofstream outputFile(path);

		//ファイルが開けるか確認
		if(!outputFile.is_open()) {
			Logger::OutputLog(filePath + "が開けませんでした");
			assert(false);
			return;
		}

		//Jsonに書き込み
		outputFile << jsonData.dump(indent);
	}
}

